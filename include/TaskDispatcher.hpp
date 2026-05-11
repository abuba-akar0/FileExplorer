#ifndef TASK_DISPATCHER_HPP
#define TASK_DISPATCHER_HPP

#include "FileSearchEngine.hpp"
#include <vector>
#include <string>
#include <atomic>

struct DispatchResult {
    std::vector<SearchResult> results;
    double t_sequential_ms{0};
    double t_parallel_ms{0};
    double speedup{1};
    double efficiency{1};
    size_t files_hit{0};
    int threads_used{1};
    bool baseline_measured{false};
};

class TaskDispatcher {
public:
    explicit TaskDispatcher(int n_threads = 0);

    DispatchResult dispatch(const std::string& query,
                           const std::string& root_dir,
                           bool content_mode,
                           std::atomic<bool>& cancel,
                           bool measure_baseline = true);
    int thread_count() const;

private:
    int n_threads_;

    DispatchResult run_search(const std::string& query,
                             const std::string& root_dir,
                             bool content_mode,
                             int n_threads,
                             std::atomic<bool>& cancel);
};

#endif // TASK_DISPATCHER_HPP

