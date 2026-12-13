#include "Restaurant.h"
#include "NormalChef.h"
#include "VegChef.h"
#include <algorithm>
#include <iomanip>
#include <sstream>
Restaurant::Restaurant(const SimulationConfig& cfg, IUserInterface* userInterface)
    : config(cfg),
      ui(userInterface),
      generator(cfg.seed, cfg.totalOrders, cfg.maxArrivals),
      currentStep(0),
      autoPromotedCount(0) {
    for (int i = 1; i <= config.numNormalChefs; ++i) {
        Chef* chef = new NormalChef("NC" + std::to_string(i), config.normalChefSpeed);
        readyNormalChefs.push_back(chef);
        allChefs.push_back(chef);
    }
    for (int i = 1; i <= config.numVegChefs; ++i) {
        Chef* chef = new VegChef("VC" + std::to_string(i), config.vegChefSpeed);
        readyVegChefs.push_back(chef);
        allChefs.push_back(chef);
    }
}
Restaurant::~Restaurant() {
    for (Order* order : allOrders) {
        delete order;
    }
    for (Chef* chef : allChefs) {
        delete chef;
    }
}
void Restaurant::addNormalOrder(NormalOrder* order) {
    waitingNormal.push_back(order);
}
void Restaurant::addVegOrder(VegOrder* order) {
    waitingVeg.push_back(order);
}
void Restaurant::addVIPOrder(VIPOrder* order) {
    waitingVIP.push(order);
}
void Restaurant::handleArrivals() {
    std::vector<Order*> arrivals = generator.generateOrders(currentStep);
    for (Order* order : arrivals) {
        allOrders.push_back(order);
        order->joinWaitingList(*this);
    }
}
void Restaurant::handleAutoPromotion() {
    if (config.autoPromotionLimit <= 0) return;
    while (!waitingNormal.empty()) {
        NormalOrder* frontOrder = waitingNormal.front();
        int waited = currentStep - frontOrder->getArrivalStep();
        if (waited >= config.autoPromotionLimit) {
            waitingNormal.pop_front();
            VIPOrder* promoted = new VIPOrder(
                frontOrder->getId(),
                frontOrder->getArrivalStep(),
                frontOrder->getDishes(),
                50
            );
            allOrders.push_back(promoted);
            waitingVIP.push(promoted);
            autoPromotedCount++;
        } else {
            break;
        }
    }
}
void Restaurant::handleCompletions() {
    auto it = inService.begin();
    while (it != inService.end()) {
        if (it->finishStep <= currentStep) {
            Order* order = it->order;
            Chef* chef = it->chef;
            order->setFinishStep(currentStep);
            finishedOrders.push_back(order);
            chef->incrementOrdersServed();
            if (config.ordersBeforeBreak > 0 &&
                chef->getOrdersServed() % config.ordersBeforeBreak == 0) {
                int breakDuration = (chef->typeName() == "Normal")
                                        ? config.normalBreakDuration
                                        : config.vegBreakDuration;
                chef->setBreakEndStep(currentStep + breakDuration);
                onBreakChefs.push_back(chef);
            } else {
                if (chef->typeName() == "Normal") {
                    readyNormalChefs.push_back(chef);
                } else {
                    readyVegChefs.push_back(chef);
                }
            }
            it = inService.erase(it);
        } else {
            ++it;
        }
    }
}
void Restaurant::handleBreakReturns() {
    auto it = onBreakChefs.begin();
    while (it != onBreakChefs.end()) {
        Chef* chef = *it;
        if (chef->getBreakEndStep() <= currentStep) {
            if (chef->typeName() == "Normal") {
                readyNormalChefs.push_back(chef);
            } else {
                readyVegChefs.push_back(chef);
            }
            it = onBreakChefs.erase(it);
        } else {
            ++it;
        }
    }
}
void Restaurant::assignOrders() {
    while (!waitingVIP.empty() && (!readyNormalChefs.empty() || !readyVegChefs.empty())) {
        VIPOrder* order = waitingVIP.top();
        waitingVIP.pop();
        Chef* chef = nullptr;
        if (!readyNormalChefs.empty()) {
            chef = readyNormalChefs.front();
            readyNormalChefs.pop_front();
        } else {
            chef = readyVegChefs.front();
            readyVegChefs.pop_front();
        }
        int prepTime = chef->calcPrepTime(order->getDishes());
        order->setStartStep(currentStep);
        inService.push_back({order, chef, currentStep + prepTime});
    }
    while (!waitingNormal.empty() && !readyNormalChefs.empty()) {
        NormalOrder* order = waitingNormal.front();
        waitingNormal.pop_front();
        Chef* chef = readyNormalChefs.front();
        readyNormalChefs.pop_front();
        int prepTime = chef->calcPrepTime(order->getDishes());
        order->setStartStep(currentStep);
        inService.push_back({order, chef, currentStep + prepTime});
    }
    while (!waitingVeg.empty() && !readyVegChefs.empty()) {
        VegOrder* order = waitingVeg.front();
        waitingVeg.pop_front();
        Chef* chef = readyVegChefs.front();
        readyVegChefs.pop_front();
        int prepTime = chef->calcPrepTime(order->getDishes());
        order->setStartStep(currentStep);
        inService.push_back({order, chef, currentStep + prepTime});
    }
}
bool Restaurant::isFinished() const {
    return !generator.hasMoreOrders() &&
           waitingVIP.empty() &&
           waitingNormal.empty() &&
           waitingVeg.empty() &&
           inService.empty();
}
void Restaurant::printStepStatus() const {
    ui->printLine("========================================");
    ui->printLine("Time Step: " + std::to_string(currentStep));
    ui->printLine("Waiting VIP: " + std::to_string(waitingVIP.size()) +
                  " | Waiting Normal: " + std::to_string(waitingNormal.size()) +
                  " | Waiting Veg: " + std::to_string(waitingVeg.size()));
    ui->printLine("Ready Normal Chefs: " + std::to_string(readyNormalChefs.size()) +
                  " | Ready Veg Chefs: " + std::to_string(readyVegChefs.size()) +
                  " | On Break: " + std::to_string(onBreakChefs.size()));
    ui->printLine("In-Service Orders: " + std::to_string(inService.size()) +
                  " | Finished Orders: " + std::to_string(finishedOrders.size()));
}
void Restaurant::run() {
    while (!isFinished()) {
        currentStep++;
        handleCompletions();
        handleBreakReturns();
        handleArrivals();
        handleAutoPromotion();
        assignOrders();
        if (config.simulationMode == 1) {
            printStepStatus();
            if (!isFinished()) {
                ui->waitForEnter();
            }
        }
    }
    if (config.simulationMode == 2) {
        ui->printLine("Silent Mode: Simulation completed at Time Step " + std::to_string(currentStep) + ".");
    }
}
std::vector<std::string> Restaurant::buildFinalReport() const {
    std::vector<std::string> lines;
    lines.push_back("========================================");
    lines.push_back("FINAL SIMULATION REPORT");
    lines.push_back("========================================");
    lines.push_back("Total Simulation Steps: " + std::to_string(currentStep));
    lines.push_back("Total Orders Served: " + std::to_string(finishedOrders.size()));
    lines.push_back("Auto-Promoted Normal Orders: " + std::to_string(autoPromotedCount));
    double totalWait = 0.0;
    double totalService = 0.0;
    for (const Order* order : finishedOrders) {
        int wt = order->getStartStep() - order->getArrivalStep();
        int st = order->getFinishStep() - order->getStartStep();
        totalWait += wt;
        totalService += st;
    }
    double avgWait = finishedOrders.empty() ? 0.0 : totalWait / finishedOrders.size();
    double avgService = finishedOrders.empty() ? 0.0 : totalService / finishedOrders.size();
    std::ostringstream ossWait, ossServ;
    ossWait << std::fixed << std::setprecision(2) << avgWait;
    ossServ << std::fixed << std::setprecision(2) << avgService;
    lines.push_back("Average Waiting Time: " + ossWait.str());
    lines.push_back("Average Service Time: " + ossServ.str());
    lines.push_back("----------------------------------------");
    lines.push_back("Order Details (FT | ID | AT | WT | ST):");
    for (const Order* order : finishedOrders) {
        int wt = order->getStartStep() - order->getArrivalStep();
        int st = order->getFinishStep() - order->getStartStep();
        lines.push_back(
            std::to_string(order->getFinishStep()) + " | " +
            order->getId() + " (" + order->typeName() + ") | AT: " +
            std::to_string(order->getArrivalStep()) + " | WT: " +
            std::to_string(wt) + " | ST: " +
            std::to_string(st)
        );
    }
    return lines;
}