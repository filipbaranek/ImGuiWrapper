#include "Menu.h"
#include "ImageButton.h"
#include "Styling/Button.h"

#include <algorithm>
#include <utility>

namespace ui::components
{
    MenuBar::MenuBar(const std::string& name,
                     std::shared_ptr<ui::styling::IConfig> config)
        : Component(name, std::move(config))
    {
    }

    void MenuBar::render()
    {
        auto* config = dynamic_cast<ui::styling::MenuBarConfig*>(m_config.get());
        if (!config)
        {
            return;
        }

        if (!ui::styling::Menu::beginBar(*config))
        {
            return;
        }

        for (auto& menu : m_menus)
        {
            menu->render();
        }

        if (!m_controls.empty())
        {
            const float controlSize = 20.0f;
            auto* firstBtnConfig =
                dynamic_cast<ui::styling::ButtonConfig*>(m_controls.front()->config());
            const float controlHeight = (firstBtnConfig && firstBtnConfig->realSize.y > 0.0f)
                ? (firstBtnConfig->realSize.y + firstBtnConfig->framePadding.y * 2.0f)
                : controlSize;
            const float posY = config->controlsPosY.has_value()
                ? *config->controlsPosY
                : std::max(0.0f, (ImGui::GetWindowHeight() - controlHeight) * 0.5f);

            ImGui::SetCursorPosX(
                ImGui::GetWindowWidth() - controlSize * m_controls.size() - 20.0f);
            for (std::size_t index = 0; index < m_controls.size(); ++index)
            {
                if (index > 0)
                {
                    ImGui::SameLine();
                }
                ImGui::SetCursorPosY(posY);
                m_controls[index]->render();
            }
        }

        ui::styling::Menu::endBar(*config);
    }

    Menu* MenuBar::emplaceMenu(
        const std::string& name,
        std::shared_ptr<ui::styling::MenuConfig> config)
    {
        m_menus.emplace_back(std::make_unique<Menu>(name, std::move(config)));
        return m_menus.back().get();
    }

    ui::components::ImageButton* MenuBar::emplaceImageButton(
        const std::string& name,
        const std::string& iconFilePath,
        std::shared_ptr<ui::styling::IConfig> config,
        std::function<void(Button*)> action)
    {
        m_controls.emplace_back(std::make_unique<ui::components::ImageButton>(
            name, iconFilePath, std::move(config), std::move(action)));
        return m_controls.back().get();
    }

    Menu::Menu(const std::string& name,
               std::shared_ptr<ui::styling::IConfig> config)
        : Component(name, std::move(config))
    {
    }

    void Menu::render()
    {
        auto* config = dynamic_cast<ui::styling::MenuConfig*>(m_config.get());
        if (config != nullptr)
        {
            if (!ui::styling::Menu::beginMenu(*config, displayNameWithId().c_str()))
            {
                return;
            }
        }
        else if (!ui::styling::Menu::beginMenu(displayNameWithId().c_str()))
        {
            return;
        }

        for (auto& layout : m_layouts)
        {
            if (!layout->isVisible())
            {
                continue;
            }

            for (auto& component : layout->components())
            {
                if (component->isVisible())
                {
                    component->render();
                }
            }
        }

        if (config != nullptr)
        {
            ui::styling::Menu::endMenu(*config);
        }
        else
        {
            ui::styling::Menu::endMenu();
        }
    }

    Layout* Menu::emplaceLayout(const ImVec2& margin)
    {
        m_layouts.emplace_back(std::make_unique<Layout>(margin));
        return m_layouts.back().get();
    }

    MenuItem* Menu::emplaceItem(
        const std::string& name,
        std::shared_ptr<ui::styling::MenuItemConfig> config,
        std::function<void()> action)
    {
        Layout* layout = m_layouts.empty() ? emplaceLayout() : m_layouts.back().get();
        layout->asignComponent(std::make_unique<MenuItem>(
            name, std::move(config), std::move(action)));
        return dynamic_cast<MenuItem*>(layout->components().back().get());
    }

    Menu* Menu::emplaceSubMenu(
        const std::string& name,
        std::shared_ptr<ui::styling::MenuConfig> config)
    {
        Layout* layout = m_layouts.empty() ? emplaceLayout() : m_layouts.back().get();
        layout->asignComponent(std::make_unique<Menu>(name, std::move(config)));
        return dynamic_cast<Menu*>(layout->components().back().get());
    }

    MenuItem::MenuItem(const std::string& name,
                       std::shared_ptr<ui::styling::IConfig> config,
                       std::function<void()> action)
        : Component(name, std::move(config))
        , m_action(std::move(action))
    {
    }

    void MenuItem::render()
    {
        auto* config = dynamic_cast<ui::styling::MenuItemConfig*>(m_config.get());
        if (!config)
        {
            return;
        }

        ui::styling::Menu::renderItem(*config, displayNameWithId().c_str(), m_action);
    }

    void MenuItem::setAction(std::function<void()> action)
    {
        m_action = std::move(action);
    }

    MenuSeparator::MenuSeparator()
        : Component("", std::make_shared<ui::styling::MenuSeparatorConfig>())
    {
    }

    void MenuSeparator::render()
    {
        ui::styling::Menu::renderSeparator();
    }
}
#include "Menu.h"
