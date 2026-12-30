#pragma once
#include <string>

class Task {
public:
    Task(int id, std::string title );
    int id() const;
    const std::string& title() const;
    bool isDone() const;
    void markDone();
private:
    int id_;
    std::string title_;
    bool done_;
};