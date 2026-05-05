/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Circuit.hpp
*/

#ifndef CIRCUIT_HPP
#define CIRCUIT_HPP

#include <map>
#include <vector>
#include <memory>
#include <string>
#include "IComponent.hpp"
#include "components/Input.hpp"
#include "components/Output.hpp"
#include "components/special/Clock.hpp"

namespace nts {
    
    class Circuit {
    private:
        std::map<std::string, std::unique_ptr<IComponent>> _components;
        std::vector<IComponent*> _inputs;
        std::vector<IComponent*> _outputs;
        std::size_t _currentTick;
        
    public:
        Circuit();
        ~Circuit() = default;
        
        void addComponent(const std::string &name, std::unique_ptr<IComponent> component);
        void createLink(const std::string &componentA, std::size_t pinA,
                       const std::string &componentB, std::size_t pinB);
        void simulate();
        void display() const;
        void setInputValue(const std::string &name, Tristate value);
        IComponent* getComponent(const std::string &name);
    };
}

#endif