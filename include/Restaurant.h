#ifndef RESTAURANT_H
#define RESTAURANT_H
#include "Chef.h"
#include "IUserInterface.h"
#include "NormalOrder.h"
#include "Order.h"
#include "OrderGenerator.h"
#include "VIPCompare.h"
#include "VIPOrder.h"
#include "VegOrder.h"
#include <deque>
#include <queue>
#include <string>
#include <vector>
struct InServiceEntry {
    Order* order;
    Chef* chef;
    int finishStep;
};
struct SimulationConfig {
    unsigned int seed = 1;
    int totalOrders = 10;
    int maxArrivals = 3;
    int numNormalChefs = 2;
    int numVegChefs = 2;
    int normalChefSpeed = 1;
    int vegChefSpeed = 1;
    int ordersBeforeBreak = 3;
    int normalBreakDuration = 2;
    int vegBreakDuration = 2;
    int autoPromotionLimit = 5;
    int simulationMode = 1; // 1 = Step-by-Step, 2 = Silent
};
class Restaurant {
private:
    SimulationConfig config;
    IUserInterface* ui;
    OrderGenerator generator;
    int currentStep;
    int autoPromotedCount;
    std::deque<NormalOrder*> waitingNormal;
    std::deque<VegOrder*> waitingVeg;
    std::priority_queue<VIPOrder*, std::vector<VIPOrder*>, VIPCompare> waitingVIP;
    std::deque<Chef*> readyNormalChefs;
    std::deque<Chef*> readyVegChefs;
    std::vector<Chef*> onBreakChefs;
    std::vector<Chef*> allChefs;
    std::vector<InServiceEntry> inService;
    std::vector<Order*> finishedOrders;
    std::vector<Order*> allOrders;
    void handleArrivals();
    void handleAutoPromotion();
    void handleCompletions();
    void handleBreakReturns();
    void assignOrders();
    void printStepStatus() const;
    bool isFinished() const;
public:
    Restaurant(const SimulationConfig& cfg, IUserInterface* userInterface);
    ~Restaurant();
    void addNormalOrder(NormalOrder* order);
    void addVegOrder(VegOrder* order);
    void addVIPOrder(VIPOrder* order);
    void run();
    std::vector<std::string> buildFinalReport() const;
};
#endif