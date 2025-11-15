#include "ConsoleMenu.h"
#include <iostream>

int main() {
    try {
        std::cout << "=== Optimization Methods Program ===" << std::endl;
        std::cout << "Methods: Random Search and Conjugate Gradient" << std::endl;
        std::cout << "Functions: Quadratic, Rosenbrock, Sphere, Rastrigin, Ackley" << std::endl;
        std::cout << "Dimensions: 2D, 3D, 4D" << std::endl;

        ConsoleMenu menu;
        menu.run();

        std::cout << "Thank you for using the program!" << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}