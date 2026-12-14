#ifndef SETTINGS_MANAGER_H
#define SETTINGS_MANAGER_H
#include "Restaurant.h"
#include <string>
#include <vector>
class SettingsManager {
public:
    // Loads configuration from a file; returns true on success, false if file cannot be opened/parsed
    static bool loadFromFile(const std::string& filePath, SimulationConfig& config, std::string& errorMessage);
    static bool saveToFile(const std::string& filePath, const SimulationConfig& config, std::string& errorMessage);
    static bool saveReportToFile(const std::string& filePath, const std::vector<std::string>& lines, std::string& errorMessage);
};
#endif