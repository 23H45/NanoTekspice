/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Parser.hpp
*/

#pragma once

#include <string>
#include <cstddef>
#include <unordered_set>
#include <vector>
#include <utility>
#include "parser/ParsedCircuit.hpp"

namespace nts::parser
{
    class Parser {
        public:
            ParsedCircuit parseFile(const std::string &path) const;

        private:
            enum class Mode {
                None,
                Chipsets,
                Links
            };

            //ParserUtils.cpp
            static std::string stripComment(const std::string &line);
            static std::string trim(const std::string &s);
            static std::vector<std::string> splitWs(const std::string &s);
            static bool isNumber(const std::string &s);
            static std::pair<std::string, std::size_t> parseEndpoint(
                const std::string &token,
                std::size_t crtLine
            );

            //ConfigParser.cpp
            bool handleSectionLine(const std::string &sClean,
                Mode &mode,
                std::size_t crtLine) const;

            void parseChipsetLine(const std::string &sClean,
                ParsedCircuit &out,
                std::unordered_set<std::string> &names,
                std::size_t crtLine) const;

            void parseLinkLine(const std::string &sClean,
                ParsedCircuit &out,
                const std::unordered_set<std::string> &names,
                std::size_t crtLine) const;
    };
}
