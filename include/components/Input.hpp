/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Input.hpp
*/

#ifndef INPUT_HPP
#define INPUT_HPP

#include "../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class Input : public AComponent {
    private:
        mutable Tristate _value;
        mutable Tristate _nextValue;
        
    public:
        Input() : AComponent(), _value(Undefined), _nextValue(Undefined) {}
        
        ~Input() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
            _value = _nextValue;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin != 1) {
                throw std::out_of_range("Input only has pin 1");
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
