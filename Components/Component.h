#pragma once
#include <stdexcept>
#include <string>
#include <memory>
#include "Styling/Common.h"

namespace ui::components
{
    
    class Component
    {
    public:
        Component(const std::string& name, std::shared_ptr<ui::styling::IConfig> config)
            : m_isVisible{true}
            , m_id(stableId(name))
            , m_displayName(name.substr(0, name.find("##")))
            , m_config(std::move(config))
        { }

        Component(
            const std::string& id,
            const std::string& displayName,
            std::shared_ptr<ui::styling::IConfig> config)
            : m_isVisible{true}
            , m_id(id)
            , m_displayName(displayName)
            , m_config(std::move(config))
        {
            if (m_displayName.find("##") != std::string::npos)
            {
                throw std::invalid_argument("Display name must not contain '##' or '###'");
            }
        }

        virtual ~Component() = default;

        virtual void render() = 0;

        const std::string& displayName() const
        {
            return m_displayName;
        }

        const std::string& id() const
        {
            return m_id;
        }

        void updateDisplayName(const std::string& displayName)
        {
            m_displayName = displayName;
        }

        std::string displayNameWithId() const
        {
            if (m_displayName.empty())
            {
                return "###" + m_id;
            }
            return m_displayName + "###" + m_id;
        }

        bool isVisible() const
        {
            return m_isVisible;
        }

        ui::styling::IConfig* config()
        {
            return m_config.get();
        }

        void setIsVisible(bool isVisible)
        {
            m_isVisible = isVisible;
        }

    protected:
        static std::string stableId(const std::string& name)
        {
            const auto stableDelimiter = name.find("###");
            if (stableDelimiter != std::string::npos)
            {
                return name.substr(stableDelimiter + 3);
            }

            const auto idDelimiter = name.find("##");
            return idDelimiter == std::string::npos ? name : name.substr(idDelimiter + 2);
        }

        bool                                  m_isVisible;
        std::string                           m_id;
        std::string                           m_displayName;
        std::shared_ptr<ui::styling::IConfig> m_config;
    };

} // ui::components
