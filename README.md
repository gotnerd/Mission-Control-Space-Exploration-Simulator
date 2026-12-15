# MISSION CONTROL – Space Exploration Simulator

![Language](https://img.shields.io/badge/Language-C%2B%2B20-blue)
![Build](https://img.shields.io/badge/Build-CMake-green)
![Version](https://img.shields.io/badge/Version-1.0-blue)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

## Project Overview

MISSION CONTROL is an interactive, console-based space exploration
simulator developed as a collaborative software engineering project
at the University of Michigan-Flint.

Players assume the role of a mission commander responsible for
managing spacecraft resources, responding to randomized emergencies,
and successfully navigating to a selected destination.

## Academic Affiliation

- University of Michigan-Flint
- College of Innovation & Technology
- CSC 175 – Problem Solving and Programming I
- Fall 2026

## Development Team

| Team Member | Role |
|---|---|
| Michael Bonacci | Project Lead & C++ Developer |
| Robby Godfrey | C++ Developer |
| Tamia Perry | C++ Developer |

## Project Leadership

As Project Lead, Michael Bonacci coordinated team responsibilities,
established a cohesive coding environment, facilitated modular
development, and integrated independently developed components
into a unified application.

The development process emphasized collaboration, accountability,
technical communication, and preservation of individual contributions.

## Key Features

- Interactive mission command interface
- Commander and crew identification
- Multiple mission destinations
- Launch countdown sequence
- Dynamic spacecraft resource management
- Unicode resource status gauges
- Randomized emergency scenarios
- Decision-based mission outcomes
- Mission performance scoring
- Persistent high-score records
- Daily mission logging
- User input validation
- File handling and error detection

## Mission Destinations

| Destination | Simulated Duration | Score Multiplier |
|---|---:|---:|
| Moon | 3 days | 1.00x |
| Mars | 5 days | 1.15x |
| Europa | 7 days | 1.30x |

## Resource Management

Commanders must maintain four critical resources throughout
each mission:

- Fuel
- Oxygen
- Hull integrity
- Supplies

Example resource status:

    Fuel     [█████████░]
    Oxygen   [█████████░]
    Hull     [██████████]
    Supplies [█████████░]

## Emergency Scenarios

The simulator randomly generates three emergency scenarios:

- Solar storms
- Asteroid fields
- Engine failures

Each scenario presents multiple response options with different
consequences for spacecraft resources.

## Technical Architecture

The application demonstrates the following C++ concepts:

- Structures and data modeling
- Modular programming
- Functions and pass-by-reference
- Vectors
- Nested loops
- Conditional logic
- Input validation
- Random number generation
- File input/output
- State management
- Mathematical scoring algorithms

## Technologies

| Technology | Purpose |
|---|---|
| C++20 | Application development |
| CLion | Integrated development environment |
| CMake | Build configuration |
| Git | Version control |
| GitHub | Source code repository |

## Build and Run

### Requirements

- C++20-compatible compiler
- CMake 3.16 or newer
- UTF-8-compatible terminal

### Compilation

From the project root directory:

```bash
cmake -S . -B build
cmake --build build
```

### Execution

On macOS or Linux:

```bash
./build/MissionControl_V2
```

## Project Structure

```text
MissionControl_V2/
├── main.cpp
├── CMakeLists.txt
├── README.md
└── .gitignore
```

Mission logs and performance records are generated automatically
during application execution.


## Application Screenshots

### Main Menu
![Main Menu](screenshots/main-menu.png)

### Mission Status
![Mission Status](screenshots/mission-status.png)

### Randomized Emergency Event
![Mission Event](screenshots/mission-event.png)

### Successful Mission
![Mission Success](screenshots/mission-success.png)



## Future Enhancements

- Graphical user interface
- Additional mission destinations
- Expanded emergency scenarios
- Advanced spacecraft resource modeling
- Automated unit testing
- Enhanced mission analytics

## Acknowledgments

Developed collaboratively as part of the Computer Science
program at the University of Michigan-Flint.

Mission durations, resource consumption, and scoring are
simplified simulation rules intended for educational purposes.

---

MISSION CONTROL – Space Exploration Simulator

Fall 2026 | University of Michigan-Flint
