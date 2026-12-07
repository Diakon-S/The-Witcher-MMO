#pragma once
#include <string>
#include <vector>

struct UnitData {
    int id;
    std::string name;
    int type;
    int faction;
    int hp, maxHp;
    int armor;
    int attack;
    int x, y;
    int currentAP, maxAP;
    char symbol;
};

struct BuildingData {
    int id;
    int type;
    int x, y;
    char symbol;
};

struct BaseData {
    int health;
    int maxUnits;
    int maxBuildings;
    int currentUnitsCount;
    int resourcesGold;
    int wood;
    int metal;
    int energy;
};

struct MapData {
    int width;
    int height;
    std::vector<std::string> terrainRows;
};

struct NeutralObjectData {
    int x, y;
    char symbol;
};

struct GameProgressData {
    int turnCount;
    int nextUnitId;
    int nextBuildingId;
};

class GameMemento {
public:
    BaseData baseData;
    std::vector<UnitData> unitsData;
    std::vector<BuildingData> buildingsData;
    MapData mapData;
    std::vector<NeutralObjectData> neutralObjectsData;
    GameProgressData progressData;

    int version = 1;
    unsigned int checksum = 0;
};