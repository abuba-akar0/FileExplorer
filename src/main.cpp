#include "GUIManager.hpp"
#include "TaskDispatcher.hpp"
#include <iostream>
#include <filesystem>
#include <cstdlib>
#include <thread>
#include <atomic>
#include <fstream>
#include <iomanip>
#include <cmath>

static std::string get_home_dir() {
    const char* home = std::getenv("USERPROFILE");
    if (!home) home = std::getenv("HOME");
    if (!home) home = "C:/";
    return home;
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    try {
        int num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) num_threads = 4;

        const std::string home_dir = get_home_dir();
        std::string selected_root = home_dir;

        std::filesystem::path start_root = std::filesystem::current_path();
        if (!std::filesystem::exists(start_root / "CMakeLists.txt") &&
            std::filesystem::exists(start_root.parent_path() / "CMakeLists.txt")) {
            start_root = start_root.parent_path();
        }
        if (std::filesystem::exists(start_root / "CMakeLists.txt")) {
            selected_root = start_root.string();
        }

        GUIManager gui;

        std::vector<std::string> initial_statuses(num_threads, "IDLE");
        gui.set_thread_statuses(initial_statuses);

        gui.set_directory_root(selected_root);

        // ── Shared cancel flag ────────────────────────────────────────────────
        // The search thread checks this. Set it to true to abort the search.
        std::atomic<bool> cancel_search{false};
        std::atomic<bool> search_running{false};

        // ── Search thread — stored so we can join it safely at shutdown ───────
        std::thread search_thread;

        // ── Callback: called from the GUI event loop (main thread) ────────────
        // MUST NOT block — just fire-and-forget into search_thread.
        gui.on_search_requested = [&](std::string query, bool content_mode, int n_threads) {
            // If a search is running, request cancel and return (no blocking join here)
            if (search_running.load()) {
                cancel_search.store(true);
                return;
            }

            // If a previous search finished, join its thread before reusing it
            if (search_thread.joinable()) {
                search_thread.join();
            }

            cancel_search.store(false);
            search_running.store(true);

            gui.set_searching(true);
            std::vector<std::string> busy(n_threads, "BUSY");
            gui.set_thread_statuses(busy);

            const std::string root = gui.get_current_root();

            search_thread = std::thread(
                [&gui, &cancel_search, &search_running, query, root,
                 content_mode, n_threads]() {
                    try {
                        TaskDispatcher td(n_threads);
                        auto result = td.dispatch(query, root, content_mode,
                                                  cancel_search);

                        if (!cancel_search.load()) {
                            gui.set_results(result.results);
                            gui.set_perf(result.t_sequential_ms,
                                         result.t_parallel_ms, n_threads);
                            std::vector<std::string> done(n_threads, "DONE");
                            gui.set_thread_statuses(done);
                        }
                    } catch (const std::exception& e) {
                        std::cerr << "Search error: " << e.what() << "\n";
                    } catch (...) {
                        std::cerr << "Search error: unknown\n";
                    }
                    gui.set_searching(false);
                    search_running.store(false);
                }
            );
        };

        gui.run();  // blocks until window is closed

        // Window closed — tell search to stop and wait for it
        cancel_search.store(true);
        if (search_thread.joinable()) {
            search_thread.join();
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Fatal: unknown error\n";
        return 1;
    }
    return 0;
}
