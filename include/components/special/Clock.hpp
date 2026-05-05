/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Clock.hpp
*/

#ifndef CLOCK_HPP
#define CLOCK_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class Clock : public AComponent {
    private:
        mutable Tristate _value;
        mutable Tristate _nextValue;
        
    public:
        Clock() : AComponent(), _value(Undefined), _nextValue(Undefined) {}
        
        ~Clock() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
            _value = _nextValue;
            
            if (_value == True) {
                _nextValue = False;
            } else if (_value == False) {
                _nextValue = True;
            }
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin != 1) {
                throw std::out_of_range("Clock only has pin 1");
            }
            return _value;
        }
        
        void setValue(Tristate value) {
            _nextValue = value;
        }
        
        void dump() const override {
            std::cout << "  " << _name << ": ";
            if (_value == True) 
                std::cout << "1";
            else if (_value == False) 
                std::cout << "0";
            else 
                std::cout << "U";
            std::cout << std::endl;
        }
    };
    
}

#endif
