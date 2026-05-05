/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Parcer.cpp
*/

#include "Parser.hpp"
#include "Factory.hpp"

namespace nts
{
    Parser::Parser(Circuit &circuit)
        : _circuit(circuit)
    {
    }

    void Parser::parseFile(const std::string &path)
    {
        nts::parser::ParsedCircuit cfg = _cfg.parseFile(path);

        buildComponents(cfg);
        buildLinks(cfg);
    }

    void Parser::buildComponents(const nts::parser::ParsedCircuit &cfg)
    {
        for (const nts::parser::ComponentDecl &c : cfg.components) {

            auto comp = Factory::createComponent(c.type);

            _circuit.addComponent(c.name, std::move(comp));
        }
    }

    void Parser::buildLinks(const nts::parser::ParsedCircuit &cfg)
    {
        for (const nts::parser::LinkDecl &l : cfg.links) {
            _circuit.createLink(l.aName, l.aPin, l.bName, l.bPin);
        }
    }
}
