/*
** EPITECH PROJECT, 2025
** G-OOP-400-MAR-4-1-tekspice-21
** File description:
** ParserError.hpp
*/

#pragma once

#include <exception>
#include <string>

namespace nts::parser
{
    class ParserError : public std::exception {
        private:
            std::string _msg;

            static std::string formatMessage(const std::string &msg, std::size_t line)
            {
                return "line " + std::to_string(line) + ": " + msg;
            }

        public:
            ParserError(std::string msg, std::size_t line) : _msg(formatMessage(msg, line)) {}

            const char *what() const noexcept override {return _msg.c_str();}
    };
}
