/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Output.hpp
*/

#ifndef OUTPUT_HPP
#define OUTPUT_HPP

#include "../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class Output : public AComponent {
    public:
        Output() : AComponent() {}
        
        ~Output() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin != 1) {
                throw std::out_of_range("Output only has pin 1");
            }
            return getInputValue(1);
        }
        
        void dump() const override {
            Tristate value = compute(1);
            std::cout << "  " << _name << ": ";
            if (value == True) 
                std::cout << "1";
            else if (value == False) 
                std::cout << "0";
            else 
                std::cout << "U";
            std::cout << std::endl;
        }
    };
    
}

#endif