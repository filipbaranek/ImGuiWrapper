#pragma once
#include <vector>
#include "Components/Component.h"

namespace ui::components
{

    class Layout
    {
    public:
        Layout(const ImVec2& margin = {})
            : m_margin(margin)
            , m_isVisible(true)
        { }

        const bool isVisible() const
        {
            return m_isVisible;
        }

        const ImVec2& margin() const
        {
            return m_margin;
        }

        const std::vector<std::unique_ptr<Component>>& components() const
        {
            return m_components;
        }

        void reserveComponents(int count)
        {
            m_components.reserve(count);
        }

        void asignComponent(std::unique_ptr<Component> component)
        {
            m_components.emplace_back(std::move(component));
        }

        void setIsVisible(bool isVisible)
        {
            m_isVisible = isVisible;
        }

        static void renderLayouts(const std::vector<std::unique_ptr<Layout>>& layouts)
        {
            for (const auto& layout : layouts)
            {
                if (!layout->isVisible())
                {
                    continue;
                }

                ui::styling::addToLayout([&]() {
                    for (const auto& component : layout->components())
                    {
                        if (component->isVisible())
                        {
                            component->render();
                        }
                        else
                        {
                            ImGui::Dummy(ImVec2{0.0f, ImGui::GetFrameHeight()});
                        }
                    }
                }, layout->margin());
            }
        }

    private:
        bool                                                 m_isVisible;
        const ImVec2                                         m_margin;
        std::vector<std::unique_ptr<Component>> m_components;
    };

} // ui