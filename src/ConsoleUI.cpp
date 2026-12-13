#include "ConsoleUI.h"
#include <iostream>
#include <sstream>
void ConsoleUI::printLine(const std::string& message) {
    std::cout << message << std::endl;
}

int ConsoleUI::readIntWithDefault(const std::string& prompt, int defaultValue, int minValue) {
    while (true) {
        std::cout << prompt << " [default " << defaultValue << "]: ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return defaultValue;
        }
        if (line.empty()) {
            return defaultValue;
        }
        std::stringstream ss(line);
        int value = 0;
        char extra = '\0';
        if ((ss >> value) && !(ss >> extra) && value >= minValue) {
            return value;
        }
        std::cout << "Error: Invalid input. Please enter an integer >= " << minValue << "." << std::endl;
    }
}
int ConsoleUI::readMenuChoice(const std::string& prompt, int maxOption) {
    while (true) {
        std::cout << prompt << " ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 1;
        }
        std::stringstream ss(line);
        int choice = 0;
        char extra = '\0';
        if ((ss >> choice) && !(ss >> extra) && choice >= 1 && choice <= maxOption) {
            return choice;
        }
        std::cout << "Error: Please enter a number between 1 and " << maxOption << "." << std::endl;
    }
}
std::string ConsoleUI::readString(const std::string& prompt) {
    while (true) {
        std::cout << prompt << " ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "";
        }
        if (!line.empty()) {
            return line;
        }
        std::cout << "Error: Input cannot be empty." << std::endl;
    }
}
void ConsoleUI::waitForEnter() {
    std::cout << "Press Enter to go to the next time step.";
    std::string dummy;
    std::getline(std::cin, dummy);
}