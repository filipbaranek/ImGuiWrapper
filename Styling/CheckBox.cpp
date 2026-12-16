#include "CheckBox.h"
#include "Components/CheckBox.h"
#include <stdexcept>

namespace ui::styling
{

    namespace
    {

        void init(ui::components::CheckBox* checkBox, CheckBoxConfig* config)
        {
            ImGui::PushStyleColor(ImGuiCol_CheckMark, config->checkMarkColor);
            ImGui::PushStyleColor(ImGuiCol_FrameBg, config->background);
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, config->hoveredBackground);
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, config->activeBackground);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, config->framePadding);

            ImGui::Checkbox(checkBox->displayNameWithId().c_str(), checkBox->isChecked());

            config->styles.appliedColorStyles += 4;
            ++config->styles.appliedVarStyles;
        }

        void destroy(CheckBoxConfig* config)
        {
            config->styles.popAll();
        }

    } // namespace

    void CheckBox::render(ui::components::CheckBox* checkBox)
    {
        auto* config = dynamic_cast<CheckBoxConfig*>(checkBox->config());
        if (config == nullptr)
        {
            throw std::invalid_argument("CheckBox requires a CheckBoxConfig");
        }

        init(checkBox, config);
        destroy(config);
    }

} // ui::styling