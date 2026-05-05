/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Factory.cpp
*/

#include "../include/Factory.hpp"
#include "../include/components/Input.hpp"
#include "../include/components/Output.hpp"
#include "../include/components/special/Clock.hpp"
#include "../include/components/special/True.hpp"
#include "../include/components/special/False.hpp"
#include "../include/components/gates/And.hpp"
#include "../include/components/gates/Or.hpp"
#include "../include/components/gates/Xor.hpp"
#include "../include/components/gates/Not.hpp"
#include "../include/components/gates/C4081.hpp"
#include "../include/components/gates/C4071.hpp"
#include "../include/components/gates/C4030.hpp"
#include "../include/components/gates/C4001.hpp"
#include "../include/components/gates/C4011.hpp"
#include "../include/components/gates/C4069.hpp"
#include "../include/components/advanced/C4008.hpp"
#include "../include/components/advanced/C4013.hpp"
#include <stdexcept>

namespace nts {
    
    std::unique_ptr<IComponent> Factory::createComponent(const std::string &type) {
        
        if (type == "input") {
            return std::make_unique<Input>();
        }
        if (type == "output") {
            return std::make_unique<Output>();
        }
        if (type == "clock") {
            return std::make_unique<Clock>();
        }
        if (type == "true") {
            return std::make_unique<ComponentTrue>();
        }
        if (type == "false") {
            return std::make_unique<ComponentFalse>();
        }
        if (type == "and") {
            return std::make_unique<And>();
        }
        if (type == "or") {
            return std::make_unique<Or>();
        }
        if (type == "xor") {
            return std::make_unique<Xor>();
        }
        if (type == "not") {
            return std::make_unique<Not>();
        }
        if (type == "4081") {
            return std::make_unique<C4081>();
        }
        if (type == "4071") {
            return std::make_unique<C4071>();
        }
        if (type == "4030") {
            return std::make_unique<C4030>();
        }
        if (type == "4001") {
            return std::make_unique<C4001>();
        }
        if (type == "4011") {
            return std::make_unique<C4011>();
        }
        if (type == "4069") {
            return std::make_unique<C4069>();
        }
        if (type == "4008") {
            return std::make_unique<C4008>();
        }
        if (type == "4013") {
            return std::make_unique<C4013>();
        }
        if (type == "4017") {
            return nullptr;
        }
        if (type == "4040") {
            return nullptr;
        }
        if (type == "4094") {
            return nullptr;
        }
        if (type == "4512") {
            return nullptr;
        }
        if (type == "4514") {
            return nullptr;
        }
        if (type == "4801") {
            return nullptr;
        }
        if (type == "2716") {
            return nullptr;
        }
        if (type == "logger") {
            return nullptr;
        }
        
        throw std::runtime_error("Unknown component type: " + type);
    }
    
}