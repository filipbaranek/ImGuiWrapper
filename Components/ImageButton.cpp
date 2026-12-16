#include "ImageButton.h"
#include "Styling/Button.h"

namespace ui::components
{
    ImageButton::ImageButton(
        const std::string&                    name,
        const std::string&                    iconFilePath,
        std::shared_ptr<ui::styling::IConfig> config,
        std::function<void(Button*)>          action)
        : Button(name, std::move(config), std::move(action))
        , m_textureID(static_cast<ImTextureID>(ImageLoader::loadImage(iconFilePath.c_str())))
    { }

    void ImageButton::render()
    {
        ui::styling::Button::render<ui::ButtonType::IMAGE>(this);
    }

    ImTextureID ImageButton::textureID() const
    {
        return m_textureID;
    }

} // ui::components