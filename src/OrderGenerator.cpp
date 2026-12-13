#include "OrderGenerator.h"
#include "NormalOrder.h"
#include "VegOrder.h"
#include "VIPOrder.h"
#include <algorithm>
#include <string>
OrderGenerator::OrderGenerator(unsigned int seed, int totalOrders, int maxArrivals, int vipPercent)
    : rng(seed),
      totalOrdersToGenerate(totalOrders),
      generatedCount(0),
      maxArrivalsPerStep(maxArrivals),
      vipPercent(vipPercent) {}
bool OrderGenerator::hasMoreOrders() const {
    return generatedCount < totalOrdersToGenerate;
}
int OrderGenerator::getGeneratedCount() const {
    return generatedCount;
}
std::vector<Order*> OrderGenerator::generateOrders(int currentStep) {
    std::vector<Order*> newOrders;
    if (!hasMoreOrders() || maxArrivalsPerStep <= 0) {
        return newOrders;
    }
    std::uniform_int_distribution<int> countDist(0, maxArrivalsPerStep);
    int remaining = totalOrdersToGenerate - generatedCount;
    int numToCreate = std::min(countDist(rng), remaining);
    std::uniform_int_distribution<int> typeDist(1, 100);
    std::uniform_int_distribution<int> dishDist(1, 5);
    std::uniform_int_distribution<int> vipValDist(10, 100);
    for (int i = 0; i < numToCreate; ++i) {
        generatedCount++;
        int dishes = dishDist(rng);
        int roll = typeDist(rng);
        if (roll <= vipPercent) {
            std::string id = "VIP" + std::to_string(generatedCount);
            int value = vipValDist(rng);
            newOrders.push_back(new VIPOrder(id, currentStep, dishes, value));
        } else if (roll <= vipPercent + (100 - vipPercent) / 2) {
            std::string id = "NOR" + std::to_string(generatedCount);
            newOrders.push_back(new NormalOrder(id, currentStep, dishes));
        } else {
            std::string id = "VEG" + std::to_string(generatedCount);
            newOrders.push_back(new VegOrder(id, currentStep, dishes));
        }
    }
    return newOrders;
}