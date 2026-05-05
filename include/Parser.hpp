/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Parser.hpp
*/

#pragma once

#include <string>
#include "Circuit.hpp"
#include "parser/ConfigParser.hpp"
#include "parser/ParsedCircuit.hpp"

namespace nts
{
    class Parser {
    public:
        explicit Parser(Circuit &circuit);

        void parseFile(const std::string &path);

    private:
        Circuit &_circuit;
        nts::parser::Parser _cfg;

        void buildComponents(const nts::parser::ParsedCircuit &cfg);
        void buildLinks(const nts::parser::ParsedCircuit &cfg);
    };
}
