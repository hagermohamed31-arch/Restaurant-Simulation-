#include "ConsoleUI.h"
#include "Restaurant.h"
#include "SettingsManager.h"
#include <string>
#include <vector>
int main() {
    ConsoleUI ui;
    SimulationConfig config;
    ui.printLine("========================================");
    ui.printLine("RESTAURANT MANAGEMENT SIMULATION");
    ui.printLine("========================================");
    ui.printLine("Configuration Source:");
    ui.printLine("1. Load settings from file");
    ui.printLine("2. Enter settings manually");
    int sourceChoice = ui.readMenuChoice("Enter your choice:", 2);
    if (sourceChoice == 1) {
        while (true) {
            std::string path = ui.readString("Enter settings file path (e.g., settings/default.txt):");
            std::string errorMsg;
            if (SettingsManager::loadFromFile(path, config, errorMsg)) {
                ui.printLine("Settings loaded successfully from '" + path + "'.");
                break;
            }
            ui.printLine(errorMsg);
            ui.printLine("1. Try another file path");
            ui.printLine("2. Switch to manual entry");
            int fallback = ui.readMenuChoice("Enter your choice:", 2);
            if (fallback == 2) {
                sourceChoice = 2;
                break;
            }
        }
    }

    if (sourceChoice == 2) {
        config.seed = static_cast<unsigned int>(ui.readIntWithDefault("Random seed", 42, 0));
        config.totalOrders = ui.readIntWithDefault("Total orders to simulate", 15, 1);
        config.maxArrivals = ui.readIntWithDefault("Maximum arrivals per time step", 3, 1);

        while (true) {
            config.numNormalChefs = ui.readIntWithDefault("Number of Normal chefs", 2, 0);
            config.numVegChefs = ui.readIntWithDefault("Number of Vegetarian chefs", 2, 0);
            if (config.numNormalChefs + config.numVegChefs >= 1) {
                break;
            }
            ui.printLine("Error: At least one Normal or Vegetarian chef is required.");
        }
        config.normalChefSpeed = ui.readIntWithDefault("Normal chef speed (dishes/step)", 2, 1);
        config.vegChefSpeed = ui.readIntWithDefault("Vegetarian chef speed (dishes/step)", 2, 1);
        config.ordersBeforeBreak = ui.readIntWithDefault("Orders before chef break", 3, 1);
        config.normalBreakDuration = ui.readIntWithDefault("Normal chef break duration (steps)", 2, 0);
        config.vegBreakDuration = ui.readIntWithDefault("Vegetarian chef break duration (steps)", 2, 0);
        config.autoPromotionLimit = ui.readIntWithDefault("Auto-promotion wait limit (steps)", 5, 0);
        ui.printLine("Save these settings to a file?");
        ui.printLine("1. Yes");
        ui.printLine("2. No");
        int saveChoice = ui.readMenuChoice("Enter your choice:", 2);
        if (saveChoice == 1) {
            std::string savePath = ui.readString("Enter file path to save settings (e.g., settings/custom.txt):");
            std::string errorMsg;
            if (SettingsManager::saveToFile(savePath, config, errorMsg)) {
                ui.printLine("Settings saved to '" + savePath + "'.");
            } else {
                ui.printLine(errorMsg);
            }
        }
    }
    ui.printLine("Select Simulation Mode:");
    ui.printLine("1. Step-by-Step Mode");
    ui.printLine("2. Silent Mode");
    config.simulationMode = ui.readMenuChoice("Enter your choice:", 2);
    Restaurant restaurant(config, &ui);
    restaurant.run();
    std::vector<std::string> report = restaurant.buildFinalReport();
    for (const std::string& line : report) {
        ui.printLine(line);
    }
    ui.printLine("Save final report to a file?");
    ui.printLine("1. Yes");
    ui.printLine("2. No");
    int reportChoice = ui.readMenuChoice("Enter your choice:", 2);
    if (reportChoice == 1) {
        std::string reportPath = ui.readString("Enter output report file path (e.g., report.txt):");
        std::string errorMsg;
        if (SettingsManager::saveReportToFile(reportPath, report, errorMsg)) {
            ui.printLine("Final report saved to '" + reportPath + "'.");
        } else {
            ui.printLine(errorMsg);
        }
    }
    return 0;
}