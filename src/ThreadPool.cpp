#include "ThreadPool.hpp"
#include <chrono>
#include <thread>
#include <iostream>

ThreadPool::ThreadPool(size_t n_threads) {
    if (n_threads == 0) {
        n_threads = std::thread::hardware_concurrency();
        if (n_threads == 0) n_threads = 1;
    }

    for (size_t i = 0; i < n_threads; ++i) {
        queues_.push_back(std::make_unique<WorkQueue<std::function<void()>>>());
    }

    for (size_t i = 0; i < n_threads; ++i) {
        threads_.emplace_back(&ThreadPool::worker, this, i);
    }
}

ThreadPool::~ThreadPool() {
    stop_ = true;
    for (auto& t : threads_) {
        if (t.joinable()) t.join();
    }
}

void ThreadPool::submit(std::function<void()> task) {
    size_t id = submitted_.fetch_add(1, std::memory_order_relaxed) % queues_.size();
    queues_[id]->push(std::move(task));
}

void ThreadPool::wait_all() {
    // Wait until every submitted task has been marked complete
    while (completed_.load(std::memory_order_acquire) <
           submitted_.load(std::memory_order_acquire)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void ThreadPool::stop() {
    stop_ = true;
}

size_t ThreadPool::thread_count() const {
    return threads_.size();
}

size_t ThreadPool::tasks_completed() const {
    return completed_.load(std::memory_order_relaxed);
}

void ThreadPool::worker(size_t id) {
    while (true) {
        std::optional<std::function<void()>> task;

        // Try own queue first
        task = queues_[id]->pop();

        // Work-steal from other queues
        if (!task) {
            for (size_t i = 1; i < queues_.size(); ++i) {
                task = queues_[(id + i) % queues_.size()]->steal();
                if (task) break;
            }
        }

        if (!task) {
            if (stop_.load(std::memory_order_relaxed)) {
                // Drain: make sure all queues are really empty before exiting
                bool all_empty = true;
                for (auto& q : queues_) {
                    if (!q->empty()) { all_empty = false; break; }
                }
                if (all_empty) break;
            }
            std::this_thread::sleep_for(std::chrono::microseconds(100));
            continue;
        }

        // ── CRITICAL FIX ─────────────────────────────────────────────────────
        // An uncaught exception inside task() escapes the thread and calls
        // std::terminate(), instantly killing the entire process.
        // We MUST catch everything here so the pool stays alive.
        // ─────────────────────────────────────────────────────────────────────
        try {
            task.value()();
        } catch (const std::exception& e) {
            std::cerr << "[ThreadPool] task exception: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "[ThreadPool] task unknown exception" << std::endl;
        }
        // Always increment — even if the task threw — so wait_all() never hangs
        completed_.fetch_add(1, std::memory_order_release);
    }
}
