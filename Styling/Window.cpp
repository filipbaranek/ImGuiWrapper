#include "Window.h"
#include "Utils/VisibilityHandler.h"
#include "imgui_internal.h"

namespace ui::styling
{

    namespace
    {
        void checkResolutionInRange(const std::string& layer, float height, float width, float minHeight, float minWidth)
        {
            static constexpr int fullWidth  = 1920;
            static constexpr int fullHeight = 1080;
            
            const int minResWidth  = fullWidth * minWidth;
            const int minResHeight = fullHeight * minHeight;

            if (width < minResWidth || height < minResHeight)
            {
                VisibilityHandler::setOutOfRange(layer);
            }
            else
            {
                VisibilityHandler::setInRange(layer);
            }
        }

        void initPosAndSize(WindowConfig& config, bool isPosResponsive)
        {
            auto& posConfig  = config.pos;
            auto& sizeConfig = config.size;

            const ImGuiViewport* viewport = ImGui::GetMainViewport();

            const ImVec2 vpPos  = viewport->Pos;
            const ImVec2 vpSize = viewport->Size;

            if (isPosResponsive)
            {
                posConfig.rawPos = ImVec2(vpPos.x + posConfig.posX * vpSize.x, vpPos.y + posConfig.posY * vpSize.y);
            }
            sizeConfig.rawSize = ImVec2(
                sizeConfig.width * vpSize.x,
                sizeConfig.height * vpSize.y - sizeConfig.subtractHeight);

            if (config.checkResolution)
            {
                checkResolutionInRange(config.layerName, vpSize.y, vpSize.x, sizeConfig.minHeight, sizeConfig.minWidth);
            }
            else
            {
                VisibilityHandler::setInRange(config.layerName);
            }
            
        }
    } // namespace

    void Window::setPosAndSize(WindowConfig& config)
    {
        bool isPosResponsive = true;

        initPosAndSize(config, isPosResponsive);
    }

    void Window::setRelativePosAndSize(WindowConfig& config)
    {
        bool isPosResponsive = false;

        initPosAndSize(config, isPosResponsive);
    }

