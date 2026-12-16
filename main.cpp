#include "Commands/Dispatcher.hpp"
#include "Database.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    Database db;
    std::string line;

    std::cout << "MiniDB. Type HELP for commands, EXIT to quit.\n";

    while (true) {
        std::cout << "> "; //получение команды

        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line.empty()) {
            continue;
        }

        try { //выполнение команды
            if (!commands::dispatch(db, line)) {  //вызывает базу данных и введеную команду
                break;
            }
        }
        catch (const std::exception& error) { //обработку ошибок, если неправильная форма
            std::cerr << "Error: " << error.what() << "\n";
        }
    }

    return 0;
}