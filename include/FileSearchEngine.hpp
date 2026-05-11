#ifndef FILE_SEARCH_ENGINE_HPP
#define FILE_SEARCH_ENGINE_HPP

#include <string>
#include <vector>
#include <regex>
#include <mutex>
#include <filesystem>

struct SearchResult {
    std::string path;
    std::string preview;
    std::vector<size_t> line_numbers;
    size_t file_size;
    std::string last_modified;
};

struct SearchTask {
    std::string dir_path;
    std::regex pattern;
    bool content_mode;
};

#include <atomic>

class FileSearchEngine {
public:
    FileSearchEngine();
    ~FileSearchEngine();

    void run(const SearchTask& task, std::vector<SearchResult>& out,
             std::mutex& out_mutex, std::atomic<bool>& cancel);

private:
    static constexpr size_t MAX_FILE_SIZE = 10 * 1024 * 1024;  // 10 MB
    static constexpr size_t BINARY_CHECK_SIZE = 512;
    static constexpr size_t PREVIEW_LENGTH = 80;

    bool is_binary(const std::string& filepath) const;
    std::string format_time(const std::filesystem::file_time_type& time) const;
    std::string truncate_preview(const std::string& line) const;
};

#endif // FILE_SEARCH_ENGINE_HPP

