#ifndef RESULT_AGGREGATOR_HPP
#define RESULT_AGGREGATOR_HPP

#include "FileSearchEngine.hpp"
#include <vector>
#include <mutex>
#include <atomic>
#include <string>

class ResultAggregator {
public:
    void push(SearchResult result);
    std::vector<SearchResult> flush();
    void clear();
    size_t count() const;
    void sort_by_relevance(std::vector<SearchResult>& results, const std::string& query) const;

private:
    std::vector<SearchResult> results_;
    mutable std::mutex mu_;
    std::atomic<size_t> count_{0};
};

#endif // RESULT_AGGREGATOR_HPP

