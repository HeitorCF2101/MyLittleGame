# MyLittleGame

This project is a turn based combat system made with C++17 that I did to apply concepts that I studied by myself.
The game consists of two players attacking eachother by turns, they have an initial choice to attack or quit, if they choose to fight, they will take turns in choosing attacks preconfigured in the code with JSON data, the game ends if one of the players is defeated or if they choose to quit before the start of the battle.

---

## License
This project is licensed under the MIT License - see the [LICENSE.md](LICENSE.md) file

## Third Party Libraries
This project uses the following third party libraries:
- [nlohmann/json](nlohmann/json) - A JSON library for C++ (https://github.com/nlohmann/json.git)

# Tecnologies
- C++17 - Programming language (https://en.cppreference.com/w/cpp/17)
- CMake - Cross-platform build system (https://cmake.org/)
- [nlohmann/json](nlohmann/json) - A JSON library for C++ (https://github.com/nlohmann/json.git)
- VSCode - Code Editor (https://code.visualstudio.com/)

---

## How to build the project

1. Clone the repository
2. Create a build directory and navigate to it
3. Run `cmake ..` to generate the build files
4. Run `cmake --build build` to build the project
5. Run the executable generated in the build directory

--- 

## Implemented Features

- Turn based combat system
- Players can choose to attack or quit before the battle starts
- Players can choose from preconfigured attacks during their turn
- Players have health points and can be defeated
- Players can heal themselves during their turn
- Players can attack each other during their turn
- Players can see their health points and the health points of their opponent during the battle
- Players can see the available attacks and their damage during their turn
- The attacks, players and heal action are configured in a JSON file and loaded at runtime
- The actions are implemented using polymorphism and inheritance
- The game ends when one of the players is defeated