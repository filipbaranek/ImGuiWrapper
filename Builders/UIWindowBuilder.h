#pragma once
#include <Styling/Window.h>

class WindowPosConfigBuilder
{
public:
    WindowPosConfigBuilder()
        : m_config{}
    { }

    WindowPosConfigBuilder& relativePosition(bool relativePosition)
    {
        m_config.relativePosition = relativePosition;
        return *this;
    }

    WindowPosConfigBuilder& posX(float x)
    {
        m_config.posX = x;
        return *this;
    }

    WindowPosConfigBuilder& posY(float y)
    {
        m_config.posY = y;
        return *this;
    }

    WindowPosConfigBuilder& relativePosX(float x)
    {
        m_config.rawPos.x = x;
        return *this;
    }

    WindowPosConfigBuilder& relativePosY(float y)
    {
        m_config.rawPos.y = y;
        return *this;
    }

    ui::styling::WindowPosConfig&& build()
    {
        return std::move(m_config);   
    }

private:
    ui::styling::WindowPosConfig m_config;
};



class WindowSizeConfigBuilder
{
public:
    WindowSizeConfigBuilder()
        : m_config{}
    {
        m_config.minWidth  = 1.0f;
        m_config.minHeight = 1.0f;
    }

    WindowSizeConfigBuilder& width(float windowWidth)
    {
        m_config.width = windowWidth;
        return *this;
    }

    WindowSizeConfigBuilder& height(float windowHeight)
    {
        m_config.height = windowHeight;
        return *this;
    }

    WindowSizeConfigBuilder& subtractHeight(float pixels)
    {
        m_config.subtractHeight = pixels;
        return *this;
    }

    WindowSizeConfigBuilder& minWidth(float windowMinWidth)
    {
        m_config.minWidth = windowMinWidth;
        return *this;
    }

    WindowSizeConfigBuilder& minHeight(float windowMinHeight)
    {
        m_config.minHeight = windowMinHeight;
        return *this;
    }

    WindowSizeConfigBuilder& maxWidth(float windowMaxWidth)
    {
        m_config.maxWidth = windowMaxWidth;
        return *this;
    }

    WindowSizeConfigBuilder& maxHeight(float windowMaxHeight)
    {
        m_config.maxHeight = windowMaxHeight;
        return *this;
    }

    ui::styling::WindowSizeConfig&& build()
    {
        return std::move(m_config);
    }

private:
    ui::styling::WindowSizeConfig m_config;
};



class WindowTitleBarBuilder
{
public:
    WindowTitleBarBuilder()
        : m_config{}
    { }

    WindowTitleBarBuilder& background(const ImVec4& background)
    {
        m_config.background = background;
        return *this;
    }

    WindowTitleBarBuilder& font(ImFont* font)
    {
        m_config.font = font;
        return *this;
    }

    WindowTitleBarBuilder& custom(bool custom = true)
    {
        m_config.custom = custom;
        return *this;
    }

    WindowTitleBarBuilder& height(float height)
    {
        m_config.height = height;
        return *this;
    }

    WindowTitleBarBuilder& leftPadding(float leftPadding)
    {
        m_config.leftPadding = leftPadding;
        return *this;
    }

    WindowTitleBarBuilder& content(std::function<void()> content)
    {
        m_config.content = std::move(content);
        return *this;
    }

    WindowTitleBarBuilder& undockButtonLabel(std::string label)
    {
        m_config.undockButtonLabel = std::move(label);
        return *this;
    }

    ui::styling::WindowTitleBarConfig&& build()
    {
        return std::move(m_config);
    }

private:
    ui::styling::WindowTitleBarConfig m_config;
};



class WindowConfigBuilder
{
public:
    WindowConfigBuilder()
        : m_config{}
    { }

    WindowConfigBuilder& name(const std::string& name)
    {
        m_config.name = name;
        return *this;
    }

    WindowConfigBuilder& layerName(const std::string& name)
    {
        m_config.layerName = name;
        return *this;
    }

    WindowConfigBuilder& background(const ImVec4& background)
    {
        m_config.backgroundColor = background;
        return *this;
    }

    WindowConfigBuilder& rounding(float rounding)
    {
        m_config.rounding = rounding;
        return *this;
    }

    WindowConfigBuilder& flags(ImGuiWindowFlags flags)
    {
        m_config.flags = flags;
        return *this;
    }

    WindowConfigBuilder& pos(const ui::styling::WindowPosConfig& pos)
    {
        m_config.pos = pos;
        return *this;
    }

    WindowConfigBuilder& size(const ui::styling::WindowSizeConfig& size)
    {
        m_config.size = size;
        return *this;
    }

    WindowConfigBuilder& titleBar(const ui::styling::WindowTitleBarConfig& titleBar)
    {
        m_config.titleBar = titleBar;
        return *this;
    }

    WindowConfigBuilder& checkResolution(bool checkResolution)
    {
        m_config.checkResolution = checkResolution;
        return *this;
    }

    WindowConfigBuilder& minWindowSize(const ImVec2& minWindowSize)
    {
        m_config.minWindowSize = minWindowSize;
        return *this;
    }

    WindowConfigBuilder& sizeConstraints(const ImVec2& minSize, const ImVec2& maxSize)
    {
        m_config.sizeConstraints = std::make_pair(minSize, maxSize);
        return *this;
    }

    ui::styling::WindowConfig&& build()
    {
        if (m_config.name.empty())
        {
            throw std::logic_error("WindowConfig construction error: name parameter is mandatory");
        }
        if (m_config.layerName.empty())
        {
            m_config.layerName = m_config.name;
        }

        return std::move(m_config);
    }

private:
    ui::styling::WindowConfig m_config;
};
