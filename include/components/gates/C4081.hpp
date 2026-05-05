/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** C4081
*/

#ifndef C4081_HPP_
    #define C4081_HPP_

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class C4081 : public AComponent {
    public:
        C4081() : AComponent() {}
        
        ~C4081() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin == 3) {
                return computeGate(1, 2);
            } else if (pin == 4) {
                return computeGate(5, 6);
            } else if (pin == 10) {
                return computeGate(8, 9);
            } else if (pin == 11) {              
                return computeGate(12, 13);
            } else {
                throw std::out_of_range("Invalid pin for 4081");
            }
        }
        
        void dump() const override {
            std::cout << "4081 (4081):" << std::endl;
            std::cout << "  Gate 1 (pins 1,2 -> 3)" << std::endl;
            std::cout << "  Gate 2 (pins 5,6 -> 4)" << std::endl;
            std::cout << "  Gate 3 (pins 8,9 -> 10)" << std::endl;
            std::cout << "  Gate 4 (pins 12,13 -> 11)" << std::endl;
        }
        
    private:
        Tristate computeGate(std::size_t pinA, std::size_t pinB) const {
            Tristate a = getInputValue(pinA);
            Tristate b = getInputValue(pinB);
            
            if (a == False || b == False) {
                return False;
            }
            
            if (a == True && b == True) { 
                return True;
            }
            
            return Undefined;
        }
    };
}

#endif /* !C4081_HPP_ */
