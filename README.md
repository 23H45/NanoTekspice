# NanoTekSpice

> Digital circuit simulator for EPITECH B-OOP-400 project

![C++](https://img.shields.io/badge/C%2B%2B-20-blue)
![Criterion](https://img.shields.io/badge/Tests-Criterion-green)
![Make](https://img.shields.io/badge/Build-Make-orange)

## 📋 Table of Contents

- [About](#about)
- [Features](#features)
- [Architecture](#architecture)
- [Installation](#installation)
- [Usage](#usage)
- [File Format](#file-format)
- [Components](#components)
- [Commands](#commands)
- [Testing](#testing)
- [Project Structure](#project-structure)
- [Authors](#authors)

---

## 🎯 About

**NanoTekSpice** is a digital circuit simulator that models electronic components and their interactions. The simulator reads circuit descriptions from `.nts` files and provides an interactive environment to simulate and observe circuit behavior.

### Key Objectives

- Simulate digital circuits with tri-state logic (True, False, Undefined)
- Support basic gates (AND, OR, XOR, NOT) and complex ICs (4000 series)
- Provide interactive command-line interface
- Parse and validate circuit definition files

---

## ✨ Features

- ✅ **Tri-state Logic**: Handles True, False, and Undefined states
- ✅ **Component Library**: Elementary gates + 4000-series ICs
- ✅ **Interactive Simulation**: Step-by-step or continuous execution
- ✅ **Circuit Parser**: Reads `.nts` circuit definition files
- ✅ **Modular Architecture**: Factory pattern for component creation
- ✅ **Unit Tests**: Comprehensive test suite with Criterion
- ✅ **Error Handling**: Robust validation and error messages

---

## 🏗️ Architecture

### Design Patterns

- **Factory Pattern**: Dynamic component creation (`Factory.cpp`)
- **Interface Segregation**: `IComponent` base interface
- **Template Method**: `AComponent` abstract base class
- **Composition**: Circuit manages components via references

### Class Hierarchy
```
IComponent (interface)
    ↑
AComponent (abstract)
    ↑
    ├── Input
    ├── Output
    ├── Clock
    ├── Elementary Gates (And, Or, Xor, Not)
    └── IC Chips (C4081, C4071, C4030, C4001, C4011, C4069)
```

---

## 🔧 Installation

### Prerequisites

- **C++ Compiler**: g++ with C++20 support
- **Make**: Build automation tool
- **Criterion** (optional): For running unit tests

### Install Criterion (Optional)

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install libcriterion-dev
```

**macOS:**
```bash
brew install criterion
```

### Build
```bash
# Clone the repository
git clone <repository-url>
cd nanotekspice

# Compile the project
make

# Run tests (requires Criterion)
make tests_run
```

---

## 🚀 Usage

### Basic Usage
```bash
./nanotekspice <file.nts>
```

### Example
```bash
# Run a simple AND gate circuit
./nanotekspice circuits/and_gate.nts
```

### Interactive Session
```bash
$ ./nanotekspice test.nts
> a=1              # Set input 'a' to True
> b=1              # Set input 'b' to True
> simulate         # Simulate one tick
> display          # Show circuit state
tick: 1
input(s):
Input: value=1
Input: value=1
output(s):
Output: value=1
> exit             # Quit
```

---

## 📄 File Format

### `.nts` File Structure

Circuit definition files use the following format:
```
# Comments start with #

.chipsets:
<type> <name>
<type> <name>
...

.links:
<component1>:<pin1> <component2>:<pin2>
...
```

### Example File
```
# Simple AND gate circuit

.chipsets:
input a
input b
and gate
output out

.links:
a:1 gate:1
b:1 gate:2
gate:3 out:1
```

---

## 🔌 Components

### Special Components

| Component | Type | Description |
|-----------|------|-------------|
| Input | `input` | User-defined input value |
| Output | `output` | Reads value from connected component |
| Clock | `clock` | Auto-inverting signal (False ↔ True) |

### Elementary Gates (3 pins)

| Gate | Type | Logic |
|------|------|-------|
| AND | `and` | True only if both inputs are True |
| OR | `or` | True if at least one input is True |
| XOR | `xor` | True if inputs are different |
| NOT | `not` | Inverts the input value |

### IC Chips (14 pins - 4000 series)

| Chip | Type | Description |
|------|------|-------------|
| 4081 | `4081` | Quad 2-input AND gate |
| 4071 | `4071` | Quad 2-input OR gate |
| 4030 | `4030` | Quad 2-input XOR gate |
| 4001 | `4001` | Quad 2-input NOR gate |
| 4011 | `4011` | Quad 2-input NAND gate |
| 4069 | `4069` | Hex inverter (6 NOT gates) |

### Pin Configuration Example (4081 - AND)
```
        4081 (Quad 2-input AND)
    ┌──────────────────────────┐
 1 ─┤A                         │
 2 ─┤B    AND 1 → 3             │
 3 ─┤                          │
 4 ─┤         AND 2 → 4        │
 5 ─┤A                         │
 6 ─┤B                         │
 7 ─┤GND                      ├─ 14 VCC
 8 ─┤A                         │
 9 ─┤B    AND 3 → 10           │
10 ─┤                          │
11 ─┤         AND 4 → 11       │
12 ─┤A                         │
13 ─┤B                         │
    └──────────────────────────┘
```

---

## 🎮 Commands

### Interactive Commands

| Command | Description | Example |
|---------|-------------|---------|
| `exit` | Quit the simulator | `exit` |
| `display` | Show current circuit state | `display` |
| `simulate` | Simulate one clock tick | `simulate` |
| `loop` | Continuous simulation (CTRL+C to stop) | `loop` |
| `<input>=<value>` | Set input value | `a=1`, `clock=0`, `b=U` |

### Value Format

- `1` → True
- `0` → False
- `U` → Undefined

---

## 🧪 Testing

### Run Tests
```bash
# Run all unit tests
make tests_run
```

### Test Coverage

- ✅ Input/Output components
- ✅ Elementary gates (AND, OR, XOR, NOT)
- ✅ Factory component creation
- ✅ Circuit management
- ✅ Parser validation

### Test Output
```
[====] Criterion v2.4.3
[====] Running 21 tests from multiple suites
[PASS] input::can_store_true
[PASS] and_gate::true_and_true_equals_true
...
[====] Synthesis: Tested: 21 | Passing: 21 | Failing: 0 | Crashing: 0
```

---

## 📁 Project Structure
```
nanotekspice/
├── Makefile                 # Build configuration
├── README.md                # This file
│
├── include/                 # Header files
│   ├── Tristate.hpp         # Tri-state enum
│   ├── IComponent.hpp       # Component interface
│   ├── AComponent.hpp       # Abstract base class
│   ├── Factory.hpp          # Component factory
│   ├── Circuit.hpp          # Circuit manager
│   ├── Parser.hpp           # .nts file parser
│   └── components/
│       ├── Input.hpp
│       ├── Output.hpp
│       ├── special/
│       │   └── Clock.hpp
│       └── gates/
│           ├── And.hpp
│           ├── Or.hpp
│           ├── Xor.hpp
│           ├── Not.hpp
│           ├── C4081.hpp
│           ├── C4071.hpp
│           ├── C4030.hpp
│           ├── C4001.hpp
│           ├── C4011.hpp
│           └── C4069.hpp
│
├── src/                     # Source files
│   ├── Factory.cpp
│   ├── Circuit.cpp
│   ├── Parser.cpp
│   └── main.cpp
│
├── tests/                   # Test files
│   └── criterion_tests.cpp
│
└── obj/                     # Object files (generated)
```

---

## 🛠️ Makefile Targets

| Target | Description |
|--------|-------------|
| `make` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove all generated files |
| `make re` | Recompile everything |
| `make tests_run` | Compile and run tests |
| `make debug` | Compile with debug symbols |
| `make help` | Display available targets |

---

## 🐛 Error Codes

| Code | Meaning |
|------|---------|
| `0` | Success |
| `84` | Error (invalid arguments, file not found, parse error, etc.) |

---

## 📚 References

### Technical Documentation

- [4081 Datasheet](documentation/4081_and.pdf)
- [4071 Datasheet](documentation/4071_or.pdf)
- [4030 Datasheet](documentation/4030_xor.pdf)
- [4001 Datasheet](documentation/4001_nor.pdf)
- [4011 Datasheet](documentation/4011_nand.pdf)
- [4069 Datasheet](documentation/4069_not.pdf)

### Resources

- [C++ Reference](https://en.cppreference.com/)
- [Criterion Documentation](https://criterion.readthedocs.io/)

---

## 👥 Authors

**Group:** Sakhr & Hélène
**EPITECH Marseille - Promotion 2026**

---

## 📝 License

This project is part of the EPITECH curriculum.

---

## 🎓 Academic Context

**Project:** B-OOP-400 - NanoTekSpice  
**Year:** 2025-2026  
**Module:** Object-Oriented Programming  
**Institution:** EPITECH

---

## 🚧 Known Limitations

- Advanced components (4008, 4013, etc.) not yet implemented
- Loop mode requires manual CTRL+C to stop
- No graphical interface (CLI only)

---

## 🔮 Future Improvements

- [ ] Implement advanced components (RAM, ROM, Counters, etc.)
- [ ] Add circuit visualization
- [ ] Support for custom components
- [ ] Save/load simulation states
- [ ] Performance optimizations for large circuits

---

**Made with by Sakhr & Hélène**