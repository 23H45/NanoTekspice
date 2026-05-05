/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** ParsedCircuit.hpp
*/

#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace nts::parser
{
    struct ComponentDecl {
        std::string type;
        std::string name;
    };

    struct LinkDecl {
        std::string aName;
        std::size_t aPin;
        std::string bName;
        std::size_t bPin;
    };

    struct ParsedCircuit {
        std::vector<ComponentDecl> components;
        std::vector<LinkDecl> links;
    };
}
