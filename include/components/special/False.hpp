/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** False.hpp
*/

#ifndef FALSE_HPP
#define FALSE_HPP

#include "../../AComponent.hpp"
#include <iostream>
#include <stdexcept>

namespace nts {
    
    class ComponentFalse : public AComponent {
    public:
        ComponentFalse() : AComponent() {}
        
        ~ComponentFalse() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }

        Tristate compute(std::size_t pin) const override {
            if (pin != 1) {
                throw std::out_of_range("False only has pin 1");
            }
            return nts::False;
        }

        void dump() const override {
            std::cout << "  " << _name << ": ";
            std::cout << "0";
            std::cout << std::endl;
        }
    };

}

#endif