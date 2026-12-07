#include "GameFacade.h"
#include "ConsoleColor.h"
#include <iostream>
#include <string>
#include <fstream>

void waitForEnter() {
    std::cout << "\n(Нажмите Enter для продолжения...)";
    std::cin.get();
}

void runDemoLab5(GameFacade& facade) {
    Color::clearScreen();
    std::cout << "Сценарий 1: Сохранение\n";
    facade.processInput("create unit heroes infantry 5,5");
    facade.processInput("create unit north worker 6,5");
    facade.processInput("move 1 5,6");
    facade.processInput("save game1.sav");
    facade.getMediator()->printUI("Игра сохранена");
    waitForEnter();

    Color::clearScreen();
    std::cout << "Сценарий 2: Загрузка\n";
    facade.processInput("move 1 10,10");
    facade.getMediator()->getStats("units");
    std::cout << "\nЗагружаем сохранение...\n";
    facade.processInput("load game1.sav");
    facade.getMediator()->getStats("units");
    facade.getMediator()->printUI("Игра загружена");
    waitForEnter();

    Color::clearScreen();
    std::cout << "Сценарий 3: Повреждение файла\n";
    std::ofstream badFile("bad.sav");
    badFile << "GAME_SAVE_V1\nVERSION:1\nCHECKSUM:12345\nHACKED_DATA";
    badFile.close();
    facade.processInput("load bad.sav");
    waitForEnter();

    Color::clearScreen();
    std::cout << "Сценарий 4: Сохранение во время игры\n";
    facade.processInput("create unit monsters tank 7,7");
    facade.processInput("save mid.sav");
    facade.processInput("attack 3 1");
    facade.processInput("load mid.sav");
    facade.getMediator()->getStats("units");
    facade.getMediator()->printUI("Состояние восстановлено");
    waitForEnter();
}

void runSandboxMode(GameFacade& facade) {
    std::string lastLog = "";
    std::string line;

    while (true) {
        Color::clearScreen();
        
        if (facade.getMediator()->isGameOver) {
            facade.getMediator()->printUI(lastLog);
            std::cout << "\n#############################################\n";
            std::cout << "               ИГРА ОКОНЧЕНА\n";
            std::cout << "#############################################\n";
            break;
        }

        facade.getMediator()->printUI(lastLog);
        
        std::cout << "\nКоманды:\n";
        std::cout << "  create unit [heroes/north/nilfgaard/monsters/scoiatael] [infantry/scout/tank/worker/medic] [x,y]\n";
        std::cout << "  move [id] [x,y]\n";
        std::cout << "  attack [id] [target_id] (0 = атака Базы)\n";
        std::cout << "  collect [id] [res_id]\n";
        std::cout << "  heal [medic_id] [target_id]\n";
        std::cout << "  build [worker_id] [barracks/powerplant/laboratory/warehouse/hospital] [x,y]\n";
        std::cout << "  stats [units/resources/buildings]\n";
        std::cout << "  end_turn\n";
        std::cout << "  set_logger [console/file/null]\n";
        std::cout << "  set_format [text/json/csv]\n";
        std::cout << "  save [filename]\n";
        std::cout << "  load [filename]\n";
        std::cout << "  exit\n";
        std::cout << "\n> ";

        std::getline(std::cin, line);
        if (line == "exit") break;
        
        if (!line.empty()) {
            lastLog = "Команда: " + line;
            facade.processInput(line);
            
            std::cout << "\nНажмите Enter, чтобы продолжить...";
            std::cin.get(); 
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    Color::setupConsole();

    GameFacade facade;

    Color::clearScreen();
    std::cout << "   The Witcher   \n\n";
    std::cout << "Выберите режим запуска:\n";
    std::cout << "1. Демонстрация\n";
    std::cout << "2. Песочница\n";
    std::cout << "\nВаш выбор: ";

    std::string choice;
    std::getline(std::cin, choice);

    if (choice == "1") {
        runDemoLab5(facade);
    } else {
        runSandboxMode(facade);
    }

    return 0;
}