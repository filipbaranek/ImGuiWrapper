#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <imgui.h>

#include "Component.h"
#include "Layout.h"
#include "Styling/CollapsingHeader.h"

namespace ui::components
{

    enum class HeaderComponentPosition
    {
        Left,
        Center,
        Right
    };

    class CollapsingHeader : public Component
    {
    public:
        ~CollapsingHeader() override = default;

        void render() override;
        Layout* emplaceLayout(const ImVec2& margin = {});
        CollapsingHeader(const std::string& name, std::shared_ptr<ui::styling::IConfig> config);

        template<typename T, typename... Args>
        T* emplaceHeaderComponent(HeaderComponentPosition position, Args&&... args)
        {
            auto component = std::make_unique<T>(std::forward<Args>(args)...);
            T* rawComponent = component.get();
            m_headerComponents.push_back({position, std::move(component)});
            return rawComponent;
        }

        template<typename T, typename... Args>
        T* emplaceComponent(Layout* layout, Args&&... args)
        {
            layout->asignComponent(std::make_unique<T>(std::forward<Args>(args)...));
            return dynamic_cast<T*>(layout->components().back().get());
        }

    protected:
        std::vector<std::unique_ptr<Layout>> m_layouts;

    private:
        struct HeaderComponent
        {
            HeaderComponentPosition position;
            std::unique_ptr<Component> component;
        };

        std::vector<HeaderComponent> m_headerComponents;
    };

} // namespace ui::components
