#ifndef UTILITY_H
#define UTILITY_H

#include <string>
#include <vector>
#include <ctime>

namespace Utility {
    std::string trim(const std::string& s);
    std::vector<std::string> split(const std::string& s, char delimiter);
    std::string toUpper(const std::string& s);
    std::string formatTime(std::time_t t);
    void printHeader(const std::string& title);
    void printLine();
    void pause();
    int readIntInRange(const std::string& prompt, int minVal, int maxVal);
}

#endif
