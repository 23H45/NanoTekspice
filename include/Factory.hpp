/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Factory.hpp
*/

#ifndef FACTORY_HPP
#define FACTORY_HPP

#include <memory>
#include <string>
#include "IComponent.hpp"

namespace nts {
    
    class Factory {
    public:
        static std::unique_ptr<IComponent> createComponent(const std::string &type);
    };
    
}

#endif