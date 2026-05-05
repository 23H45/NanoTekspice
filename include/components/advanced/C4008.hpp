/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** C4008.hpp
*/

#ifndef C4008_HPP
#define C4008_HPP

#include "../../AComponent.hpp"
#include <iostream>

namespace nts {
    
    class C4008 : public AComponent {
    public:
        C4008() : AComponent() {}
        
        ~C4008() override = default;
        
        void simulate(std::size_t tick) const override {
            _currentTick = tick;
        }
        
        Tristate compute(std::size_t pin) const override {
            if (pin == 10) {
                return computeSum1();
            }
            else if (pin == 11) {
                return computeSum2();
            }
            else if (pin == 12) {
                return computeSum3();
            }
            else if (pin == 13) {
                return computeSum4();
            }
            else if (pin == 14) {
                return computeCarryOut();
            }
            else {
                throw std::out_of_range("Invalid pin for 4008");
            }
        }
        
        void dump() const override {
            std::cout << "4008 (4-bit adder):" << std::endl;
            std::cout << "  A1-A4: pins 6,7,8,9" << std::endl;
            std::cout << "  B1-B4: pins 4,1,2,3" << std::endl;
            std::cout << "  Cin: pin 15" << std::endl;
            std::cout << "  S1-S4: pins 10,11,12,13" << std::endl;
            std::cout << "  Cout: pin 14" << std::endl;
        }
        
    private:
        Tristate computeSum1() const {
            Tristate a1 = getInputValue(6);
            Tristate b1 = getInputValue(4);
            Tristate cin = getInputValue(15);
            
            return xorGate(xorGate(a1, b1), cin);
        }
        
        Tristate computeCarry1() const {
            Tristate a1 = getInputValue(6);
            Tristate b1 = getInputValue(4);
            Tristate cin = getInputValue(15);
            
            Tristate ab = andGate(a1, b1);
            Tristate xor_ab = xorGate(a1, b1);
            Tristate xor_cin = andGate(xor_ab, cin);
            
            return orGate(ab, xor_cin);
        }
        
        Tristate computeSum2() const {
            Tristate a2 = getInputValue(7);
            Tristate b2 = getInputValue(1);
            Tristate carry1 = computeCarry1();
            
            return xorGate(xorGate(a2, b2), carry1);
        }
        
        Tristate computeCarry2() const {
            Tristate a2 = getInputValue(7);
            Tristate b2 = getInputValue(1);
            Tristate carry1 = computeCarry1();
            
            Tristate ab = andGate(a2, b2);
            Tristate xor_ab = xorGate(a2, b2);
            Tristate xor_carry = andGate(xor_ab, carry1);
            
            return orGate(ab, xor_carry);
        }
        
        Tristate computeSum3() const {
            Tristate a3 = getInputValue(8);
            Tristate b3 = getInputValue(2);
            Tristate carry2 = computeCarry2();
            
            return xorGate(xorGate(a3, b3), carry2);
        }
        
        Tristate computeCarry3() const {
            Tristate a3 = getInputValue(8);
            Tristate b3 = getInputValue(2);
            Tristate carry2 = computeCarry2();
            
            Tristate ab = andGate(a3, b3);
            Tristate xor_ab = xorGate(a3, b3);
            Tristate xor_carry = andGate(xor_ab, carry2);
            
            return orGate(ab, xor_carry);
        }
        
        Tristate computeSum4() const {
            Tristate a4 = getInputValue(9);
            Tristate b4 = getInputValue(3);
            Tristate carry3 = computeCarry3();
            
            return xorGate(xorGate(a4, b4), carry3);
        }
        
        Tristate computeCarryOut() const {
            Tristate a4 = getInputValue(9);
            Tristate b4 = getInputValue(3);
            Tristate carry3 = computeCarry3();
            
            Tristate ab = andGate(a4, b4);
            Tristate xor_ab = xorGate(a4, b4);
            Tristate xor_carry = andGate(xor_ab, carry3);
            
            return orGate(ab, xor_carry);
        }
        
        Tristate andGate(Tristate a, Tristate b) const {
            if (a == False || b == False)
                return False;
            if (a == True && b == True)
                return True;
            return Undefined;
        }
        
        Tristate orGate(Tristate a, Tristate b) const {
            if (a == True || b == True)
                return True;
            if (a == False && b == False)
                return False;
            return Undefined;
        }
        
        Tristate xorGate(Tristate a, Tristate b) const {
            if (a == Undefined || b == Undefined)
                return Undefined;
            if (a != b)
                return True;
            return False;
        }
    };
    
}

#endif