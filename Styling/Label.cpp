#include "Label.h"
#include "Components/Label.h"

namespace ui::styling
{

    void Label::init(LabelConfig *config)
    {
        ImGui::PushFont(config->font);
    }

    void Label::destroy(LabelConfig *config)
    {
        ImGui::PopFont();
    }
} // ui::styling