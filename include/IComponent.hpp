/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** IComponent.hpp
*/

#ifndef ICOMPONENT_HPP
#define ICOMPONENT_HPP

#include <cstddef>
#include <string>
#include "Tristate.hpp"

namespace nts {
    
    class IComponent {
    public:
        virtual ~IComponent() = default;
        
        virtual void simulate(std::size_t tick) const = 0;
        virtual nts::Tristate compute(std::size_t pin) const = 0;
        virtual void setLink(std::size_t pin, IComponent &other, std::size_t otherPin) = 0;
        
        virtual void dump() const = 0;
        
        virtual void setName(const std::string &name) = 0;
        virtual std::size_t getCurrentTick() const = 0;
    };
    
}

#endif