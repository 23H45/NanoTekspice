/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** True.hpp
*/

#ifndef TRUE_HPP
#define TRUE_HPP

#include "../../AComponent.hpp"
#include <iostream>
#include <stdexcept>

namespace nts {
    
    class ComponentTrue : public AComponent {
    public:
        ComponentTrue() : AComponent() {}
        
        ~ComponentTrue() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }

        Tristate compute(std::size_t pin) const override {
            if (pin != 1) {
                throw std::out_of_range("True only has pin 1");
            }
            return nts::True;
        }

        void dump() const override {
            std::cout << "  " << _name << ": ";
            std::cout << "1";
            std::cout << std::endl;
        }
    };

}

#endif