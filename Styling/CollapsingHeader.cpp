#include "CollapsingHeader.h"
#include <algorithm>

namespace ui::styling
{

    bool CollapsingHeader::initConfig(
        const std::string& name,
        const std::string& id,
        CollapsingHeaderConfig& config,
        std::function<void(int)> renderHeaderContent)
    {
        const ImVec4 headerColor = renderHeaderContent ? Color::transparent : config.header;
        const ImVec4 headerHoveredColor = renderHeaderContent ? Color::transparent : config.headerHovered;
        const ImVec4 headerActiveColor = renderHeaderContent ? Color::transparent : config.headerActive;
        ImGui::PushStyleColor(ImGuiCol_Header, headerColor);
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, headerHoveredColor);
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, headerActiveColor);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, config.framePadding);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, config.frameRounding);

        config.styles.appliedColorStyles += 3;
        config.styles.appliedVarStyles += 2;
        if (!renderHeaderContent)
        {
            return ImGui::CollapsingHeader(name.c_str(), config.flags);
        }

        bool isOpen = false;
        const float availableWidth = ImGui::GetContentRegionAvail().x;
        const float labelWidth = ImGui::CalcTextSize(name.c_str()).x;
        const float minimumHeaderWidth = std::min(
            availableWidth,
            ImGui::GetFontSize() +
            labelWidth +
            ImGui::GetStyle().FramePadding.x * 2.0f);
        const float contentWidth = std::min(
            availableWidth * config.contentWidth,
            availableWidth - minimumHeaderWidth);
        const float headerWidth = availableWidth - contentWidth;

        ImGui::PushID(id.c_str());
        ImGui::PushStyleVar(
            ImGuiStyleVar_CellPadding,
            ImVec2{ImGui::GetStyle().CellPadding.x, 0.0f});
        const ImVec2 backgroundMin = ImGui::GetCursorScreenPos();
        const ImVec2 backgroundMax{
            backgroundMin.x + availableWidth,
            backgroundMin.y + ImGui::GetFrameHeight()};
        const bool isHovered = ImGui::IsMouseHoveringRect(backgroundMin, backgroundMax);
        const bool isActive = isHovered && ImGui::IsMouseDown(ImGuiMouseButton_Left);
        const ImVec4 backgroundColor = isActive
            ? config.headerActive
            : isHovered ? config.headerHovered : config.header;
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        drawList->PushClipRect(backgroundMin, backgroundMax, true);
        drawList->AddRectFilled(
            backgroundMin,
            backgroundMax,
            ImGui::GetColorU32(backgroundColor),
            config.frameRounding);
        drawList->PopClipRect();

        if (ImGui::BeginTable(
                "##CollapsingHeaderContent",
                4,
                ImGuiTableFlags_SizingFixedFit |
                    ImGuiTableFlags_NoBordersInBody |
                    ImGuiTableFlags_NoPadOuterX |
                    ImGuiTableFlags_NoPadInnerX |
                    ImGuiTableFlags_NoSavedSettings))
        {
            ImGui::TableSetupColumn("##Header", ImGuiTableColumnFlags_WidthFixed, headerWidth);
            const float positionWidth = contentWidth / 3.0f;
            ImGui::TableSetupColumn("##HeaderContentLeft", ImGuiTableColumnFlags_WidthFixed, positionWidth);
            ImGui::TableSetupColumn("##HeaderContentCenter", ImGuiTableColumnFlags_WidthFixed, positionWidth);
            ImGui::TableSetupColumn("##HeaderContentRight", ImGuiTableColumnFlags_WidthFixed, positionWidth);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            isOpen = ImGui::CollapsingHeader(name.c_str(), config.flags);
            for (int position = 0; position < 3; ++position)
            {
                ImGui::TableSetColumnIndex(position + 1);
                renderHeaderContent(position);
            }
            ImGui::EndTable();
        }
        ImGui::PopStyleVar();
        ImGui::PopID();
        return isOpen;
    }

    void CollapsingHeader::destroy(CollapsingHeaderConfig& config)
    {
        config.styles.popAll();
    }

    void CollapsingHeader::addToLayout(std::function<void()> assignComponents, const ImVec2& margin)
    {
        ui::styling::addToLayout(assignComponents, margin);
    }

} // namespace ui::styling
