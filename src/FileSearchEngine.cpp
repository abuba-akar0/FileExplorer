#include "FileSearchEngine.hpp"
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <iostream>

FileSearchEngine::FileSearchEngine() {
}

FileSearchEngine::~FileSearchEngine() {
}

void FileSearchEngine::run(const SearchTask& task, std::vector<SearchResult>& out,
                           std::mutex& out_mutex, std::atomic<bool>& cancel) {
    namespace fs = std::filesystem;
    std::error_code ec;

    fs::recursive_directory_iterator it(
        task.dir_path,
        fs::directory_options::skip_permission_denied,
        ec
    );
    if (ec) return;

    fs::recursive_directory_iterator end_it;
    static constexpr size_t MAX_FILES = 500000;  // safety cap
    size_t files_visited = 0;

    while (it != end_it && files_visited < MAX_FILES) {
        if (cancel.load()) break;  // abort immediately if cancelled
        try {
            fs::directory_entry entry = *it;

            // ── Guard 1: skip symlinks/junctions (prevents circular NTFS junctions)
            {
                std::error_code sym_ec;
                if (entry.is_symlink(sym_ec) || sym_ec) {
                    it.disable_recursion_pending();
                }
            }

            // ── Guard 2: depth limit (catches junctions is_symlink() misses on Windows)
            if (it.depth() > 12) {
                it.disable_recursion_pending();
            }

            // Advance iterator before processing the copied entry
            it.increment(ec);
            if (ec) { ec.clear(); continue; }

            ++files_visited;

            std::error_code entry_ec;
            if (!entry.is_regular_file(entry_ec) || entry_ec) continue;

            std::string filepath = entry.path().string();
            std::string filename = entry.path().filename().string();

            if (!task.content_mode) {
                // Name mode: match filename
                if (std::regex_search(filename, task.pattern)) {
                    SearchResult result;
                    result.path     = filepath;
                    result.preview  = filename;
                    result.file_size = entry.file_size(entry_ec);
                    if (entry_ec) result.file_size = 0;
                    entry_ec.clear();
                    result.last_modified = format_time(entry.last_write_time(entry_ec));
                    std::lock_guard<std::mutex> lock(out_mutex);
                    out.push_back(std::move(result));
                }
            } else {
                // Content mode: search inside file
                uintmax_t file_size = entry.file_size(entry_ec);
                if (entry_ec || file_size == 0 || file_size > MAX_FILE_SIZE) continue;
                if (is_binary(filepath)) continue;

                std::ifstream file(filepath, std::ios::binary);
                if (!file.is_open()) continue;

                std::string line;
                size_t line_number = 1;
                SearchResult result;
                result.path      = filepath;
                result.file_size = static_cast<size_t>(file_size);
                entry_ec.clear();
                result.last_modified = format_time(entry.last_write_time(entry_ec));
                bool found_match = false;

                while (std::getline(file, line)) {
                    if (cancel.load()) break;
                    if (std::regex_search(line, task.pattern)) {
                        result.line_numbers.push_back(line_number);
                        if (!found_match) {
                            result.preview = truncate_preview(line);
                            found_match = true;
                        }
                    }
                    ++line_number;
                }
                file.close();

                if (found_match) {
                    std::lock_guard<std::mutex> lock(out_mutex);
                    out.push_back(std::move(result));
                }
            }
        } catch (const std::exception&) {
            continue;
        }
    }
}


bool FileSearchEngine::is_binary(const std::string& filepath) const {
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    char buffer[BINARY_CHECK_SIZE];
    file.read(buffer, BINARY_CHECK_SIZE);
    size_t bytes_read = file.gcount();
    file.close();

    // Check for null byte in first bytes
    for (size_t i = 0; i < bytes_read; ++i) {
        if (buffer[i] == '\0') {
            return true;
        }
    }

    return false;
}

std::string FileSearchEngine::format_time(const std::filesystem::file_time_type& time) const {
    auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
        time - std::filesystem::file_time_type::clock::now() + std::chrono::system_clock::now()
    );
    auto tt = std::chrono::system_clock::to_time_t(sctp);

    std::ostringstream oss;
    oss << std::put_time(std::localtime(&tt), "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string FileSearchEngine::truncate_preview(const std::string& line) const {
    if (line.length() <= PREVIEW_LENGTH) {
        return line;
    }
    return line.substr(0, PREVIEW_LENGTH) + "...";
}

