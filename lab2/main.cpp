#include <iostream>
#include <string>

#include "myexception/myexception.hpp"

void quest1_menu();
void quest2_menu();

int main() {
    bool running = true;
    while (running) {
        std::cout << "\n=== Лабораторная 2 ===\n"
                  << "1. Задание 1 (маршруты)\n"
                  << "2. Задание 2 (файловые и строковые потоки)\n"
                  << "3. Выход\n"
                  << "Выберите пункт: ";
        std::string line;
        if (!std::getline(std::cin, line)) break;

        try {
            if (line == "1") quest1_menu();
            else if (line == "2") quest2_menu();
            else if (line == "3") running = false;
            else throw MyException("Нет такого пункта меню: \"" + line + "\"");
        } catch (const MyException& ex) {
            std::cout << "Ошибка: " << ex.what() << std::endl;
        }
    }
    return 0;
}
