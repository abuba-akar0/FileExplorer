#include "GUIManager.hpp"
#include <iostream>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#include <shlobj.h>
#endif

// Frame counter for animations
static int g_frame_counter = 0;

GUIManager::GUIManager()
    : window_(sf::VideoMode(1024, 640), "File Explorer : Parallel Search",
              sf::Style::Titlebar | sf::Style::Close) {
    window_.setFramerateLimit(60);
    window_.setKeyRepeatEnabled(true);

    // Try to load font from multiple paths (Windows + Linux + macOS)
    std::vector<std::string> font_paths;

    // Windows: build path from WINDIR env var (handles non-C: installs)
    const char* windir = std::getenv("WINDIR");
    if (!windir) windir = "C:\\Windows";
    std::string win_fonts = std::string(windir) + "\\Fonts\\";
    font_paths.push_back(win_fonts + "segoeui.ttf");   // Segoe UI
    font_paths.push_back(win_fonts + "arial.ttf");     // Arial
    font_paths.push_back(win_fonts + "calibri.ttf");   // Calibri
    font_paths.push_back(win_fonts + "verdana.ttf");   // Verdana
    font_paths.push_back(win_fonts + "tahoma.ttf");    // Tahoma
    font_paths.push_back(win_fonts + "consola.ttf");   // Consolas
    font_paths.push_back(win_fonts + "cour.ttf");      // Courier New
    // Linux
    font_paths.push_back("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    font_paths.push_back("/usr/share/fonts/TTF/DejaVuSans.ttf");
    // macOS
    font_paths.push_back("/System/Library/Fonts/Helvetica.ttc");
    font_paths.push_back("/Library/Fonts/Arial.ttf");

    bool font_loaded = false;
    for (const auto& path : font_paths) {
        if (std::filesystem::exists(path)) {
            if (font_.loadFromFile(path)) {
                font_loaded = true;
                break;
            }
        }
    }

    if (!font_loaded) {
        std::cerr << "Warning: Could not load any system font. Text will not render." << std::endl;
    }
}

void GUIManager::draw_panel_bg(int x, int y, int w, int h, sf::Color fill, sf::Color border) {
    // Draw filled rectangle
    sf::RectangleShape bg(sf::Vector2f(w, h));
    bg.setPosition(x, y);
    bg.setFillColor(fill);
    window_.draw(bg);

    // Draw border outline
    sf::RectangleShape border_rect(sf::Vector2f(w, h));
    border_rect.setPosition(x, y);
    border_rect.setFillColor(sf::Color::Transparent);
    border_rect.setOutlineColor(border);
    border_rect.setOutlineThickness(1.f);
    window_.draw(border_rect);
}

void GUIManager::draw_text(const std::string& text, int x, int y, int size,
                           sf::Color col, bool bold) {
    sf::Text sf_text(text, font_, size);
    sf_text.setPosition(x, y);
    sf_text.setFillColor(col);
    if (bold) {
        sf_text.setStyle(sf::Text::Bold);
    }
    window_.draw(sf_text);
}

void GUIManager::draw_search_bar() {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    draw_panel_bg(0, 0, 1024, 50, sf::Color(22, 22, 30), sf::Color(60, 60, 80));

    // Search input box
    draw_panel_bg(10, 8, 400, 34, sf::Color(40, 40, 52), sf::Color(80, 80, 100));

    if (search_query_.empty()) {
        // Placeholder text
        draw_text("Type filename and press Enter or click Search...",
                  15, 15, 11, sf::Color(80, 80, 100));
    } else {
        draw_text(search_query_, 15, 13, 13, sf::Color::White);
        // Blinking cursor using precise text width
        g_frame_counter = (g_frame_counter + 1) % 60;
        if (g_frame_counter < 30) {
            sf::Text measure(search_query_, font_, 13);
            float cursor_x = 15.f + measure.getLocalBounds().width + 2.f;
            draw_text("|", static_cast<int>(cursor_x), 13, 13, sf::Color::White);
        }
    }

    // Mode buttons: Name / Content
    const char* mode_label_1 = "Name";
    const char* mode_label_2 = "Content";
    sf::Color color_1 = !content_mode_ ? sf::Color(80, 120, 180) : sf::Color(40, 40, 52);
    sf::Color color_2 = content_mode_ ? sf::Color(80, 120, 180) : sf::Color(40, 40, 52);

    draw_panel_bg(420, 9, 65, 32, color_1, sf::Color(80, 80, 100));
    draw_text(mode_label_1, 428, 15, 11, sf::Color::White);

    draw_panel_bg(490, 9, 65, 32, color_2, sf::Color(80, 80, 100));
    draw_text(mode_label_2, 498, 15, 11, sf::Color::White);

    // Thread count label
    draw_text("Threads:", 580, 16, 13, sf::Color(180, 180, 180));
    draw_text(std::to_string(n_threads_), 650, 16, 13, sf::Color::White);

    // Thread +/- buttons
    draw_panel_bg(660, 9, 25, 32, sf::Color(40, 40, 52), sf::Color(80, 80, 100));
    draw_text("-", 667, 14, 16, sf::Color(180, 180, 180));

    draw_panel_bg(690, 9, 25, 32, sf::Color(40, 40, 52), sf::Color(80, 80, 100));
    draw_text("+", 697, 14, 16, sf::Color(180, 180, 180));

    // Search button
    sf::Color search_btn_color = is_searching_ ? sf::Color(60, 60, 80) : sf::Color(60, 140, 100);
    draw_panel_bg(720, 9, 90, 32, search_btn_color, sf::Color(80, 120, 100));

    const char* search_label = is_searching_ ? "Searching..." : "Search";
    draw_text(search_label, 728, 15, 12, sf::Color::White);

    // Root picker button
    draw_panel_bg(820, 9, 80, 32, sf::Color(45, 55, 70), sf::Color(80, 90, 110));
    draw_text("Root", 842, 15, 12, sf::Color::White);
}

void GUIManager::draw_dir_panel() {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    draw_panel_bg(DIR_PANEL_X, DIR_PANEL_Y, DIR_PANEL_W, DIR_PANEL_H,
                  sf::Color(18, 18, 26), sf::Color(50, 50, 70));

    // Header with root path (truncated)
    draw_panel_bg(DIR_PANEL_X, DIR_PANEL_Y, DIR_PANEL_W, 28,
                  sf::Color(25, 25, 38), sf::Color(50, 50, 70));
    std::string root_label = "  " + truncate(current_root_, 24);
    draw_text(root_label, DIR_PANEL_X + 4, DIR_PANEL_Y + 8, 10, sf::Color(120, 160, 200));

    // Scroll hint
    if (dir_entries_.size() > 18)
        draw_text("scroll ↓", DIR_PANEL_X + DIR_PANEL_W - 50, DIR_PANEL_Y + 10,
                  9, sf::Color(60, 60, 90));

    const int entry_h  = 22;
    const int list_top = DIR_PANEL_Y + 32;
    const int list_h   = DIR_PANEL_H - 32;

    // Clamp scroll
    int max_scroll = std::max(0, static_cast<int>(dir_entries_.size()) * entry_h - list_h);
    dir_scroll_offset_ = std::max(0, std::min(dir_scroll_offset_, max_scroll));

    int first = dir_scroll_offset_ / entry_h;
    int visible = list_h / entry_h + 2;

    for (int i = first; i < static_cast<int>(dir_entries_.size()) && i < first + visible; ++i) {
        int y_pos = list_top + (i - first) * entry_h - (dir_scroll_offset_ % entry_h);
        if (y_pos < list_top || y_pos >= list_top + list_h) continue;

        if (i == hovered_dir_index_) {
            draw_panel_bg(DIR_PANEL_X + 2, y_pos - 2, DIR_PANEL_W - 4, entry_h,
                          sf::Color(35, 35, 48), sf::Color(35, 35, 48));
        }

        const std::string& entry = dir_entries_[i];
        bool is_dir = (!entry.empty() && (entry.back() == '/' || entry.back() == '\\'));
        std::string label = (is_dir ? "\u25B8 " : "  ") + truncate(entry, 26);
        sf::Color col = is_dir ? sf::Color(140, 190, 240) : sf::Color(160, 160, 180);
        draw_text(label, DIR_PANEL_X + 6, y_pos, 11, col);
    }
}

void GUIManager::draw_results_panel() {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    draw_panel_bg(RESULTS_PANEL_X, RESULTS_PANEL_Y, RESULTS_PANEL_W, RESULTS_PANEL_H,
                  sf::Color(14, 14, 20), sf::Color(50, 50, 70));

    // Title bar
    std::string title = "Results";
    if (search_done_)
        title += " (" + std::to_string(results_.size()) + " files)";
    draw_panel_bg(RESULTS_PANEL_X, RESULTS_PANEL_Y, RESULTS_PANEL_W, 24,
                  sf::Color(22, 22, 32), sf::Color(50, 50, 70));
    draw_text(title, RESULTS_PANEL_X + 10, RESULTS_PANEL_Y + 6, 12, sf::Color(80, 80, 110));

    if (is_searching_) {
        draw_text("Searching...",
                  RESULTS_PANEL_X + RESULTS_PANEL_W / 2 - 45,
                  RESULTS_PANEL_Y + RESULTS_PANEL_H / 2 - 20, 14, sf::Color(120, 180, 120));
        return;
    }

    // Before any search — show instructions
    if (!search_done_) {
        int cx = RESULTS_PANEL_X + 30;
        int cy = RESULTS_PANEL_Y + 120;
        draw_text("How to use File Explorer", cx, cy,       16, sf::Color(100, 160, 220), true);
        draw_text("1. Type a filename in the search box (top-left)",  cx, cy+35,  12, sf::Color(160,160,180));
        draw_text("2. Choose Name mode (search by filename)",          cx, cy+55,  12, sf::Color(160,160,180));
        draw_text("   or Content mode (search inside files)",          cx, cy+72,  12, sf::Color(140,140,160));
        draw_text("3. Adjust thread count with - / + buttons",         cx, cy+92,  12, sf::Color(160,160,180));
        draw_text("4. Press Enter or click Search",                    cx, cy+112, 12, sf::Color(160,160,180));
        draw_text("Results appear here. Scroll with mouse wheel.",     cx, cy+140, 12, sf::Color(100,140,100));
        draw_text("Tip: use simple words, e.g.  main   or  .cpp",      cx, cy+165, 11, sf::Color(100,100,80));
        return;
    }

    if (results_.empty()) {
        draw_text("No results found",
                  RESULTS_PANEL_X + RESULTS_PANEL_W / 2 - 55,
                  RESULTS_PANEL_Y + RESULTS_PANEL_H / 2 - 20, 14, sf::Color(80, 80, 110));
        return;
    }

    // Virtualized list rendering
    const int row_height = 44;
    int rows_visible = RESULTS_PANEL_H / row_height;
    size_t first_visible = scroll_offset_ / row_height;

    int y_base = RESULTS_PANEL_Y + 30;

    for (size_t i = first_visible; i < results_.size() && i < first_visible + rows_visible + 1; ++i) {
        int y_pos = y_base + static_cast<int>((i - first_visible) * row_height);

        // Skip if beyond panel bottom
        if (y_pos >= RESULTS_PANEL_Y + RESULTS_PANEL_H) {
            break;
        }

        // Alternating background
        sf::Color row_bg = (i % 2 == 0) ? sf::Color(18, 18, 26) : sf::Color(22, 22, 32);
        sf::RectangleShape row_rect(sf::Vector2f(RESULTS_PANEL_W, row_height));
        row_rect.setPosition(RESULTS_PANEL_X, y_pos);
        row_rect.setFillColor(row_bg);
        window_.draw(row_rect);

        const SearchResult& result = results_[i];

        // Filename (line 1)
        std::string filename = std::filesystem::path(result.path).filename().string();
        draw_text(filename, RESULTS_PANEL_X + 10, y_pos + 6, 13, sf::Color(200, 200, 220));

        // Full path (line 2) - truncated
        std::string truncated_path = truncate(result.path, 70);
        draw_text(truncated_path, RESULTS_PANEL_X + 10, y_pos + 22, 11, sf::Color(80, 80, 110));

        // File size in KB (right side)
        double size_kb = static_cast<double>(result.file_size) / 1024.0;
        std::string size_str;
        if (size_kb < 1.0) {
            size_str = "< 1 KB";
        } else if (size_kb < 1024.0) {
            size_str = std::to_string(static_cast<int>(size_kb)) + " KB";
        } else {
            size_str = std::to_string(static_cast<int>(size_kb / 1024.0)) + " MB";
        }
        int size_x = RESULTS_PANEL_X + RESULTS_PANEL_W - 80;
        draw_text(size_str, size_x, y_pos + 14, 11, sf::Color(60, 140, 100));
    }
}

void GUIManager::draw_bar(int x, int y, int w, int h, float fraction, sf::Color col) {
    // Draw background (empty bar)
    sf::RectangleShape bg(sf::Vector2f(w, h));
    bg.setPosition(x, y);
    bg.setFillColor(sf::Color(40, 40, 52));
    window_.draw(bg);

    // Draw filled portion
    float filled_w = w * std::max(0.f, std::min(1.f, fraction));
    sf::RectangleShape fill(sf::Vector2f(filled_w, h));
    fill.setPosition(x, y);
    fill.setFillColor(col);
    window_.draw(fill);
}

void GUIManager::draw_perf_panel(float dt) {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    draw_panel_bg(PERF_PANEL_X, PERF_PANEL_Y, PERF_PANEL_W, PERF_PANEL_H,
                  sf::Color(12, 12, 18), sf::Color(50, 50, 70));

    perf_anim_ += dt * 0.8f;
    perf_anim_ = std::min(1.0f, perf_anim_);

    double max_time = std::max(t_seq_, t_par_);
    if (max_time <= 0) max_time = t_par_ > 0 ? t_par_ : 1.0;

    // Bar 1: Sequential
    if (t_seq_ > 0) {
        double seq_fraction = (t_seq_ / max_time) * perf_anim_;
        draw_bar(120, 550, 600, 16, seq_fraction, sf::Color(180, 80, 60));
        draw_text("Sequential", 20, 547, 12, sf::Color(140, 140, 160));

        std::ostringstream oss_seq;
        oss_seq << std::fixed << std::setprecision(2) << t_seq_ << " ms";
        draw_text(oss_seq.str(), 730, 547, 12, sf::Color::White);
    } else {
        draw_bar(120, 550, 600, 16, 0.0f, sf::Color(60, 60, 80));
        draw_text("Sequential", 20, 547, 12, sf::Color(120, 120, 140));
        draw_text("N/A", 740, 547, 12, sf::Color(120, 120, 140));
    }

    // Bar 2: Parallel
    if (t_par_ > 0) {
        double par_fraction = (t_par_ / max_time) * perf_anim_;
        draw_bar(120, 576, 600, 16, par_fraction, sf::Color(60, 160, 120));
        draw_text("Parallel", 20, 573, 12, sf::Color(140, 140, 160));

        std::ostringstream oss_par;
        oss_par << std::fixed << std::setprecision(2) << t_par_ << " ms";
        draw_text(oss_par.str(), 730, 573, 12, sf::Color::White);
    }

    // Performance metrics line
    std::ostringstream oss_metrics;
    double speedup = (t_seq_ > 0 && t_par_ > 0) ? t_seq_ / t_par_ : 1.0;
    double efficiency = (t_seq_ > 0 && t_par_ > 0 && threads_used_ > 0)
                        ? (speedup / threads_used_) * 100.0
                        : 0.0;

    oss_metrics << std::fixed << std::setprecision(2)
                << "Speedup: " << speedup << "x   "
                << "Efficiency: " << efficiency << "%   "
                << "Threads: " << threads_used_;

    draw_text(oss_metrics.str(), 20, 606, 12, sf::Color(140, 200, 160));
}

void GUIManager::draw_node_panel() {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    // Background
    draw_panel_bg(NODE_PANEL_X, NODE_PANEL_Y, NODE_PANEL_W, NODE_PANEL_H,
                  sf::Color(16, 16, 24), sf::Color(50, 50, 70));

    // Title
    draw_text("Threads", NODE_PANEL_X + 10, NODE_PANEL_Y + 10, 12, sf::Color(100, 100, 130));

    // Draw thread status badges
    for (size_t i = 0; i < thread_statuses_.size(); ++i) {
        int y_pos = NODE_PANEL_Y + 30 + static_cast<int>(i * 36);

        if (y_pos + 26 > NODE_PANEL_Y + NODE_PANEL_H) {
            break;  // Clip if beyond panel
        }

        // Determine color based on status
        sf::Color badge_color;
        const std::string& status = thread_statuses_[i];
        if (status == "BUSY") {
            badge_color = sf::Color(180, 120, 40);
        } else if (status == "DONE") {
            badge_color = sf::Color(40, 160, 80);
        } else {
            badge_color = sf::Color(50, 50, 70);  // IDLE or unknown
        }

        // Thread label
        std::string thread_label = "T" + std::to_string(i + 1);
        draw_text(thread_label, NODE_PANEL_X + 10, y_pos + 5, 12, sf::Color(100, 100, 130));

        // Status badge
        draw_panel_bg(NODE_PANEL_X + 35, y_pos, 150, 26, badge_color, sf::Color(80, 80, 100));
        draw_text(status, NODE_PANEL_X + 45, y_pos + 6, 11, sf::Color::White);
    }
}

void GUIManager::handle_events(sf::Event& e) {
    bool trigger_search = false;
    std::string query_snapshot;
    bool content_snapshot = false;
    int threads_snapshot = 1;
    std::string next_root;
    bool open_root_picker = false;

    if (e.type == sf::Event::Closed) {
        window_.close();
        return;
    }

    if (e.type == sf::Event::Resized) {
        sf::FloatRect view(0.f, 0.f,
                           static_cast<float>(e.size.width),
                           static_cast<float>(e.size.height));
        window_.setView(sf::View(view));
        return;
    }

    {
        std::lock_guard<std::mutex> lock(gui_data_mutex_);

        if (e.type == sf::Event::TextEntered) {
            if (e.text.unicode >= 32 && e.text.unicode < 127) {
                search_query_ += static_cast<char>(e.text.unicode);
            }
        }
        else if (e.type == sf::Event::KeyPressed) {
            if (e.key.control && e.key.code == sf::Keyboard::V) {
                sf::String clip = sf::Clipboard::getString();
                search_query_ += clip.toAnsiString();
            } else if (e.key.control && e.key.code == sf::Keyboard::C) {
                sf::Clipboard::setString(search_query_);
            } else if (e.key.control && e.key.code == sf::Keyboard::X) {
                sf::Clipboard::setString(search_query_);
                search_query_.clear();
            } else if (e.key.code == sf::Keyboard::BackSpace) {
                if (!search_query_.empty()) search_query_.pop_back();
            } else if (e.key.code == sf::Keyboard::Return) {
                if (!is_searching_ && !search_query_.empty()) {
                    trigger_search = true;
                    query_snapshot = search_query_;
                    content_snapshot = content_mode_;
                    threads_snapshot = n_threads_;
                }
            }
        }
        else if (e.type == sf::Event::MouseWheelScrolled) {
            int mouse_x = sf::Mouse::getPosition(window_).x;
            int mouse_y = sf::Mouse::getPosition(window_).y;

            if (mouse_x >= RESULTS_PANEL_X && mouse_x < RESULTS_PANEL_X + RESULTS_PANEL_W &&
                mouse_y >= RESULTS_PANEL_Y && mouse_y < RESULTS_PANEL_Y + RESULTS_PANEL_H) {
                scroll_offset_ -= static_cast<int>(e.mouseWheelScroll.delta * 22);
                int max_scroll = static_cast<int>(results_.size()) * 44 - RESULTS_PANEL_H;
                scroll_offset_ = std::max(0, scroll_offset_);
                if (max_scroll > 0) scroll_offset_ = std::min(scroll_offset_, max_scroll);
            }
            else if (mouse_x >= DIR_PANEL_X && mouse_x < DIR_PANEL_X + DIR_PANEL_W &&
                     mouse_y >= DIR_PANEL_Y && mouse_y < DIR_PANEL_Y + DIR_PANEL_H) {
                dir_scroll_offset_ -= static_cast<int>(e.mouseWheelScroll.delta * 22);
                int max_dir = std::max(0, static_cast<int>(dir_entries_.size()) * 22 - (DIR_PANEL_H - 32));
                dir_scroll_offset_ = std::max(0, std::min(dir_scroll_offset_, max_dir));
            }
        }
        else if (e.type == sf::Event::MouseMoved) {
            int mx = e.mouseMove.x;
            int my = e.mouseMove.y;
            hovered_dir_index_ = -1;
            if (mx >= DIR_PANEL_X && mx < DIR_PANEL_X + DIR_PANEL_W &&
                my >= DIR_PANEL_Y + 32 && my < DIR_PANEL_Y + DIR_PANEL_H) {
                const int entry_h = 22;
                int rel = (my - (DIR_PANEL_Y + 32)) + dir_scroll_offset_;
                int idx = rel / entry_h;
                if (idx >= 0 && idx < static_cast<int>(dir_entries_.size())) {
                    hovered_dir_index_ = idx;
                }
            }
        }
        else if (e.type == sf::Event::MouseButtonPressed) {
            int mx = e.mouseButton.x;
            int my = e.mouseButton.y;

            if (mx >= 720 && mx < 810 && my >= 9 && my < 41) {
                if (!is_searching_ && !search_query_.empty()) {
                    trigger_search = true;
                    query_snapshot = search_query_;
                    content_snapshot = content_mode_;
                    threads_snapshot = n_threads_;
                }
            }

            // Root picker button
            if (mx >= 820 && mx < 900 && my >= 9 && my < 41) {
                open_root_picker = true;
            }

            if (mx >= 660 && mx < 685 && my >= 9 && my < 41) {
                if (n_threads_ > 1) n_threads_--;
            }

            if (mx >= 690 && mx < 715 && my >= 9 && my < 41) {
                if (n_threads_ < 16) n_threads_++;
            }

            if (mx >= 420 && mx < 485 && my >= 9 && my < 41) {
                content_mode_ = false;
            }

            if (mx >= 490 && mx < 555 && my >= 9 && my < 41) {
                content_mode_ = true;
            }

            if (mx >= DIR_PANEL_X && mx < DIR_PANEL_X + DIR_PANEL_W &&
                my >= DIR_PANEL_Y + 32 && my < DIR_PANEL_Y + DIR_PANEL_H) {
                const int entry_h = 22;
                int rel = (my - (DIR_PANEL_Y + 32)) + dir_scroll_offset_;
                int idx = rel / entry_h;
                if (idx >= 0 && idx < static_cast<int>(dir_entries_.size())) {
                    const std::string& entry = dir_entries_[idx];
                    bool is_dir = (!entry.empty() && (entry.back() == '/' || entry.back() == '\\'));
                    if (is_dir) {
                        std::string clean = entry;
                        if (!clean.empty() && (clean.back() == '/' || clean.back() == '\\')) clean.pop_back();
                        std::filesystem::path next = std::filesystem::path(current_root_) / clean;
                        next_root = next.string();
                    }
                }
            }
        }
    }

    if (open_root_picker) {
        std::string picked = pick_directory();
        if (!picked.empty()) {
            set_directory_root(picked);
        }
    }

    if (!next_root.empty()) {
        set_directory_root(next_root);
    }

    if (trigger_search && on_search_requested) {
        on_search_requested(query_snapshot, content_snapshot, threads_snapshot);
    }
}

std::string GUIManager::pick_directory() {
#ifdef _WIN32
    BROWSEINFO bi = { 0 };
    bi.lpszTitle = "Select a search root directory";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_EDITBOX;

    LPITEMIDLIST pidl = SHBrowseForFolder(&bi);
    if (pidl) {
        char path[MAX_PATH];
        if (SHGetPathFromIDList(pidl, path)) {
            CoTaskMemFree(pidl);
            return std::string(path);
        }
        CoTaskMemFree(pidl);
    }
#endif
    return {};
}

void GUIManager::run() {
    sf::Clock clock;

    while (window_.isOpen()) {
        float dt = clock.restart().asSeconds();

        try {
            sf::Event e;
            while (window_.pollEvent(e)) {
                handle_events(e);
            }

            window_.clear(sf::Color(10, 10, 16));
            draw_search_bar();
            draw_dir_panel();
            draw_results_panel();
            draw_perf_panel(dt);
            draw_node_panel();
            window_.display();
        } catch (const std::exception& ex) {
            std::cerr << "GUI error: " << ex.what() << "\n";
        } catch (...) {
            std::cerr << "GUI error: unknown\n";
        }
    }
}

std::string GUIManager::truncate(const std::string& s, size_t max_len) {
    if (s.length() <= max_len) {
        return s;
    }
    return s.substr(0, max_len) + "...";
}

// Setter methods
void GUIManager::set_directory_root(const std::string& path) {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    current_root_ = path;
    dir_entries_.clear();
    dir_scroll_offset_ = 0;
    try {
        for (const auto& entry : std::filesystem::directory_iterator(
                path, std::filesystem::directory_options::skip_permission_denied)) {
            std::error_code ec;
            std::string name = entry.path().filename().string();
            if (entry.is_directory(ec) && !ec)
                dir_entries_.push_back(name + "/");
            else if (entry.is_regular_file(ec) && !ec)
                dir_entries_.push_back(name);
        }
        // Sort: dirs first, then files
        std::stable_sort(dir_entries_.begin(), dir_entries_.end(),
            [](const std::string& a, const std::string& b) {
                bool a_dir = (!a.empty() && (a.back() == '/' || a.back() == '\\'));
                bool b_dir = (!b.empty() && (b.back() == '/' || b.back() == '\\'));
                if (a_dir != b_dir) return a_dir > b_dir;
                return a < b;
            });
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error reading directory: " << e.what() << std::endl;
    }
}

void GUIManager::set_results(const std::vector<SearchResult>& results) {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    results_ = results;
    scroll_offset_ = 0;
    perf_anim_ = 0.f;
    search_done_ = true;  // Mark that at least one search has completed
}

void GUIManager::set_perf(double t_seq_ms, double t_par_ms, int threads) {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    t_seq_ = t_seq_ms;
    t_par_ = t_par_ms;
    threads_used_ = threads;
    perf_anim_ = 0.f;
}

void GUIManager::set_thread_statuses(const std::vector<std::string>& statuses) {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    thread_statuses_ = statuses;
}

void GUIManager::set_searching(bool is_searching) {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    is_searching_ = is_searching;
}

std::string GUIManager::get_current_root() const {
    std::lock_guard<std::mutex> lock(gui_data_mutex_);
    return current_root_;
}
