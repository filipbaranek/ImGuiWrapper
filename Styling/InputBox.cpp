#include "InputBox.h"

namespace ui::styling
{

    void InputBox::initConfig(IConfig* config)
    {
        auto* inputBoxConfig = dynamic_cast<InputBoxConfig*>(config);

        ImGui::PushStyleColor(ImGuiCol_FrameBg, inputBoxConfig->background);
        ImGui::SetNextItemWidth(inputBoxConfig->width * ImGui::GetWindowSize().x);
        if (inputBoxConfig->font != nullptr)
        {
            ImGui::PushFont(inputBoxConfig->font);
        }

        ++inputBoxConfig->styles.appliedColorStyles;
    }

    void InputBox::destroy(IConfig* config)
    {
        auto* inputBoxConfig = dynamic_cast<InputBoxConfig*>(config);

        inputBoxConfig->styles.popAll();
        if (inputBoxConfig->font != nullptr)
        {
            ImGui::PopFont();
        }
    }

} // ui::styling