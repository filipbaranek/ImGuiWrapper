#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <functional>

#include "Component.h"
#include "Layout.h"
#include "Styling/Menu.h"
#include "Components/ImageButton.h"

namespace ui::components
{
    class MenuItem;

    class Menu : public Component
    {
    public:
        Menu(const std::string& name,
             std::shared_ptr<ui::styling::IConfig> config);

        void render() override;
        Layout* emplaceLayout(const ImVec2& margin = {});

        template<typename T, typename... Args>
        T* emplaceComponent(Layout* layout, Args&&... args)
        {
            layout->asignComponent(std::make_unique<T>(std::forward<Args>(args)...));
            return dynamic_cast<T*>(layout->components().back().get());
        }

        MenuItem* emplaceItem(
            const std::string& name,
            std::shared_ptr<ui::styling::MenuItemConfig> config,
            std::function<void()> action);

        Menu* emplaceSubMenu(
            const std::string& name,
            std::shared_ptr<ui::styling::MenuConfig> config);

    private:
        std::vector<std::unique_ptr<Layout>> m_layouts;
    };

    class MenuItem : public Component
    {
    public:
        MenuItem(const std::string& name,
                 std::shared_ptr<ui::styling::IConfig> config,
                 std::function<void()> action);

        void render() override;
        void setAction(std::function<void()> action);

    private:
        std::function<void()> m_action;
    };

    class MenuSeparator : public Component
    {
    public:
        MenuSeparator();
        void render() override;
    };

    class MenuBar : public Component
    {
    public:
        MenuBar(const std::string& name,
                std::shared_ptr<ui::styling::IConfig> config);

        void render() override;
        Menu* emplaceMenu(
            const std::string& name,
            std::shared_ptr<ui::styling::MenuConfig> config);

        ui::components::ImageButton* emplaceImageButton(
            const std::string& name,
            const std::string& iconFilePath,
            std::shared_ptr<ui::styling::IConfig> config,
            std::function<void(Button*)> action);

    private:
        std::vector<std::unique_ptr<Menu>> m_menus;
        std::vector<std::unique_ptr<ui::components::ImageButton>> m_controls;
    };
}
#pragma once
