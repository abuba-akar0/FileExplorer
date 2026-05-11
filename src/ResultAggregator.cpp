#include "ResultAggregator.hpp"
#include <algorithm>
#include <filesystem>

void ResultAggregator::push(SearchResult result) {
    {
        std::lock_guard<std::mutex> lock(mu_);
        results_.push_back(result);
    }
    count_.fetch_add(1, std::memory_order_relaxed);
}

std::vector<SearchResult> ResultAggregator::flush() {
    std::lock_guard<std::mutex> lock(mu_);
    std::vector<SearchResult> local;
    local = std::move(results_);
    results_.clear();
    return local;
}

void ResultAggregator::clear() {
    std::lock_guard<std::mutex> lock(mu_);
    results_.clear();
    count_.store(0, std::memory_order_relaxed);
}

size_t ResultAggregator::count() const {
    return count_.load(std::memory_order_relaxed);
}

void ResultAggregator::sort_by_relevance(std::vector<SearchResult>& results, const std::string& query) const {
    std::sort(results.begin(), results.end(),
        [&query](const SearchResult& a, const SearchResult& b) -> bool {
            // Get filenames
            std::filesystem::path path_a(a.path);
            std::filesystem::path path_b(b.path);
            std::string filename_a = path_a.filename().string();
            std::string filename_b = path_b.filename().string();

            // 1. Exact filename match comes first
            bool exact_a = (filename_a == query);
            bool exact_b = (filename_b == query);
            if (exact_a != exact_b) {
                return exact_a;  // true (exact) comes before false (not exact)
            }

            // 2. Sort by path depth ascending (shallower = more relevant)
            size_t depth_a = 0, depth_b = 0;
            for (char c : a.path) {
                if (c == '/' || c == '\\') depth_a++;
            }
            for (char c : b.path) {
                if (c == '/' || c == '\\') depth_b++;
            }
            if (depth_a != depth_b) {
                return depth_a < depth_b;
            }

            // 3. Sort by last_modified descending (newer first)
            return a.last_modified > b.last_modified;
        }
    );
}

