#include "../include/Circuit.hpp"
#include <iostream>
#include <stdexcept>

namespace nts {
    
    Circuit::Circuit() : _currentTick(0) {
    }
    
    void Circuit::addComponent(const std::string &name, std::unique_ptr<IComponent> component) {

        if (component == nullptr) {
            throw std::runtime_error("Component type not implemented yet");
        }

        component->setName(name);
        
        Input* input = dynamic_cast<Input*>(component.get());
        if (input != nullptr) {
            _inputs.push_back(input);
        }
        
        Clock* clock = dynamic_cast<Clock*>(component.get());
        if (clock != nullptr) {
            _inputs.push_back(clock);
        }
        
        Output* output = dynamic_cast<Output*>(component.get());
        if (output != nullptr) {
            _outputs.push_back(output);
        }
        
        _components[name] = std::move(component);
    }
    
    void Circuit::createLink(const std::string &componentA, std::size_t pinA,
                            const std::string &componentB, std::size_t pinB) {
        IComponent* compA = getComponent(componentA);
        IComponent* compB = getComponent(componentB);
        
        if (compA == nullptr || compB == nullptr) {
            throw std::runtime_error("Cannot link: component not found");
        }
        
        compA->setLink(pinA, *compB, pinB);
        compB->setLink(pinB, *compA, pinA);
    }
    
    void Circuit::simulate() {
        _currentTick++;
        
        for (auto &[name, component] : _components) {
            component->simulate(_currentTick);
        }
    }
    
    void Circuit::display() const {
        std::cout << "tick: " << _currentTick << std::endl;
        
        std::cout << "input(s):" << std::endl;
        for (IComponent* input : _inputs) {
            input->dump();
        }
        
        std::cout << "output(s):" << std::endl;
        for (IComponent* output : _outputs) {
            output->dump();
        }
    }
    
    void Circuit::setInputValue(const std::string &name, Tristate value) {
        IComponent* comp = getComponent(name);
        
        if (comp == nullptr) {
            throw std::runtime_error("Input not found: " + name);
        }
        
        Input* input = dynamic_cast<Input*>(comp);
        Clock* clock = dynamic_cast<Clock*>(comp);
        
        if (input != nullptr) {
            input->setValue(value);
        } else if (clock != nullptr) {
            clock->setValue(value);
        } else {
            throw std::runtime_error(name + " is not an input or clock");
        }
    }
    
    IComponent* Circuit::getComponent(const std::string &name) {
        auto it = _components.find(name);
        
        if (it == _components.end()) {
            return nullptr;
        }
        
        return it->second.get();
    }
    
}