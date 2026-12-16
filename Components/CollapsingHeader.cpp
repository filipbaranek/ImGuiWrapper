#include "CollapsingHeader.h"

namespace ui::components
{

    CollapsingHeader::CollapsingHeader(
        const std::string& name,
        std::shared_ptr<ui::styling::IConfig> config)
        : Component(name, std::move(config))
    {
    }

    void CollapsingHeader::render()
    {
        auto* collapsingHeaderConfig =
            dynamic_cast<ui::styling::CollapsingHeaderConfig*>(m_config.get());

        if (!collapsingHeaderConfig)
        {
            return;
        }

        std::function<void(int)> renderHeaderContent;
        if (!m_headerComponents.empty())
        {
            renderHeaderContent = [this](int position) {
                bool hasPreviousComponent = false;
                for (auto& headerComponent : m_headerComponents)
                {
                    if (static_cast<int>(headerComponent.position) != position ||
                        !headerComponent.component->isVisible())
                    {
                        continue;
                    }

                    if (hasPreviousComponent)
                    {
                        ImGui::SameLine();
                    }
                    headerComponent.component->render();
                    hasPreviousComponent = true;
                }
            };
        }

        const bool isOpen = ui::styling::CollapsingHeader::initConfig(
            displayNameWithId(),
            id(),
            *collapsingHeaderConfig,
            std::move(renderHeaderContent));
        if (!isOpen)
        {
            ui::styling::CollapsingHeader::destroy(*collapsingHeaderConfig);
            return;
        }

        Layout::renderLayouts(m_layouts);

        ui::styling::CollapsingHeader::destroy(*collapsingHeaderConfig);
    }

    Layout* CollapsingHeader::emplaceLayout(const ImVec2& margin)
    {
        m_layouts.emplace_back(std::make_unique<Layout>(margin));
        return m_layouts.back().get();
    }

} // namespace ui::components
