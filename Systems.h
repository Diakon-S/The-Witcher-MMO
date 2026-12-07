#pragma once
#include "Domain.h"
#include "Unit.h"
#include <map>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>

class ResourceSystem {
private:
    std::map<ResourceType, int> resources;
public:
    ResourceSystem() {
        resources[ResourceType::Wood] = 500;
        resources[ResourceType::Metal] = 500;
        resources[ResourceType::Energy] = 500;
    }
    void addResources(ResourceType type, int amount) { resources[type] += amount; }
    bool spendResources(ResourceType type, int amount) {
        if (resources[type] >= amount) { resources[type] -= amount; return true; }
        return false;
    }
    int getResource(ResourceType type) const { return resources.at(type); }
    void setResources(ResourceType type, int amount) { resources[type] = amount; }
    void printStats() const {
        std::cout << "Ресурсы: Дерево=" << resources.at(ResourceType::Wood)
            << ", Металл=" << resources.at(ResourceType::Metal)
            << ", Энергия=" << resources.at(ResourceType::Energy) << "\n";
    }
};

class CombatSystem {
private:
    std::shared_ptr<ILogger> logger_;
public:
    CombatSystem(std::shared_ptr<ILogger> logger) : logger_(logger) {}

    void resolveCombat(Unit& attacker, Unit& target) {
        int dmg = attacker.getAttack();
        if (logger_) logger_->log(LogEvent("INFO", "COMBAT", attacker.getName() + " attacks " + target.getName() + " for " + std::to_string(dmg) + " damage."));
        target.takeDamage(dmg);
    }
};

class UnitManager {
public:
    std::vector<std::shared_ptr<Unit>> allUnits;
    std::vector<std::shared_ptr<ResourcePoint>> resourcePoints;
    int nextUnitId = 1;
    int nextResourceId = 1;

    UnitManager() {
        resourcePoints.push_back(std::make_shared<ResourcePoint>(nextResourceId++, ResourceType::Wood, 5, 5, 100));
        resourcePoints.push_back(std::make_shared<ResourcePoint>(nextResourceId++, ResourceType::Metal, 6, 6, 100));
    }

    std::shared_ptr<Unit> getUnitById(int id) {
        for (auto& u : allUnits) if (u->getId() == id) return u;
        return nullptr;
    }
    std::shared_ptr<ResourcePoint> getResourceById(int id) {
        for (auto& r : resourcePoints) if (r->id == id) return r;
        return nullptr;
    }
};

class BuildingManager {
public:
    std::vector<std::shared_ptr<Building>> buildings;
    int nextBuildingId = 1;

    std::shared_ptr<Building> getBuildingById(int id) {
        for (auto& b : buildings) if (b->id == id) return b;
        return nullptr;
    }
};