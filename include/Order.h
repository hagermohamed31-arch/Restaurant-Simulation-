#ifndef ORDER_H
#define ORDER_H

#include <string>

class Restaurant;

class Order {
protected:
    std::string id;
    int arrivalStep;
    int dishes;
    int startStep;
    int finishStep;

public:
    Order(const std::string& id, int arrivalStep, int dishes);
    virtual ~Order() = default;

    std::string getId() const;
    int getArrivalStep() const;
    int getDishes() const;
    int getStartStep() const;
    int getFinishStep() const;

    void setStartStep(int step);
    void setFinishStep(int step);

    virtual std::string typeName() const = 0;
    virtual void joinWaitingList(Restaurant& restaurant) = 0;
};

#endif