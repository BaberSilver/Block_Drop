#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Controls.h"

enum class Command {
    Continue, NewGame, OpenOptions, Quit,
    MusicVolume, EffectsVolume, MusicTrack, Theme, BlockStyle, Ghost, StartLevel, Mouse,
    OpenControls, BindKey, ResetControls, Back
};

struct MenuItem {
    Command command;
    std::string label;
    Action action = Action::Count;
};

// A titled vertical list with one selected row.
class Menu {
public:
    Menu() = default;
    Menu(std::string title, std::vector<MenuItem> items, float top, float spacing)
        : title_(std::move(title)), items_(std::move(items)), top_(top), spacing_(spacing) {}

    const std::string& title() const { return title_; }
    const std::vector<MenuItem>& items() const { return items_; }
    std::size_t selectedIndex() const { return selected_; }
    const MenuItem& selected() const { return items_[selected_]; }
    float rowY(std::size_t index) const { return top_ + index * spacing_; }

    void select(std::size_t index) {
        if (index < items_.size()) selected_ = index;
    }

    void moveSelection(int step) {
        const int count = static_cast<int>(items_.size());
        selected_ = static_cast<std::size_t>((static_cast<int>(selected_) + step + count) % count);
    }

    std::optional<std::size_t> rowAt(float y) const {
        for (std::size_t i = 0; i < items_.size(); i++)
            if (y >= rowY(i) && y < rowY(i) + spacing_) return i;
        return std::nullopt;
    }

private:
    std::string title_;
    std::vector<MenuItem> items_;
    float top_ = 0.f;
    float spacing_ = 1.f;
    std::size_t selected_ = 0;
};
