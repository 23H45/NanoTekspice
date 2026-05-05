/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** AComponent.hpp
*/

#ifndef ACOMPONENT_HPP
#define ACOMPONENT_HPP

#include "IComponent.hpp"
#include <map>
#include <utility>
#include <stdexcept>
#include <string>

namespace nts {
    
    class AComponent : public IComponent {
    protected:
        mutable std::size_t _currentTick;
        std::map<std::size_t, std::pair<IComponent*, std::size_t>> _links;
        std::string _name;
        
    public:
        AComponent() : _currentTick(0), _name("") {}
        
        virtual ~AComponent() = default;
        
        void setLink(std::size_t pin, 
                    IComponent &other, 
                    std::size_t otherPin) override {
            _links[pin] = {&other, otherPin};
        }
        
        void setName(const std::string &name) override {
            _name = name;
        }
        
        std::size_t getCurrentTick() const override {
            return _currentTick;
        }
        
        virtual void simulate(std::size_t tick) const override = 0;
        virtual nts::Tristate compute(std::size_t pin) const override = 0;
        virtual void dump() const override = 0;
        
    protected:
        nts::Tristate getInputValue(std::size_t pin) const {
            static thread_local int depth = 0;
            
            auto it = _links.find(pin);
            
            if (it == _links.end()) {
                return Undefined;
            }
            
            IComponent* linkedComponent = it->second.first;
            std::size_t linkedPin = it->second.second;
            
            // Protection contre les boucles infinies
            if (depth > 100) {
                return Undefined;
            }
            
            // Vérification du tick
            if (linkedComponent->getCurrentTick() != _currentTick) {
                depth++;
                linkedComponent->simulate(_currentTick);
                depth--;
            }
            
            depth++;
            Tristate result = linkedComponent->compute(linkedPin);
            depth--;
            
            return result;
        }
    };
    
}

#endif
