/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** C4013.hpp
*/

#ifndef C4013_HPP
#define C4013_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class C4013 : public AComponent {
    private:
        mutable Tristate _q1;
        mutable Tristate _previousClock1;
        mutable Tristate _q2;
        mutable Tristate _previousClock2;
        
    public:
        C4013() : AComponent(), 
                  _q1(False), _previousClock1(False),
                  _q2(False), _previousClock2(False) {}
        
        ~C4013() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
            
            Tristate d1 = getInputValue(5);
            Tristate clk1 = getInputValue(3);
            Tristate rst1 = getInputValue(4);
            Tristate set1 = getInputValue(6);
            
            if (rst1 == True) {
                _q1 = False;
            }
            else if (set1 == True) {
                _q1 = True;
            }
            else if (clk1 == True && _previousClock1 == False) {
                _q1 = d1;
            }
            
            _previousClock1 = clk1;
            
            Tristate d2 = getInputValue(9);
            Tristate clk2 = getInputValue(11);
            Tristate rst2 = getInputValue(10);
            Tristate set2 = getInputValue(8);
            
            if (rst2 == True) {
                _q2 = False;
            }
            else if (set2 == True) {
                _q2 = True;
            }
            else if (clk2 == True && _previousClock2 == False) {
                _q2 = d2;
            }
            
            _previousClock2 = clk2;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin == 1) {
                return _q1;
            }
            else if (pin == 2) {
                return notGate(_q1);
            }
            else if (pin == 13) {
                return _q2;
            }
            else if (pin == 12) {
                return notGate(_q2);
            }
            else {
                throw std::out_of_range("Invalid pin for 4013");
            }
        }
        
        void dump() const override {
            std::cout << "4013 (Dual D Flip-Flop):" << std::endl;
            std::cout << "  FF1: D(5) CLK(3) RST(4) SET(6) Q(1) Q̄(2)" << std::endl;
            std::cout << "  FF2: D(9) CLK(11) RST(10) SET(8) Q(13) Q̄(12)" << std::endl;
        }
        
    private:
        Tristate notGate(Tristate a) const {
            if (a == True)
                return False;
            if (a == False)
                return True;
            return Undefined;
        }
    };
    
}

#endif