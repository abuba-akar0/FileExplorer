#ifndef WORK_QUEUE_HPP
#define WORK_QUEUE_HPP

#include <deque>
#include <mutex>
#include <optional>

template<typename T>
class WorkQueue {
public:
    void push(T item) {
        std::lock_guard<std::mutex> lock(mu_);
        deque_.push_front(item);
    }

    std::optional<T> pop() {
        std::lock_guard<std::mutex> lock(mu_);
        if (deque_.empty()) {
            return std::nullopt;
        }
        T item = deque_.front();
        deque_.pop_front();
        return item;
    }

    std::optional<T> steal() {
        std::lock_guard<std::mutex> lock(mu_);
        if (deque_.empty()) {
            return std::nullopt;
        }
        T item = deque_.back();
        deque_.pop_back();
        return item;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mu_);
        return deque_.empty();
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mu_);
        return deque_.size();
    }

private:
    std::deque<T> deque_;
    mutable std::mutex mu_;
};

#endif // WORK_QUEUE_HPP

