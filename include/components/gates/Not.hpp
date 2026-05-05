/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Not.hpp
*/

#ifndef NOT_HPP
#define NOT_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class Not : public AComponent {
    public:
        Not() : AComponent() {}
        
        ~Not() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin != 2) {
                throw std::out_of_range("Not gate only has output on pin 2");
            }
            
            Tristate input = getInputValue(1);
            
            if (input == True) {
                return False;
            }
            
            if (input == False) {
                return True;
            }
            
            return Undefined;
        }
        
        void dump() const override {
            std::cout << "Not (elementary gate)" << std::endl;
        }
    };
    
}

#endif