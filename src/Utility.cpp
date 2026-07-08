#include "Utility.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>

namespace Utility {

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\n\r");
    return s.substr(start, end - start + 1);
}

std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }
    return tokens;
}

std::string toUpper(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                    [](unsigned char c) { return std::toupper(c); });
    return result;
}

std::string formatTime(std::time_t t) {
    if (t == 0) return "N/A";
    char buffer[64];
    std::tm* tmPtr = std::localtime(&t);
    std::strftime(buffer, sizeof(buffer), "%d-%b-%Y %I:%M %p", tmPtr);
    return std::string(buffer);
}

void printHeader(const std::string& title) {
    std::cout << "================================\n";
    std::cout << "   " << title << "\n";
    std::cout << "================================\n";
}

void printLine() {
    std::cout << "--------------------------------\n";
}

void pause() {
    std::cout << "\nPress ENTER to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value < minVal || value > maxVal) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between "
                      << minVal << " and " << maxVal << ".\n";
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

}
