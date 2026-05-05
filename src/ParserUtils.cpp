/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** ParserUtils.cpp
*/

#include <string>
#include <stdexcept>
#include "parser/ConfigParser.hpp"
#include "parser/ParserError.hpp"

namespace nts::parser
{
    std::string Parser::stripComment(const std::string &line)
    {
        std::size_t pos = line.find('#');
        if (pos == std::string::npos)
            return line;
        return line.substr(0, pos);
    }

    std::string Parser::trim(const std::string &s)
    {
        const std::string whites = " \t\r";

        std::size_t start = s.find_first_not_of(whites);
        if (start == std::string::npos)
            return "";

        std::size_t end = s.find_last_not_of(whites);
        return s.substr(start, end - start + 1);
    }

    std::vector<std::string> Parser::splitWs(const std::string &s)
    {
        std::vector<std::string> tokens;
        std::string current;

        for (char c : s) {
            if (c == ' ' || c == '\t' || c == '\r') {
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
            } else {
                current.push_back(c);
            }
        }
        if (!current.empty())
            tokens.push_back(current);
        return tokens;
    }

    bool Parser::isNumber(const std::string &s)
    {
        if (s.empty())
            return false;
        for (char c : s) {
            if (c < '0' || c > '9')
                return false;
        }
        return true;
    }

    std::pair<std::string, std::size_t> Parser::parseEndpoint(
        const std::string &token,
        std::size_t crtLine
    )
    {
        std::size_t colon = token.find(':');
        if (colon == std::string::npos)
            throw ParserError("syntax error (expected name:pin)", crtLine);

        std::string name = token.substr(0, colon);
        std::string pinStr = token.substr(colon + 1);

        if (name.empty() || pinStr.empty())
            throw ParserError("syntax error (bad endpoint)", crtLine);

        if (!isNumber(pinStr))
            throw ParserError("syntax error (pin must be a number)", crtLine);

        std::size_t pin = static_cast<std::size_t>(std::stoul(pinStr));
        return {name, pin};
    }
}
