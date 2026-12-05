#pragma once

enum class MenuOption { Continue, NewGame };

class Menu {
public:
    void open(bool canContinue) {
        canContinue_ = canContinue;
        selected_ = canContinue ? MenuOption::Continue : MenuOption::NewGame;
    }

    void selectOtherOption() {
        if (!canContinue_) return;
        selected_ = selected_ == MenuOption::Continue ? MenuOption::NewGame : MenuOption::Continue;
    }

    bool canContinue() const { return canContinue_; }
    MenuOption selected() const { return selected_; }

private:
    bool canContinue_ = false;
    MenuOption selected_ = MenuOption::NewGame;
};
