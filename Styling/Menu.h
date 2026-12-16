#pragma once

#include <imgui.h>
#include <functional>
#include <optional>
#include <string>
#include "Common.h"

namespace ui::styling
{
    enum class MenuBarType
    {
        WindowMenu,
        MainMenu
    };

    struct MenuBarConfig : IConfig
    {
        MenuBarType type = MenuBarType::WindowMenu;
        float heightScale = 1.25f;
        float leftOffsetRatio = 0.0f;
        std::optional<float> controlsPosY;
        std::optional<ImVec4> background;
        std::optional<ImVec4> textColor;
        std::optional<ImVec4> itemHoveredColor;
        std::optional<ImVec4> itemActiveColor;
        ImFont* font = nullptr;
    };

    struct MenuConfig : IConfig
    {
        std::optional<ImVec4> popupBackground;
        std::optional<ImVec4> borderColor;
        std::optional<ImVec4> textColor;
        std::optional<ImVec4> itemHoveredColor;
        std::optional<ImVec4> itemActiveColor;
        ImFont* font = nullptr;
    };

    struct MenuItemConfig : IConfig
    {
        std::string shortcut;
        bool enabled = true;
        bool selected = false;
        std::optional<ImVec4> textColor;
        std::optional<ImVec4> hoveredColor;
        std::optional<ImVec4> activeColor;
        ImFont* font = nullptr;
    };

    struct MenuSeparatorConfig : IConfig
    {
    };

    class Menu
    {
    public:
        Menu() = delete;

        static bool beginBar(MenuBarConfig& config);
        static void endBar(MenuBarConfig& config);
        static bool beginMenu(const char* name);
        static bool beginMenu(MenuConfig& config, const char* name);
        static void endMenu();
        static void endMenu(MenuConfig& config);
        static bool renderItem(MenuItemConfig& config,
                               const char* name,
                               const std::function<void()>& action);
        static void renderSeparator();
    };
}
#pragma once
