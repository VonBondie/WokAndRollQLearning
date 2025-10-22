# Wok And Roll Q-Learning

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![CMake](https://img.shields.io/badge/CMake-3.10+-green.svg)](https://cmake.org/)

A reinforcement learning implementation for solving the dice re-rolling problem in the "Wok And Roll" board game using Q-learning algorithm.

## 🎯 Overview

This project implements a Q-learning agent that learns the optimal strategy for re-rolling dice in the Wok And Roll board game. The agent learns to maximize points by making intelligent decisions about which dice to re-roll based on available recipes and current dice configuration.

## 🚀 Features

- **Q-Learning Algorithm**: Implements standard Q-learning with ε-greedy exploration
- **Flexible Configuration**: Supports different numbers of dice and recipe sets
- **Value Table Generation**: Creates optimal value tables using dynamic programming
- **Command Line Interface**: Easy-to-use CLI with comprehensive parameter options
- **Comprehensive Testing**: Full test suite with Google Test framework
- **Performance Monitoring**: Detailed learning progress and evaluation metrics

## 📁 Project Structure

```
WokAndRollQLearning/
├── src/                          # Core source code
│   ├── main.cpp                  # Main Q-learning application
│   ├── QTable.h/cpp             # Q-value storage and management
│   ├── ValueTable.h/cpp         # State value calculation
│   ├── ActionTable.h/cpp        # Valid action management
│   ├── State.h/cpp              # Game state representation
│   ├── Action.h/cpp             # Action representation
│   ├── RecipeLoader.h/cpp       # Recipe file loading
│   └── common.h                 # Common utilities
├── tools/                        # Utility tools
│   └── create_value_table_from_recipe.cpp  # Value table generator
├── test/                         # Test suite
│   └── source/                  # Test source files
├── data/                         # Sample data files
│   └── test_recipes_6dice.txt   # Sample recipe file
├── CMakeLists.txt               # Build configuration
└── README.md                    # This file
```

## 🛠️ Requirements

- **CMake** 3.10 or higher
- **C++17** compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- **Google Test** (automatically handled by CMake)
- **Make** or **Ninja** build system

## 🔧 Installation

### 1. Clone the repository
```bash
git clone https://github.com/yourusername/WokAndRollQLearning.git
cd WokAndRollQLearning
```

### 2. Build the project
```bash
mkdir build
cd build
cmake ..
make
```

### 3. Run tests (optional)
```bash
make run_all_tests
```

## 🎮 Usage

### Main Q-Learning Application

#### Interactive Mode
```bash
./build/main
```

#### Command Line Mode
```bash
# Basic usage with default parameters
./build/main -r data/test_recipes_6dice.txt

# Custom parameters
./build/main -e 0.2 -a 0.05 -g 0.9 -ep 5000 -n 6

# Using pre-computed value table
./build/main -m 2 -v value_table_6dice.txt
```

#### Available Options
- `-n <number>`: Number of dice (default: 6)
- `-k <number>`: Maximum re-roll count (default: 2)
- `-e <number>`: Exploration rate ε (default: 0.1)
- `-a <number>`: Learning rate α (default: 0.1)
- `-g <number>`: Discount factor γ (default: 0.0)
- `-ep <number>`: Number of learning episodes (default: 10000)
- `-r <file>`: Recipe file path
- `-v <file>`: Value table file path
- `-m <1-4>`: Initialization method
- `-h`: Show help

### Value Table Generator

Create value tables from recipe files:

```bash
# Generate value table for 6 dice
./build/tools/create_value_table_from_recipe -r data/test_recipes_6dice.txt

# Generate value table for 4 dice with custom output
./build/tools/create_value_table_from_recipe -r my_recipes.txt -n 4 -o my_vtable.txt
```

## 📊 Algorithm Details

### Q-Learning Implementation

The Q-learning algorithm is implemented with the following components:

1. **State Space**: All possible dice configurations (using combinations with repetition)
2. **Action Space**: Valid re-rolling actions for each state
3. **Reward Function**: Difference in state values between consecutive states
4. **Q-Value Update**: Standard Q-learning update rule with learning rate α and discount factor γ

### Value Table Generation

The value table is computed using dynamic programming to solve the knapsack problem for each possible dice configuration, maximizing the total points achievable with available recipes.

## 🧪 Testing

Run the comprehensive test suite:

```bash
# Run all tests
make run_all_tests

# Run specific test categories
make run_state_tests
make run_qtable_tests
make run_value_table_tests
```

## 🐛 Debugging

### VSCode Debug Configuration

The project includes pre-configured VSCode debug settings for easy debugging:

#### Available Debug Configurations

1. **Debug Main Program (Interactive)**
   - Runs the main program in interactive mode
   - Allows step-by-step debugging through the Q-learning process

2. **Debug Main Program (CLI Args)**
   - Runs with pre-configured command line arguments
   - Uses VTable file: `data/value_table_6dice.txt`
   - Parameters: ε=0.2, α=0.05, γ=0.9, episodes=100

3. **Debug Main Program (Recipe File)**
   - Runs with recipe file initialization
   - Parameters: ε=0.1, α=0.1, γ=0.0, episodes=1000

#### How to Debug

1. **Open VSCode** in the project directory
2. **Set breakpoints** in the source code where you want to pause execution
3. **Press F5** or go to Run → Start Debugging
4. **Select** one of the debug configurations from the dropdown
5. **Debug** using standard VSCode debugging controls:
   - F10: Step Over
   - F11: Step Into
   - Shift+F11: Step Out
   - F5: Continue
   - Shift+F5: Stop

#### Debug Features

- **Variable inspection**: Hover over variables to see their values
- **Call stack**: View the function call hierarchy
- **Watch expressions**: Monitor specific variables or expressions
- **Debug console**: Execute expressions in the current context

### Command Line Debugging

For command line debugging with GDB:

```bash
# Build with debug symbols
cd build
make main

# Start GDB debugging
gdb ./build/main

# Set breakpoints and run
(gdb) break main
(gdb) run -e 0.2 -a 0.05 -g 0.9 -ep 100 -m 2 -v data/value_table_6dice.txt
```

## 📈 Performance

The implementation includes detailed performance monitoring:

- Learning progress tracking every 500 episodes
- Q-value statistics (mean, max, min)
- Learning time and evaluation metrics
- Memory usage optimization

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add some amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- Inspired by the "Wok And Roll" board game
- Built with modern C++ and CMake
- Uses Google Test for comprehensive testing

## 📞 Support

If you encounter any issues or have questions, please:

1. Check the [Issues](https://github.com/yourusername/WokAndRollQLearning/issues) page
2. Create a new issue with detailed description
3. Contact the maintainers

---

**Happy Learning! 🎲🤖**