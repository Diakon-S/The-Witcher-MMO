#pragma once
#include <iostream>
#include <memory>
#include "Observer.h"
#include "Logging.h"

class Base : public IObserver {
private:
    int health;
    int maxUnits;
    int maxBuildings;
    int currentUnitsCount;
    int resourcesGold;
    std::shared_ptr<ILogger> logger_;
public:
    Base(int hp, int maxU, int maxB, std::shared_ptr<ILogger> logger)
        : health(hp), maxUnits(maxU), maxBuildings(maxB), currentUnitsCount(0), resourcesGold(0), logger_(logger) {
    }

    int getMaxUnits() const { return maxUnits; }
    int getMaxBuildings() const { return maxBuildings; }
    int getHealth() const { return health; }
    int getCurrentUnits() const { return currentUnitsCount; }
    int getResources() const { return resourcesGold; }

    void takeDamage(int amount) {
        health -= amount;
        if (health < 0) health = 0;
        std::cout << "[БАЗА] Получен урон: " << amount << "! Осталось HP: " << health << "\n";
        if (logger_) logger_->log(LogEvent("ALERT", "BASE", "Base took " + std::to_string(amount) + " damage. HP: " + std::to_string(health)));
    }

    bool isDestroyed() const { return health <= 0; }

    void onUnitEvent(const UnitEvent& event) override {
        if (event.eventType == UnitEvent::Type::Created) currentUnitsCount++;
        else if (event.eventType == UnitEvent::Type::Destroyed) currentUnitsCount--;
        else if (event.eventType == UnitEvent::Type::ResourcesCollected) resourcesGold += event.value;
    }

    void restoreState(int units, int gold) {
        currentUnitsCount = units;
        resourcesGold = gold;
    }

    void printStatus() const {
        std::cout << "База HP: " << health << " | Юниты: " << currentUnitsCount << "/" << maxUnits << " | Золото: " << resourcesGold;
    }
};

inline std::ostream& operator<<(std::ostream& os, const Base& b) {
    os << "Base (HP: " << b.getHealth() << ")";
    return os;
}