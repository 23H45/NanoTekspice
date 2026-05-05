/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** Parser.cpp
*/

#include "parser/ConfigParser.hpp"
#include "parser/ParserError.hpp"

#include <fstream>
#include <unordered_set>

namespace nts::parser
{
    bool Parser::handleSectionLine(const std::string &sClean, Mode &mode, std::size_t crtLine) const
    {
        if (sClean == ".chipsets:") {
            mode = Mode::Chipsets;
            return true;
        }
        if (sClean == ".links:") {
            if (mode == Mode::None) {
                throw ParserError("'.links:' before '.chipsets:'", crtLine);
            }
            mode = Mode::Links;
            return true;
        }
        return false;
    }

    void Parser::parseChipsetLine(const std::string &sClean, ParsedCircuit &out,
        std::unordered_set<std::string> &names, std::size_t crtLine) const
    {
        std::vector<std::string> tokens = splitWs(sClean);
        std::string type;
        std::string name;
        ComponentDecl comp;

        if (tokens.size() != 2) {
            throw ParserError("syntax error (expected: type name)", crtLine);
        }

        type = tokens[0];
        name = tokens[1];

        auto res = names.insert(name);
        if (!res.second)
            throw ParserError("duplicate component name '" + name + "'", crtLine);

        comp.type = type;
        comp.name = name;

        out.components.push_back(comp);
    }

    void Parser::parseLinkLine(const std::string &sClean, ParsedCircuit &out,
        const std::unordered_set<std::string> &names, std::size_t crtLine) const
    {
        std::vector<std::string> tokens = splitWs(sClean);
        std::pair<std::string, std::size_t> a;
        std::pair<std::string, std::size_t> b;
        LinkDecl link;

        if (tokens.size() != 2)
            throw ParserError("syntax error (expected: a:pin b:pin)", crtLine);

        a = parseEndpoint(tokens[0], crtLine);
        b = parseEndpoint(tokens[1], crtLine);

        if (names.find(a.first) == names.end())
            throw ParserError("unknown component name '" + a.first + "'", crtLine);
        if (names.find(b.first) == names.end())
            throw ParserError("unknown component name '" + b.first + "'", crtLine);

        link.aName = a.first;
        link.aPin = a.second;
        link.bName = b.first;
        link.bPin = b.second;

        out.links.push_back(link);
    }

    ParsedCircuit Parser::parseFile(const std::string &path) const
    {
        std::ifstream file(path);
         if (!file.is_open())
            throw ParserError("cannot open file", 0);

        ParsedCircuit out;
        Mode mode = Mode::None;
        std::unordered_set<std::string> names;

        std::string line;
        std::size_t crtLine = 0;
        std::string sClean;

        while (std::getline(file, line)) {
            crtLine++;
            sClean = trim(stripComment(line));

            if (sClean.empty())
                continue;
            if (handleSectionLine(sClean, mode, crtLine))
                continue;
            if (mode == Mode::None)
                throw ParserError("text outside of any section", crtLine);
            if (mode == Mode::Chipsets)
                parseChipsetLine(sClean, out, names, crtLine);
            else
                parseLinkLine(sClean, out, names, crtLine);
        }

        if (out.components.empty())
            throw ParserError("no chipsets in the circuit", crtLine);

        return out;
    }
}
