#ifndef CHEF_H
#define CHEF_H

#include <string>

class Chef {
protected:
    std::string id;
    int speed;
    int ordersServed;
    int breakEndStep;

public:
    Chef(const std::string& id, int speed);
    virtual ~Chef() = default;

    std::string getId() const;
    int getSpeed() const;
    int getOrdersServed() const;
    int getBreakEndStep() const;

    void incrementOrdersServed();
    void setBreakEndStep(int step);
    int calcPrepTime(int dishes) const;

    virtual std::string typeName() const = 0;
};

#endif