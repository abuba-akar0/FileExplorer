#include "TaskDispatcher.hpp"
#include "ResultAggregator.hpp"
#include "ThreadPool.hpp"
#include <filesystem>
#include <chrono>
#include <regex>
#include <stdexcept>
#include <iostream>

TaskDispatcher::TaskDispatcher(int n_threads)
    : n_threads_(n_threads) {
    if (n_threads_ == 0) {
        n_threads_ = std::thread::hardware_concurrency();
        if (n_threads_ == 0) n_threads_ = 1;
    }
}

DispatchResult TaskDispatcher::dispatch(const std::string& query,
                                       const std::string& root_dir,
                                       bool content_mode,
                                       std::atomic<bool>& cancel,
                                       bool measure_baseline) {
    if (query.empty() || cancel.load()) return {};

    try { std::regex(query, std::regex::icase); }
    catch (const std::regex_error& e) {
        throw std::runtime_error(std::string("Invalid pattern: ") + e.what());
    }

    double t_seq = 0, t_par = 0;
    bool baseline = false;

    // Sequential baseline (only when using multiple threads)
    if (measure_baseline && n_threads_ > 1 && !cancel.load()) {
        auto r = run_search(query, root_dir, content_mode, 1, cancel);
        t_seq = r.t_sequential_ms;
        baseline = true;
    }

    if (cancel.load()) return {};

    auto par = run_search(query, root_dir, content_mode, n_threads_, cancel);
    t_par = par.t_parallel_ms;
    if (!baseline || n_threads_ == 1) t_seq = 0.0;

    par.t_sequential_ms = t_seq;
    par.t_parallel_ms   = t_par;
    par.baseline_measured = baseline;
    par.speedup    = (baseline && t_par > 0) ? t_seq / t_par : 1.0;
    par.efficiency = (baseline && n_threads_ > 0) ? par.speedup / n_threads_ : 0.0;
    par.threads_used = n_threads_;
    return par;
}

DispatchResult TaskDispatcher::run_search(const std::string& query,
                                         const std::string& root_dir,
                                         bool content_mode,
                                         int n_threads,
                                         std::atomic<bool>& cancel) {
    namespace fs = std::filesystem;

    std::vector<std::string> task_dirs;
    try {
        for (const auto& entry : fs::directory_iterator(
                root_dir, fs::directory_options::skip_permission_denied)) {
            if (cancel.load()) return {};
            std::error_code ec;
            if (!entry.is_directory(ec) || ec) continue;
            std::string name = entry.path().filename().string();
            if (name == "AppData" || name == "appdata" ||
                name == "System Volume Information" ||
                name == "$Recycle.Bin" || name == "Recovery" ||
                (!name.empty() && name[0] == '.')) continue;
            task_dirs.push_back(entry.path().string());
        }
    } catch (...) {}

    // Always include the root directory itself (so files in root are searched)
    task_dirs.insert(task_dirs.begin(), root_dir);

    if (cancel.load()) return {};

    auto start = std::chrono::high_resolution_clock::now();

    ThreadPool pool(n_threads);
    ResultAggregator aggregator;

    for (const auto& dir : task_dirs) {
        if (cancel.load()) break;
        try {
            SearchTask task;
            task.dir_path    = dir;
            task.pattern     = std::regex(query, std::regex::icase);
            task.content_mode = content_mode;
            pool.submit([task, &aggregator, &cancel]() {
                FileSearchEngine engine;
                std::vector<SearchResult> tmp;
                std::mutex tmp_mu;
                engine.run(task, tmp, tmp_mu, cancel);
                for (auto& r : tmp) aggregator.push(std::move(r));
            });
        } catch (...) {}
    }

    pool.wait_all();

    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();

    DispatchResult result;
    result.results          = aggregator.flush();
    result.t_sequential_ms  = ms;
    result.t_parallel_ms    = ms;
    result.files_hit        = result.results.size();
    return result;
}

int TaskDispatcher::thread_count() const {
    return n_threads_;
}