    void Window::init(WindowConfig& config)
    {
        // Applied here, right before ImGui::Begin, so a hidden window (which never calls Begin)
        // doesn't leak its pos/size into the next ImGui window
        auto viewPort = ImGui::GetMainViewport();
        const bool viewportSizeChanged =
            config.viewPortSize.x != viewPort->Size.x || config.viewPortSize.y != viewPort->Size.y;
        if (viewportSizeChanged) {
            config.viewPortSize = viewPort->Size;
            ImGui::SetNextWindowPos(config.pos.rawPos, ImGuiCond_Always);
        }
        if (viewportSizeChanged || (config.flags & ImGuiWindowFlags_NoResize) != 0) {
            ImGui::SetNextWindowSize(config.size.rawSize, ImGuiCond_Always);
        }
        

        

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, config.rounding);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, config.backgroundColor);
        ImGui::PushStyleColor(ImGuiCol_TitleBg, config.titleBar.background);
        ImGui::PushStyleColor(ImGuiCol_TitleBgActive, config.titleBar.background);
        ImGui::PushStyleColor(ImGuiCol_TitleBgCollapsed, config.titleBar.background);
        ImGui::PushFont(config.titleBar.font);
        if (config.minWindowSize.has_value())
        {
            ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, *config.minWindowSize);
            ++config.styles.appliedVarStyles;
        }
        if (config.sizeConstraints.has_value())
        {
            ImVec2 minSize = config.sizeConstraints->first;
            ImVec2 maxSize = config.sizeConstraints->second;
            const bool lockHeight = minSize.y < 0.0f && maxSize.y < 0.0f;
            if (lockHeight)
            {
                minSize.y = config.size.rawSize.y;
                maxSize.y = config.size.rawSize.y;
            }

            const float maxAllowedWidth = viewPort->Size.x * config.size.maxWidth;
            const float maxAllowedHeight = viewPort->Size.y * config.size.maxHeight;
            if (maxSize.x >= 0.0f && maxSize.x > maxAllowedWidth)
            {
                maxSize.x = maxAllowedWidth;
            }
            if (!lockHeight && maxSize.y >= 0.0f && maxSize.y > maxAllowedHeight)
            {
                maxSize.y = maxAllowedHeight;
            }
            if (minSize.x >= 0.0f && maxSize.x < minSize.x)
            {
                maxSize.x = minSize.x;
            }
            if (!lockHeight && minSize.y >= 0.0f && maxSize.y < minSize.y)
            {
                maxSize.y = minSize.y;
            }
            ImGui::SetNextWindowSizeConstraints(
                minSize,
                maxSize);
        }
        const ImVec2 contentPadding = ImGui::GetStyle().WindowPadding;
        if (config.titleBar.custom)
        {
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{0.0f, 0.0f});
        }

        ImGuiWindowFlags windowFlags = config.flags;
        if (config.titleBar.custom)
        {
            windowFlags |= ImGuiWindowFlags_NoTitleBar;
        }
        ImGuiWindowClass win_class;
        win_class.DockNodeFlagsOverrideSet = ImGuiDockNodeFlags_NoTabBar;
        ImGui::SetNextWindowClass(&win_class);
        ImGui::Begin(config.name.c_str(), nullptr, windowFlags);
        const bool isWindowDocked = ImGui::IsWindowDocked();
        ImGuiWindow* currentWindow = ImGui::GetCurrentWindow();
        if (config.titleBar.custom)
        {
            ImGui::PopStyleVar();
        }

        config.size.realSize = ImGui::GetWindowSize();
        config.pos.rawPos = ImGui::GetWindowPos();
        config.pos.posX = (config.pos.rawPos.x - viewPort->Pos.x) / viewPort->Size.x;
        config.pos.posY = (config.pos.rawPos.y - viewPort->Pos.y) / viewPort->Size.y;

        if (config.titleBar.custom)
        {
            const float titleBarHeight = config.titleBar.height > 0.0f
                ? config.titleBar.height
                : ImGui::GetFrameHeight();
            const float frameHeight = ImGui::GetFrameHeight();
            const float titleBarLeftPadding = config.titleBar.leftPadding >= 0.0f
                ? config.titleBar.leftPadding
                : ImGui::GetStyle().WindowPadding.x;
            float verticalPadding = (titleBarHeight - frameHeight) * 0.5f;
            if (verticalPadding < 0.0f)
            {
                verticalPadding = 0.0f;
            }

            ImGui::PushStyleColor(ImGuiCol_ChildBg, config.titleBar.background);
            ImGui::PushStyleVar(
                ImGuiStyleVar_WindowPadding,
                ImVec2{titleBarLeftPadding, verticalPadding});
            ImGui::BeginChild(
                "##CustomTitleBar",
                ImVec2{0.0f, titleBarHeight},
                ImGuiChildFlags_None,
                ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

            float titleTextTopPadding =
                (titleBarHeight - ImGui::GetTextLineHeight()) * 0.5f;
            if (titleTextTopPadding < 0.0f)
            {
                titleTextTopPadding = 0.0f;
            }
            ImGui::SetCursorPos(ImVec2{titleBarLeftPadding, titleTextTopPadding});
            const std::size_t visibleNameLength = config.name.find("##");
            ImGui::TextUnformatted(
                config.name.c_str(),
                config.name.c_str() + (visibleNameLength == std::string::npos ? config.name.size() : visibleNameLength));
            if (isWindowDocked)
            {
                ImGui::SameLine();
                const char* undockLabel = config.titleBar.undockButtonLabel.empty()
                    ? "Undock"
                    : config.titleBar.undockButtonLabel.c_str();
                const float availWidth = ImGui::GetContentRegionAvail().x;
                const float pinSize = std::min(ImGui::GetFrameHeight(), 28.0f);
                const float rightMargin = availWidth * 0.01f;
                const float buttonWidth =
                    ImGui::CalcTextSize(undockLabel).x + ImGui::GetStyle().FramePadding.x * 2.0f;
                const float spacing = ImGui::GetStyle().ItemSpacing.x;
                const float pinOffset = config.titleBar.content
                    ? (pinSize + rightMargin + spacing)
                    : rightMargin;
                const float undockX =
                    ImGui::GetCursorPosX() + std::max(0.0f, availWidth - pinOffset - buttonWidth);
                const float undockY =
                    std::max(0.0f, (titleBarHeight - ImGui::GetTextLineHeight()) * 0.5f);
                ImGui::SetCursorPos(ImVec2{undockX, undockY});
                if (ImGui::SmallButton(undockLabel))
                {
                    ImGui::DockContextProcessUndockWindow(ImGui::GetCurrentContext(), currentWindow);
                }
            }
            if (config.titleBar.content)
            {
                ImGui::SameLine();
                config.titleBar.content();
            }

            const bool dragWindow =
                (config.flags & ImGuiWindowFlags_NoMove) == 0 &&
                ImGui::IsWindowHovered() &&
                ImGui::IsMouseDragging(ImGuiMouseButton_Left) &&
                !ImGui::IsAnyItemActive();
            const ImVec2 dragDelta = ImGui::GetIO().MouseDelta;
            ImGui::EndChild();
            ImGui::PopStyleVar();
            ImGui::PopStyleColor();
            ImGui::SetCursorPos(ImVec2{contentPadding.x, titleBarHeight + contentPadding.y});

            if (dragWindow)
            {
                const ImVec2 windowPos = ImGui::GetWindowPos();
                ImGui::SetWindowPos(ImVec2{windowPos.x + dragDelta.x, windowPos.y + dragDelta.y});
            }
        }
        
        config.styles.appliedColorStyles += 4;

        ++config.styles.appliedVarStyles;
    }

    void Window::destroy(WindowConfig& config)
    {
        ImGui::End();
        ImGui::PopFont();
        config.styles.popAll();
    }

    void Window::addToLayout(std::function<void()> asignComponents, const ImVec2& margin)
    {
        ui::styling::addToLayout(asignComponents, margin);
    }

} // ui::styling