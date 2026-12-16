#pragma once
#include <functional>
#include <imgui.h>

namespace ui::styling
{

    struct AppliedStyling
    {
        int appliedColorStyles{};
        int appliedVarStyles{};

        void popAll()
        {
            if (appliedColorStyles > 0)
            {
                ImGui::PopStyleColor(appliedColorStyles);
                appliedColorStyles = 0;
            }
            if (appliedVarStyles > 0)
            {
                ImGui::PopStyleVar(appliedVarStyles);
                appliedVarStyles = 0;
            }
        }
    };

    inline void addToLayout(
        const std::function<void()>& assignComponents,
        const ImVec2& margin = {})
    {
        const ImVec2 windowSize = ImGui::GetWindowSize();
        const float marginX = windowSize.x * margin.x;
        const float marginY = windowSize.y * margin.y;

        if (marginX > 0.0f)
        {
            ImGui::Indent(marginX);
        }
        ImGui::Dummy(ImVec2{0.0f, marginY});
        ImGui::BeginGroup();

        assignComponents();

        ImGui::EndGroup();
        ImGui::Dummy(ImVec2{0.0f, marginY});
        if (marginX > 0.0f)
        {
            ImGui::Unindent(marginX);
        }
    }
    
    struct Color
    {
        static constexpr ImVec4 transparent     = ImVec4(0, 0, 0, 0);
        static constexpr ImVec4 white           = ImVec4(1, 1, 1, 1);
        static constexpr ImVec4 black           = ImVec4(0, 0, 0, 0);
        static constexpr ImVec4 gray            = ImVec4(0.15f, 0.15f, 0.17f, 0.85f);
        static constexpr ImVec4 darkGray        = ImVec4(0.1f, 0.1f, 0.1f, 0.8f);
        static constexpr ImVec4 lightGray       = ImVec4(0.25f, 0.25f, 0.25f, 1.0f);
        static constexpr ImVec4 transparentGray = ImVec4(0.15f, 0.15f, 0.17f, 0.70f);
        static constexpr ImVec4 titleBarOrange  = ImVec4(1.00f, 0.45f, 0.00f, 1.0f);
        static constexpr ImVec4 hoverOverOrange = ImVec4(1.0f, 0.55f, 0.0f, 0.35f);
        static constexpr ImVec4 onClickOrange   = ImVec4(1.0f, 0.55f, 0.0f, 0.55f);
        static constexpr ImVec4 selectedOrange  = ImVec4(1.0f, 0.55f, 0.0f, 0.35f);
    };

    struct IConfig
    {
        virtual ~IConfig() = default;
        AppliedStyling styles;
    };

    enum class TextTypes
    {
        CLASSIC,
        DISABLED,
        BULLET
    };

} // ui
