#pragma once
#include <imgui.h>
#include <string>
#include <functional>
#include <optional>
#include <utility>
#include "Common.h"

namespace ui::styling
{

    struct WindowPosConfig
    {
        bool   relativePosition;
        float  posX;              // represents percentage of screen to achieve responsive design
        float  posY;              // represents percentage of screen to achieve responsive design
        ImVec2 rawPos;            // used automaticly by IWindow class
    };

    struct WindowSizeConfig
    {
        float  width;       // represents percentage of screen to achieve responsive design - implicitly responsive (no need to define)
        float  height;      // represents percentage of screen to achieve responsive design - implicitly responsive (no need to define)
        float  subtractHeight = 0.0f;
        float  minWidth;    // represents percentage of screen to achieve responsive design
        float  minHeight;   // represents percentage of screen to achieve responsive design
        float  maxWidth = 1.0f;  // Maximum window width as a fraction of the viewport
        float  maxHeight = 1.0f; // Maximum window height as a fraction of the viewport
        ImVec2 rawSize;     // used automaticly by IWindow class
        ImVec2 realSize;    // auto fit size value
        
    };

    struct WindowTitleBarConfig
    {
        ImVec4  background;
        ImFont* font;
        bool custom = false;
        float height = 0.0f;
        float leftPadding = -1.0f;
        std::string undockButtonLabel = "Undock";
        std::function<void()> content;
    };

    struct WindowConfig
    {
        std::string          name;
        std::string          layerName;
        ImVec4               backgroundColor;
        float                rounding;
        ImGuiWindowFlags     flags;
        WindowPosConfig      pos;
        WindowSizeConfig     size;
        WindowTitleBarConfig titleBar;
        AppliedStyling       styles;
        ImVec2               viewPortSize;
        bool                 checkResolution = true;
        std::optional<ImVec2> minWindowSize;
        std::optional<std::pair<ImVec2, ImVec2>> sizeConstraints;
    };

    class Window
    {
    public:
        Window() = delete;

        static void setPosAndSize(WindowConfig& config);

        static void setRelativePosAndSize(WindowConfig& config);

        static void init(WindowConfig& config);

        static void destroy(WindowConfig& config);

        static void addToLayout(std::function<void()> asignComponents, const ImVec2& margin = {});
    };
} // ui::styling