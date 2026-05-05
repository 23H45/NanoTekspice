#include <iostream>
#include <sstream>
#include <csignal>
#include "Parser.hpp"
#include "Circuit.hpp"

volatile sig_atomic_t loopRunning = 0;

void signalHandler(int signal) {
    if (signal == SIGINT && loopRunning) {
        loopRunning = 0;
        std::cout << std::endl;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file.nts>" << std::endl;
        return 84;
    }
    
    try {
        nts::Circuit circuit;
        nts::Parser parser(circuit);
        
        parser.parseFile(argv[1]);
        
        std::signal(SIGINT, signalHandler);
        
        std::string line;
        std::cout << "> ";
        
        while (std::getline(std::cin, line)) {
            size_t start = line.find_first_not_of(" \t");
            if (start == std::string::npos) {
                std::cout << "> ";
                continue;
            }
            size_t end = line.find_last_not_of(" \t");
            line = line.substr(start, end - start + 1);
            
            if (line.empty()) {
                std::cout << "> ";
                continue;
            }
            
            if (line == "exit") {
                break;
            }
            
            else if (line == "display") {
                circuit.display();
            }
            
            else if (line == "simulate") {
                circuit.simulate();
            }
            
            else if (line == "loop") {
                loopRunning = 1;
                while (loopRunning) {
                    circuit.simulate();
                    circuit.display();
                }
            }
            
            else if (line.find('=') != std::string::npos) {
                size_t pos = line.find('=');
                std::string name = line.substr(0, pos);
                std::string valueStr = line.substr(pos + 1);
                
                nts::Tristate value;
                if (valueStr == "1") {
                    value = nts::True;
                } else if (valueStr == "0") {
                    value = nts::False;
                } else if (valueStr == "U") {
                    value = nts::Undefined;
                } else {
                    std::cerr << "Invalid value: " << valueStr << std::endl;
                    std::cout << "> ";
                    continue;
                }
                
                circuit.setInputValue(name, value);
            }
            
            else {
                std::cerr << "Unknown command: " << line << std::endl;
            }
            
            std::cout << "> ";
        }
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
    
    return 0;
}