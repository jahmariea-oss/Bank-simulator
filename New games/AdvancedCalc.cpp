#include <iostream>
#include <cmath>
#include <limits>

class AdvancedCalc {
private:
    // Helper to clear standard input stream errors
    void clearInput() {
        std::cin.clear(); // Clear error flags
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Helper to get a single number input
    double getSingleInput() {
        double num;
        while (true) {
            std::cout << "Enter a number: ";
            if (std::cin >> num) {
                return num; // Valid input
            } else {
                std::cout << "Invalid input. Please enter a valid number." << std::endl;
                clearInput(); // Clear the error and ignore the rest of the line
            }
        }
    }

    // Helper to get two number inputs
    void getTwoInputs(double &num1, double &num2) {
        while (true) {
            std::cout << "Enter first number: ";
            if (std::cin >> num1) break;
            std::cout << "Invalid input. Please enter a valid number." << std::endl;
            clearInput();
        
        }
        while (true) {
            std::cout << "Enter second number: ";
            if (std::cin >> num2) break;
            std::cout << "Invalid input. Please enter a valid number." << std::endl;
            clearInput();
        }
    }

public:
    void displayMenu() {
        std::cout << "=================================\n";
        std::cout << "     Advanced C++ Calculator     \n";
        std::cout << "=================================\n";
        std::cout << "1.  Addition (+)\n";
        std::cout << "2.  Subtraction (-)\n";
        std::cout << "3.  Multiplication (*)\n";
        std::cout << "4.  Division (/)\n";
        std::cout << "5.  Power (x^y)\n";
        std::cout << "6.  Square Root (√x)\n";
        std::cout << "7.  Sine (sin x) - Radians\n";
        std::cout << "8.  Cosine (cos x) - Radians\n";
        std::cout << "9.  Tangent (tan x) - Radians\n";
        std::cout << "10. Natural Logarithm (ln x)\n";
        std::cout << "11. Base-10 Logarithm (log x)\n";
        std::cout << "0.  Exit\n";
        std::cout << "====================================\n";
        std::cout << "Enter your choice (0-11): ";
    
    }

void run () {
    int choice;
    double n1, n2;
    while (true) {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number between 0 and 11." << std::endl;
            clearInput();
            continue;
        }

        if (choice == 0) {
            std::cout << "Exiting the calculator. Goodbye!" << std::endl;
            break;
        }
        switch (choice) {
            case 1: // Addition
                getTwoInputs(n1, n2);
                std::cout << "Result: " << n1 << " + " << n2 << " = " << n1 + n2 << std::endl;
                break;
            case 2: // Subtraction
                getTwoInputs(n1, n2);
                std::cout << "Result: " << n1 << " - " << n2 << " = " << n1 - n2 << std::endl;
                break;
            case 3: // Multiplication
                getTwoInputs(n1, n2);
                std::cout << "Result: " << n1 << " * " << n2 << " = " << n1 * n2 << std::endl;
                break;
            case 4: // Division
                getTwoInputs(n1, n2);
                if (n2 == 0) {
                    std::cout << "Error! Division by zero is not allowed." << std::endl;
                } else {
                    std::cout << "Result: " << n1 << " / " << n2 << " = " << n1 / n2 << std::endl;
                }
                break;
            case 5: // Power
                getTwoInputs(n1, n2);
                std::cout << "Result: " << std::pow(n1, n2) << "\n";
                break;
            case 6: // Square Root
                n1 = getSingleInput();
                if (n1 < 0) {
                    std::cout << "Error! Square root of a negative number is not allowed." << std::endl;
                } else {
                    std::cout << "Result "<< std::sqrt(n1) << "\n";
                }
                break;
            case 7: // Sine
                n1 = getSingleInput();
                std::cout << "Result: " << std::sin(n1) << "\n";
                break;
            case 8: // Cosine
                n1 = getSingleInput();
                std::cout << "Result: " << std::cos(n1) << "\n";
                break;
            case 9: // Tangent
                n1 = getSingleInput();
                std::cout << "Result: " << std::tan(n1) << "\n";
                break;
            case 10: // Natural Logarithm
                n1 = getSingleInput();
                if (n1 <= 0) {
                    std::cout << "Error! Natural logarithm of non-positive numbers is not allowed." << std::endl;
                } else {
                    std::cout << "Result: " << std::log(n1) << "\n";
                }
                break;
            case 11: // Base-10 Logarithm
                n1 = getSingleInput();
                if (n1 <= 0) {
                    std::cout << "Error! Logarithm of non-positive numbers is not allowed." << std::endl;
                } else {
                    std::cout << "Result: " << std::log10(n1) << "\n";
                }
                break;
            default:
                std::cout << "Invalid choice. Please enter a number between 0 and 11." << std::endl;
                break;
        }
    }
}
};

int main() {
    AdvancedCalc calc;
    calc.run();
    return 0;
}