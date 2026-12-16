#include "ChildWindow.h"
#include "Utils/VisibilityHandler.h"

namespace ui::components
{

    ChildWindow::ChildWindow(const std::string& name, std::shared_ptr<ui::styling::IConfig> config)
        : Component(name, std::move(config))
    { }

    void ChildWindow::render()
    {
        auto* childWindowConfig = dynamic_cast<ui::styling::ChildWindowConfig*>(m_config.get());
        if (childWindowConfig == nullptr) {
            throw std::invalid_argument("Child requires a ChildWindowConfig");
        }

        ui::styling::ChildWindow::setSize(*childWindowConfig);
        ui::styling::ChildWindow::init(*childWindowConfig);

        Layout::renderLayouts(m_layouts);

        ui::styling::ChildWindow::destroy(*childWindowConfig);
    }

    Layout* ChildWindow::emplaceLayout(const ImVec2& margin)
    {
        m_layouts.emplace_back(std::make_unique<Layout>(margin));
        return m_layouts.back().get();
    }

} // namespace ui::components
