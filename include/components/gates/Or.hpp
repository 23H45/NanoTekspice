/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Or.hpp
*/

#ifndef OR_HPP
#define OR_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class Or : public AComponent {     
    public:
        Or() : AComponent() {}     
        
        ~Or() override = default;     
        
        void simulate(std::size_t tick) const override {     
            _currentTick = tick;
        }
        
        Tristate compute(std::size_t pin) const  override {     
            if (pin != 3) {     
                throw std::out_of_range("Or gate only has output on pin 3");
            }
            
            Tristate a = getInputValue(1);     
            Tristate b = getInputValue(2);     
            
            if (a == True || b == True) {     
                return True;     
            }
            
            if (a == False && b == False) {     
                return False;     
            }
            
            return Undefined;    
        }
        
        void dump() const override {    
            std::cout << "Or (elementary gate)" << std::endl;
        }
    };
    
}

#endif