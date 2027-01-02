#include "ui.hpp"
#include <clocale>
#include <string>
#include <curses.h>

namespace {
    struct CursesSession {
        CursesSession() {
            std::setlocale(LC_ALL, "");
            initscr();
            cbreak();
            noecho();
            keypad(stdscr, TRUE);
            curs_set(0);
        }
        ~CursesSession() { endwin(); }
    };

    void draw(const std::vector<Task>& tasks, int selected, int top) {
        erase();
        mvaddstr(0,0, "Trodo | arrows or j/k: move | q: quit");
        if (tasks.empty()) {
            mvaddstr(2,0,"No tasks yet.");
            refresh();
            return;
        }

        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);

        int row = 2;
        for (int i = top; i < static_cast<int>(tasks.size()) && row < max_y; ++i, ++row ) {
            if (i == selected) {
                attron(A_REVERSE);
            }
            std::string line = std::string(tasks[i].isDone() ? "[x] " : "[ ] ") + tasks[i].title();
            mvaddnstr(row, 0, line.c_str(), max_x - 1);

            if (i == selected) {
                attroff(A_REVERSE);
            }
        }
        refresh();
    }

}