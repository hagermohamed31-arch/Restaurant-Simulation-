#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H
#include "IUserInterface.h"
class ConsoleUI : public IUserInterface {
public:
    void printLine(const std::string& message) override;
    int readIntWithDefault(const std::string& prompt, int defaultValue, int minValue) override;
    int readMenuChoice(const std::string& prompt, int maxOption) override;
    std::string readString(const std::string& prompt) override;
    void waitForEnter() override;
};
#endif