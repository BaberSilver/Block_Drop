#pragma once

#include <optional>

#include "Menu.h"
#include "Settings.h"

Menu makeMainMenu(bool canContinue);
Menu makeOptionsMenu(const Settings& settings);
Menu makeControlsMenu(const Controls& controls, std::optional<Action> awaitingKey);

// Changes the setting behind a menu row. A positive direction moves to the next value.
void adjustSetting(Settings& settings, Command command, int direction);
