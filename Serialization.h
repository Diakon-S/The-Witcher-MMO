#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Memento.h"

class FileValidator {
public:
    static unsigned int calculateXOR(const std::string& data) {
        unsigned int checksum = 0;
        for (char c : data) checksum ^= static_cast<unsigned char>(c);
        return checksum;
    }

    static bool validateSignature(std::ifstream& file) {
        std::string sig;
        std::getline(file, sig);
        return sig == "GAME_SAVE_V1";
    }

    static bool validateVersion(std::ifstream& file) {
        std::string ver;
        std::getline(file, ver);
        return ver == "VERSION:1";
    }

    static bool validateChecksum(std::ifstream& file, unsigned int savedChecksum, const std::string& data) {
        return calculateXOR(data) == savedChecksum;
    }

    static bool validate(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        if (!validateSignature(file)) {
            std::cout << "[Валидация] Неверная сигнатура файла!\n";
            return false;
        }
        if (!validateVersion(file)) {
            std::cout << "[Валидация] Неподдерживаемая версия!\n";
            return false;
        }

        std::string checksumLine;
        if (!std::getline(file, checksumLine) || checksumLine.find("CHECKSUM:") != 0) {
            std::cout << "[Валидация] Отсутствует контрольная сумма!\n";
            return false;
        }
        unsigned int savedChecksum = std::stoul(checksumLine.substr(9));

        std::stringstream ss;
        ss << file.rdbuf();
        std::string data = ss.str();

        if (!validateChecksum(file, savedChecksum, data)) {
            std::cout << "[Валидация] Контрольная сумма не совпадает (Файл поврежден)!\n";
            return false;
        }
        return true;
    }
};

class GameSaver {
public:
    static void save(const GameMemento& memento, const std::string& filename) {
        std::stringstream dataSs;
        dataSs << "TURN:" << memento.progressData.turnCount << "\n";
        dataSs << "NEXT_ID:" << memento.progressData.nextUnitId << "\n";
        dataSs << "NEXT_BLD_ID:" << memento.progressData.nextBuildingId << "\n";
        dataSs << "BASE:" << memento.baseData.health << "," << memento.baseData.maxUnits << ","
            << memento.baseData.maxBuildings << "," << memento.baseData.currentUnitsCount << ","
            << memento.baseData.resourcesGold << "," << memento.baseData.wood << ","
            << memento.baseData.metal << "," << memento.baseData.energy << "\n";

        dataSs << "MAP:" << memento.mapData.width << "," << memento.mapData.height << "\n";
        for (const auto& row : memento.mapData.terrainRows) dataSs << "TR:" << row << "\n";

        for (const auto& u : memento.unitsData) {
            dataSs << "UNIT:" << u.id << "," << u.name << "," << u.type << "," << u.faction << ","
                << u.hp << "," << u.maxHp << "," << u.armor << "," << u.attack << ","
                << u.x << "," << u.y << "," << u.currentAP << "," << u.maxAP << "," << u.symbol << "\n";
        }
        for (const auto& b : memento.buildingsData) {
            dataSs << "BLD:" << b.id << "," << b.type << "," << b.x << "," << b.y << "," << b.symbol << "\n";
        }
        for (const auto& n : memento.neutralObjectsData) {
            dataSs << "NEU:" << n.x << "," << n.y << "," << n.symbol << "\n";
        }

        std::string dataStr = dataSs.str();
        unsigned int checksum = FileValidator::calculateXOR(dataStr);

        std::ofstream out(filename);
        if (!out.is_open()) {
            std::cout << "Не удалось открыть файл для записи!\n";
            return;
        }
        out << "GAME_SAVE_V1\n";
        out << "VERSION:1\n";
        out << "CHECKSUM:" << checksum << "\n";
        out << dataStr;
        out.close();
    }
};

class GameLoader {
public:
    static bool load(GameMemento& memento, const std::string& filename) {
        if (!FileValidator::validate(filename)) return false;

        std::ifstream file(filename);
        std::string line;
        for (int i = 0; i < 3; ++i) std::getline(file, line);

        while (std::getline(file, line)) {
            if (line.find("TURN:") == 0) memento.progressData.turnCount = std::stoi(line.substr(5));
            else if (line.find("NEXT_ID:") == 0) memento.progressData.nextUnitId = std::stoi(line.substr(8));
            else if (line.find("NEXT_BLD_ID:") == 0) memento.progressData.nextBuildingId = std::stoi(line.substr(12));
            else if (line.find("BASE:") == 0) {
                std::stringstream ss(line.substr(5));
                char comma;
                ss >> memento.baseData.health >> comma >> memento.baseData.maxUnits >> comma
                    >> memento.baseData.maxBuildings >> comma >> memento.baseData.currentUnitsCount >> comma
                    >> memento.baseData.resourcesGold >> comma >> memento.baseData.wood >> comma
                    >> memento.baseData.metal >> comma >> memento.baseData.energy;
            }
            else if (line.find("MAP:") == 0) {
                std::stringstream ss(line.substr(4));
                char comma; ss >> memento.mapData.width >> comma >> memento.mapData.height;
            }
            else if (line.find("TR:") == 0) {
                memento.mapData.terrainRows.push_back(line.substr(3));
            }
            else if (line.find("UNIT:") == 0) {
                UnitData u;
                std::stringstream ss(line.substr(5));
                char comma;
                ss >> u.id >> comma;
                std::getline(ss, u.name, ',');
                ss >> u.type >> comma >> u.faction >> comma >> u.hp >> comma >> u.maxHp >> comma
                    >> u.armor >> comma >> u.attack >> comma >> u.x >> comma >> u.y >> comma
                    >> u.currentAP >> comma >> u.maxAP >> comma >> u.symbol;
                memento.unitsData.push_back(u);
            }
            else if (line.find("BLD:") == 0) {
                BuildingData b;
                std::stringstream ss(line.substr(4));
                char comma;
                ss >> b.id >> comma >> b.type >> comma >> b.x >> comma >> b.y >> comma >> b.symbol;
                memento.buildingsData.push_back(b);
            }
            else if (line.find("NEU:") == 0) {
                NeutralObjectData n;
                std::stringstream ss(line.substr(4));
                char comma;
                ss >> n.x >> comma >> n.y >> comma >> n.symbol;
                memento.neutralObjectsData.push_back(n);
            }
        }
        return true;
    }
};