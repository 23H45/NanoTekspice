/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Xor.hpp
*/

#ifndef XOR_HPP
#define XOR_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class Xor : public AComponent {
    public:
        Xor() : AComponent() {}
        
        ~Xor() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin != 3) {
                throw std::out_of_range("Xor gate only has output on pin 3");
            }
            
            Tristate a = getInputValue(1);
            Tristate b = getInputValue(2);
            
            if (a == Undefined || b == Undefined) {
                return Undefined;
            }
            
            if (a != b) {
                return True;
            }
            
            return False;
        }
        
        void dump() const override {
            std::cout << "Xor (elementary gate)" << std::endl;
        }
    };
    
}

#endif