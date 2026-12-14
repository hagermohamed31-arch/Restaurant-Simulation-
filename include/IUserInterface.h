#ifndef IUSER_INTERFACE_H
#define IUSER_INTERFACE_H
#include <string>
class IUserInterface {
public:
    virtual ~IUserInterface() = default;
    virtual void printLine(const std::string& message) = 0;
    virtual int readIntWithDefault(const std::string& prompt, int defaultValue, int minValue) = 0;
    virtual int readMenuChoice(const std::string& prompt, int maxOption) = 0;
    virtual std::string readString(const std::string& prompt) = 0;
    virtual void waitForEnter() = 0;
};
#endif