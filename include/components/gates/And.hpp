/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** And.hpp
*/

#ifndef AND_HPP
#define AND_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class And : public AComponent {
    public:
        And() : AComponent() {}  
        ~And() override = default;
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }
        Tristate compute(std::size_t pin) const override {
            if (pin != 3) {
                throw std::out_of_range("And gate only has output on pin 3");
            }
            Tristate a = getInputValue(1);
            Tristate b = getInputValue(2);
            if (a == False || b == False) {
                return False;
            }
            if (a == True && b == True) {
                return True;
            }
            return Undefined;
        }
        void dump() const override {
            std::cout << "And (elementary gate)" << std::endl;
        }
    };
}

#endif