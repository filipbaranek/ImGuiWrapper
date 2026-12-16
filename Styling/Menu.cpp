#include "Menu.h"

namespace ui::styling
{
    namespace
    {
        void pushOptionalColor(ImGuiCol idx, const std::optional<ImVec4>& color, AppliedStyling& styles)
        {
            if (color.has_value())
            {
                ImGui::PushStyleColor(idx, *color);
                ++styles.appliedColorStyles;
            }
        }

        void popAppliedStyles(AppliedStyling& styles, ImFont* font)
        {
            if (font != nullptr)
            {
                ImGui::PopFont();
            }
            styles.popAll();
        }
    } // namespace

    bool Menu::beginBar(MenuBarConfig& config)
    {
        if (config.font != nullptr)
        {
            ImGui::PushFont(config.font);
        }

        pushOptionalColor(ImGuiCol_MenuBarBg, config.background, config.styles);
        pushOptionalColor(ImGuiCol_Text, config.textColor, config.styles);
        pushOptionalColor(ImGuiCol_HeaderHovered, config.itemHoveredColor, config.styles);
        pushOptionalColor(ImGuiCol_HeaderActive, config.itemActiveColor, config.styles);
        pushOptionalColor(ImGuiCol_Header, config.itemActiveColor, config.styles);

        if (config.type == MenuBarType::MainMenu)
        {
            ImGuiStyle& style = ImGui::GetStyle();
            ImVec2 framePadding = style.FramePadding;
            framePadding.y = (36.0f - ImGui::GetTextLineHeight()) * 0.5f;
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, framePadding);
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,
                ImVec2(style.ItemSpacing.x, style.ItemSpacing.y * config.heightScale));
            config.styles.appliedVarStyles += 2;

            if (!ImGui::BeginMainMenuBar())
            {
                popAppliedStyles(config.styles, config.font);
                return false;
            }

            if (config.leftOffsetRatio > 0.0f)
            {
                const float offset =
                    ImGui::GetMainViewport()->Size.x * config.leftOffsetRatio;
                ImGui::Dummy(ImVec2(offset, 0.0f));
                ImGui::SameLine(0.0f, 0.0f);
            }

            return true;
        }
        if (!ImGui::BeginMenuBar())
        {
            popAppliedStyles(config.styles, config.font);
            return false;
        }
        return true;
    }

    void Menu::endBar(MenuBarConfig& config)
    {
        if (config.type == MenuBarType::MainMenu)
        {
            ImGui::EndMainMenuBar();
        }
        else
        {
            ImGui::EndMenuBar();
        }
        popAppliedStyles(config.styles, config.font);
    }

    bool Menu::beginMenu(const char* name)
    {
        return ImGui::BeginMenu(name);
    }

    bool Menu::beginMenu(MenuConfig& config, const char* name)
    {
        if (config.font != nullptr)
        {
            ImGui::PushFont(config.font);
        }

        pushOptionalColor(ImGuiCol_PopupBg, config.popupBackground, config.styles);
        pushOptionalColor(ImGuiCol_Border, config.borderColor, config.styles);
        pushOptionalColor(ImGuiCol_Text, config.textColor, config.styles);
        pushOptionalColor(ImGuiCol_HeaderHovered, config.itemHoveredColor, config.styles);
        pushOptionalColor(ImGuiCol_HeaderActive, config.itemActiveColor, config.styles);

        if (!ImGui::BeginMenu(name))
        {
            popAppliedStyles(config.styles, config.font);
            return false;
        }
        return true;
    }

    void Menu::endMenu()
    {
        ImGui::EndMenu();
    }

    void Menu::endMenu(MenuConfig& config)
    {
        ImGui::EndMenu();
        popAppliedStyles(config.styles, config.font);
    }

    bool Menu::renderItem(MenuItemConfig& config,
                          const char* name,
                          const std::function<void()>& action)
    {
        if (config.font != nullptr)
        {
            ImGui::PushFont(config.font);
        }
        pushOptionalColor(ImGuiCol_Text, config.textColor, config.styles);
        pushOptionalColor(ImGuiCol_HeaderHovered, config.hoveredColor, config.styles);
        pushOptionalColor(ImGuiCol_HeaderActive, config.activeColor, config.styles);

        const bool activated = ImGui::MenuItem(
            name,
            config.shortcut.c_str(),
            config.selected,
            config.enabled);

        popAppliedStyles(config.styles, config.font);

        if (activated && action)
        {
            action();
        }
        return activated;
    }

    void Menu::renderSeparator()
    {
        ImGui::Separator();
    }
}
#include "Menu.h"
