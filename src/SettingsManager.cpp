#include "SettingsManager.h"
#include <fstream>
#include <sstream>
bool SettingsManager::loadFromFile(const std::string& filePath, SimulationConfig& config, std::string& errorMessage) {
    std::ifstream inFile(filePath);
    if (!inFile.is_open()) {
        errorMessage = "Error: Could not open settings file '" + filePath + "'.";
        return false;
    }
    SimulationConfig temp = config;
    std::string line;
    int lineNum = 0;
    while (std::getline(inFile, line)) {
        lineNum++;
        if (line.empty() || line[0] == '#') continue;
        std::stringstream ss(line);
        std::string key;
        long long val = 0;
        char extra = '\0';
        if (!(ss >> key >> val) || (ss >> extra)) {
            errorMessage = "Error: Malformed entry on line " + std::to_string(lineNum) + " in '" + filePath + "'.";
            return false;
        }
        if (key == "seed" && val >= 0) temp.seed = static_cast<unsigned int>(val);
        else if (key == "totalOrders" && val >= 1) temp.totalOrders = static_cast<int>(val);
        else if (key == "maxArrivals" && val >= 1) temp.maxArrivals = static_cast<int>(val);
        else if (key == "numNormalChefs" && val >= 0) temp.numNormalChefs = static_cast<int>(val);
        else if (key == "numVegChefs" && val >= 0) temp.numVegChefs = static_cast<int>(val);
        else if (key == "normalChefSpeed" && val >= 1) temp.normalChefSpeed = static_cast<int>(val);
        else if (key == "vegChefSpeed" && val >= 1) temp.vegChefSpeed = static_cast<int>(val);
        else if (key == "ordersBeforeBreak" && val >= 1) temp.ordersBeforeBreak = static_cast<int>(val);
        else if (key == "normalBreakDuration" && val >= 0) temp.normalBreakDuration = static_cast<int>(val);
        else if (key == "vegBreakDuration" && val >= 0) temp.vegBreakDuration = static_cast<int>(val);
        else if (key == "autoPromotionLimit" && val >= 0) temp.autoPromotionLimit = static_cast<int>(val);
        else {
            errorMessage = "Error: Invalid key or out-of-range value '" + key + "' on line " + std::to_string(lineNum) + ".";
            return false;
        }
    }
    if (temp.numNormalChefs == 0 && temp.numVegChefs == 0) {
        errorMessage = "Error: Simulation requires at least one Normal or Vegetarian chef.";
        return false;
    }
    config = temp;
    return true;
}
bool SettingsManager::saveToFile(const std::string& filePath, const SimulationConfig& config, std::string& errorMessage) {
    std::ofstream outFile(filePath);
    if (!outFile.is_open()) {
        errorMessage = "Error: Could not write to settings file '" + filePath + "'.";
        return false;
    }
    outFile << "seed " << config.seed << "\n";
    outFile << "totalOrders " << config.totalOrders << "\n";
    outFile << "maxArrivals " << config.maxArrivals << "\n";
    outFile << "numNormalChefs " << config.numNormalChefs << "\n";
    outFile << "numVegChefs " << config.numVegChefs << "\n";
    outFile << "normalChefSpeed " << config.normalChefSpeed << "\n";
    outFile << "vegChefSpeed " << config.vegChefSpeed << "\n";
    outFile << "ordersBeforeBreak " << config.ordersBeforeBreak << "\n";
    outFile << "normalBreakDuration " << config.normalBreakDuration << "\n";
    outFile << "vegBreakDuration " << config.vegBreakDuration << "\n";
    outFile << "autoPromotionLimit " << config.autoPromotionLimit << "\n";
    return true;
}
bool SettingsManager::saveReportToFile(const std::string& filePath, const std::vector<std::string>& lines, std::string& errorMessage) {
    std::ofstream outFile(filePath);
    if (!outFile.is_open()) {
        errorMessage = "Error: Could not write report to '" + filePath + "'.";
        return false;
    }
    for (const std::string& line : lines) {
        outFile << line << "\n";
    }
    return true;
}