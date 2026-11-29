#include "GameFacade.h"
#include "ConsoleColor.h"
#include <iostream>
#include <string>

void waitForEnter() {
    std::cout << "\n(Нажмите Enter для продолжения...)";
    std::cin.get();
}

void runDemoLab4(GameFacade& facade) {
    Color::clearScreen();
    std::cout << "Сценарий 1: Логирование в консоль\n\n";

    std::cout << "> set_logger console\n";
    facade.processInput("set_logger console");
    std::cout << "> set_format text\n";
    facade.processInput("set_format text");

    std::cout << "\n> create unit north worker 4,5\n";
    facade.processInput("create unit north worker 4,5");

    std::cout << "\n> move 1 5,5\n";
    facade.processInput("move 1 5,5");

    facade.getMediator()->printUI("Рабочий создан и перемещен");
    waitForEnter();


    Color::clearScreen();
    std::cout << "Сценарий 2: Логирование в файл (JSON)\n\n";
    std::cout << "> set_logger file game_log.json\n";
    facade.processInput("set_logger file game_log.json");
    std::cout << "> set_format json\n";
    facade.processInput("set_format json");

    std::cout << "\n> build 1 barracks 5,6\n";
    std::cout << "(Логи пишутся в файл game_log.json, в консоль не выводятся)\n";
    facade.processInput("build 1 barracks 5,6");

    std::cout << "\n> collect 1 1\n";
    std::cout << "(Рабочий собирает ресурсы)\n";
    facade.processInput("collect 1 1");

    facade.getMediator()->printUI("Построена казарма, собраны ресурсы");
    waitForEnter();


    Color::clearScreen();
    std::cout << "Сценарий 3: Отключение и включение логирования\n\n";
    std::cout << "> set_logger null\n";
    facade.processInput("set_logger null");

    std::cout << "\n> create unit heroes infantry 6,5\n";
    facade.processInput("create unit heroes infantry 6,5");

    facade.getMediator()->printUI("Создан Геральт (логи отключены)");
    waitForEnter();

    std::cout << "\n> set_logger console\n";
    facade.processInput("set_logger console");
    std::cout << "> stats\n";
    facade.processInput("stats");
    waitForEnter();


    Color::clearScreen();
    std::cout << "Сценарий 4: Переключение форматов на лету (CSV -> Text)\n\n";
    std::cout << "> create unit monsters infantry 7,5\n";
    facade.processInput("create unit monsters infantry 7,5");

    std::cout << "\n> set_format csv\n";
    facade.processInput("set_format csv");

    std::cout << "\n> attack 2 3\n";
    facade.processInput("attack 2 3");

    std::cout << "\nСостояние поля после атаки (формат CSV)\n";
    facade.getMediator()->printUI("Геральт атаковал Упыря");
    waitForEnter();

    std::cout << "\n> set_format text\n";
    facade.processInput("set_format text");

    std::cout << "\n> attack 2 3\n";
    facade.processInput("attack 2 3");

    std::cout << "\nСостояние поля после атаки (формат Text)\n";
    facade.getMediator()->printUI("Геральт атаковал Упыря");
    waitForEnter();

    Color::clearScreen();
    std::cout << "==ДЕМОНСТРАЦИЯ ЗАВЕРШЕНА==\n";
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
    std::cout << "  The Witcher  \n\n";
    std::cout << "Выберите режим запуска:\n";
    std::cout << "1. Демонстрация\n";
    std::cout << "2. Песочница (Свободная игра)\n";
    std::cout << "\nВаш выбор (1 или 2): ";

    std::string choice;
    std::getline(std::cin, choice);

    if (choice == "1") {
        runDemoLab4(facade);
    }
    else {
        runSandboxMode(facade);
    }

    return 0;
}