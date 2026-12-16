#pragma once

#include <memory>
#include <utility>

#include "Styling/Menu.h"

class MenuBarConfigBuilder
{
public:
    MenuBarConfigBuilder& type(ui::styling::MenuBarType type)
    {
        m_config.type = type;
        return *this;
    }

    MenuBarConfigBuilder& heightScale(float heightScale)
    {
        m_config.heightScale = heightScale;
        return *this;
    }


    MenuBarConfigBuilder& leftOffsetRatio(float leftOffsetRatio)
    {
        m_config.leftOffsetRatio = leftOffsetRatio;
        return *this;
    }

    MenuBarConfigBuilder& controlsPosY(float posY)
    {
        m_config.controlsPosY = posY;
        return *this;
    }

    MenuBarConfigBuilder& background(const ImVec4& background)
    {
        m_config.background = background;
        return *this;
    }

    MenuBarConfigBuilder& textColor(const ImVec4& textColor)
    {
        m_config.textColor = textColor;
        return *this;
    }

    MenuBarConfigBuilder& itemHoveredColor(const ImVec4& itemHoveredColor)
    {
        m_config.itemHoveredColor = itemHoveredColor;
        return *this;
    }

    MenuBarConfigBuilder& itemActiveColor(const ImVec4& itemActiveColor)
    {
        m_config.itemActiveColor = itemActiveColor;
        return *this;
    }

    MenuBarConfigBuilder& font(ImFont* font)
    {
        m_config.font = font;
        return *this;
    }



    std::shared_ptr<ui::styling::MenuBarConfig> build()
    {
        return std::make_shared<ui::styling::MenuBarConfig>(std::move(m_config));
    }

private:
    ui::styling::MenuBarConfig m_config{};
};

class MenuConfigBuilder
{
public:
    MenuConfigBuilder& popupBackground(const ImVec4& popupBackground)
    {
        m_config.popupBackground = popupBackground;
        return *this;
    }

    MenuConfigBuilder& borderColor(const ImVec4& borderColor)
    {
        m_config.borderColor = borderColor;
        return *this;
    }

    MenuConfigBuilder& textColor(const ImVec4& textColor)
    {
        m_config.textColor = textColor;
        return *this;
    }

    MenuConfigBuilder& itemHoveredColor(const ImVec4& itemHoveredColor)
    {
        m_config.itemHoveredColor = itemHoveredColor;
        return *this;
    }

    MenuConfigBuilder& itemActiveColor(const ImVec4& itemActiveColor)
    {
        m_config.itemActiveColor = itemActiveColor;
        return *this;
    }

    MenuConfigBuilder& font(ImFont* font)
    {
        m_config.font = font;
        return *this;
    }

    std::shared_ptr<ui::styling::MenuConfig> build()
    {
        return std::make_shared<ui::styling::MenuConfig>(std::move(m_config));
    }

private:
    ui::styling::MenuConfig m_config{};
};

class MenuItemConfigBuilder
{
public:
    MenuItemConfigBuilder& shortcut(const std::string& shortcut)
    {
        m_config.shortcut = shortcut;
        return *this;
    }

    MenuItemConfigBuilder& enabled(bool enabled)
    {
        m_config.enabled = enabled;
        return *this;
    }

    MenuItemConfigBuilder& selected(bool selected)
    {
        m_config.selected = selected;
        return *this;
    }

    MenuItemConfigBuilder& textColor(const ImVec4& textColor)
    {
        m_config.textColor = textColor;
        return *this;
    }

    MenuItemConfigBuilder& hoveredColor(const ImVec4& hoveredColor)
    {
        m_config.hoveredColor = hoveredColor;
        return *this;
    }

    MenuItemConfigBuilder& activeColor(const ImVec4& activeColor)
    {
        m_config.activeColor = activeColor;
        return *this;
    }

    MenuItemConfigBuilder& font(ImFont* font)
    {
        m_config.font = font;
        return *this;
    }

    std::shared_ptr<ui::styling::MenuItemConfig> build()
    {
        return std::make_shared<ui::styling::MenuItemConfig>(std::move(m_config));
    }

private:
    ui::styling::MenuItemConfig m_config{};
};
#pragma once
