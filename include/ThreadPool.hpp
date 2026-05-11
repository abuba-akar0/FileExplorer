#ifndef THREAD_POOL_HPP
#define THREAD_POOL_HPP

#include "WorkQueue.hpp"
#include <vector>
#include <thread>
#include <functional>
#include <atomic>
#include <memory>

class ThreadPool {
public:
    explicit ThreadPool(size_t n_threads = 0);
    ~ThreadPool();

    void submit(std::function<void()> task);
    void wait_all();
    void stop();

    size_t thread_count() const;
    size_t tasks_completed() const;

private:
    std::vector<std::unique_ptr<WorkQueue<std::function<void()>>>> queues_;
    std::vector<std::thread> threads_;
    std::atomic<bool> stop_{false};
    std::atomic<size_t> submitted_{0};
    std::atomic<size_t> completed_{0};

    void worker(size_t id);
};

#endif // THREAD_POOL_HPP

