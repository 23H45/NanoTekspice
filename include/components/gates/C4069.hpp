/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** C4069.hpp
*/

#ifndef C4069_HPP
#define C4069_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class C4069 : public AComponent {
    public:
        C4069() : AComponent() {}
        
        ~C4069() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin == 2) {     
                return computeNot(1);
            }
            else if (pin == 4) {     
                return computeNot(3);
            }
            else if (pin == 6) {     
                return computeNot(5);
            }
            else if (pin == 8) {     
                return computeNot(9);
            }
            else if (pin == 10) {     
                return computeNot(11);
            }
           else if (pin == 12) {     
                return computeNot(13);
            }
            else {
                throw std::out_of_range("Invalid pin for 4069");
            }
        }
        
        void dump() const override {
            std::cout << "4069 (Hex inverter):" << std::endl;
            std::cout << "  Gate 1 (pin 1 -> 2)" << std::endl;
            std::cout << "  Gate 2 (pin 3 -> 4)" << std::endl;
            std::cout << "  Gate 3 (pin 5 -> 6)" << std::endl;
            std::cout << "  Gate 4 (pin 9 -> 8)" << std::endl;
            std::cout << "  Gate 5 (pin 11 -> 10)" << std::endl;
            std::cout << "  Gate 6 (pin 13 -> 12)" << std::endl;
        }
        
    private:
        Tristate computeNot(std::size_t inputPin) const {
            Tristate input = getInputValue(inputPin);
            
            if (input == True) {     
                return False;     
            }
            if (input == False) {     
                return True;     
            }
            return Undefined;     
        }
    };
}

#endif