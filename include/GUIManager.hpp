#ifndef GUI_MANAGER_HPP
#define GUI_MANAGER_HPP

#include "FileSearchEngine.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Clipboard.hpp>
#include <vector>
#include <string>
#include <functional>
#include <mutex>

class GUIManager {
public:
    GUIManager();
    void run();

    void set_directory_root(const std::string& path);
    void set_results(const std::vector<SearchResult>& results);
    void set_perf(double t_seq_ms, double t_par_ms, int threads);
    void set_thread_statuses(const std::vector<std::string>& statuses);
    void set_searching(bool is_searching);
    std::string get_current_root() const;

    // Search callback: called when user clicks Search or presses Enter
    // Parameters: (query_string, content_mode, thread_count)
    std::function<void(std::string, bool, int)> on_search_requested;

private:
    // Layout constants
    static constexpr int WINDOW_W = 1024;
    static constexpr int WINDOW_H = 640;
    static constexpr int SEARCH_BAR_H = 50;
    static constexpr int PERF_PANEL_H = 110;

    // Panel dimensions (x, y, w, h)
    static constexpr int DIR_PANEL_X = 0;
    static constexpr int DIR_PANEL_Y = 50;
    static constexpr int DIR_PANEL_W = 220;
    static constexpr int DIR_PANEL_H = 480;

    static constexpr int RESULTS_PANEL_X = 220;
    static constexpr int RESULTS_PANEL_Y = 50;
    static constexpr int RESULTS_PANEL_W = 600;
    static constexpr int RESULTS_PANEL_H = 480;

    static constexpr int NODE_PANEL_X = 820;
    static constexpr int NODE_PANEL_Y = 50;
    static constexpr int NODE_PANEL_W = 204;
    static constexpr int NODE_PANEL_H = 480;

    static constexpr int PERF_PANEL_X = 0;
    static constexpr int PERF_PANEL_Y = 530;
    static constexpr int PERF_PANEL_W = 1024;

    // Window and rendering
    sf::RenderWindow window_;
    sf::Font font_;

    // Thread safety
    mutable std::mutex gui_data_mutex_;

    // Search state
    std::string search_query_;
    bool content_mode_{false};
    int n_threads_{4};
    int scroll_offset_{0};       // results panel scroll
    int dir_scroll_offset_{0};   // directory panel scroll
    int hovered_dir_index_{-1};  // hovered entry index
    bool search_done_{false};    // true after first search completes
    std::string current_root_;   // displayed in dir panel header

    // Data
    std::vector<std::string> dir_entries_;
    std::vector<SearchResult> results_;
    std::vector<SearchResult> filtered_;

    // Performance metrics
    double t_seq_{0};
    double t_par_{0};
    int threads_used_{1};

    // Thread and animation state
    std::vector<std::string> thread_statuses_;
    bool is_searching_{false};
    float perf_anim_{0.f};

    // Private drawing and event methods
    void handle_events(sf::Event& e);
    void draw_search_bar();
    void draw_dir_panel();
    void draw_results_panel();
    void draw_node_panel();
    void draw_perf_panel(float dt);

    void draw_panel_bg(int x, int y, int w, int h, sf::Color fill, sf::Color border);
    void draw_text(const std::string& text, int x, int y, int size,
                   sf::Color col, bool bold = false);
    void draw_bar(int x, int y, int w, int h, float fraction, sf::Color col);

    std::string truncate(const std::string& s, size_t max_len);
    std::string pick_directory();
};

#endif // GUI_MANAGER_HPP

