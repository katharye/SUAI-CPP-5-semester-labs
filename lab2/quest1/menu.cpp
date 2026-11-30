#include <iostream>
#include <stdexcept>
#include <string>

#include "myexception/myexception.hpp"
#include "routelist.hpp"

static int read_int(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw MyException("Ввод прерван (конец потока)");
    try {
        std::size_t pos = 0;
        int value = std::stoi(line, &pos);
        if (pos != line.size()) throw std::invalid_argument("trailing");
        return value;
    } catch (const std::exception&) {
        throw MyException("Ожидалось целое число, получено: \"" + line + "\"");
    }
}

// Выбор маршрута по номеру. Возвращает id или -1, если пользователь выбрал отмену (0).
static int select_id(const RouteList& list) {
    int num = read_int("Введите номер маршрута (0 - отмена): ");
    if (num == 0) return -1;

    std::size_t count = list.count_by_num(num);
    if (count == 0) throw MyException("Маршрут с номером " + std::to_string(num) + " не найден");
    if (count == 1) return list.first_id_by_num(num);

    std::cout << "Найдено несколько маршрутов с этим номером:" << std::endl;
    list.print_by_num(num);
    int id = read_int("Введите id нужного маршрута (0 - отмена): ");
    if (id == 0) return -1;
    if (!list.contains_id(id) || list.get(id).get_num() != num) {
        throw MyException("Среди маршрутов с номером " + std::to_string(num) + " нет id " +
                          std::to_string(id));
    }
    return id;
}

static void print_menu() {
    std::cout << "\n=== Задание 1: маршруты ===\n"
              << "1. Добавить маршрут\n"
              << "2. Удалить маршрут по номеру\n"
              << "3. Редактировать маршрут по номеру\n"
              << "4. Посмотреть все маршруты\n"
              << "5. Посмотреть маршрут по номеру\n"
              << "6. Выход\n";
}

void quest1_menu() {
    RouteList list;
    bool running = true;

    while (running) {
        try {
            print_menu();
            int choice = read_int("Выберите пункт: ");

            switch (choice) {
                case 1: {
                    ROUTE route;
                    std::cout << "Введите данные маршрута, каждое значение с новой строки:\n"
                              << "  начальный пункт\n  конечный пункт\n  номер маршрута\n";
                    std::cin >> route;
                    list.insert(route);
                    std::cout << "Маршрут добавлен." << std::endl;
                    break;
                }
                case 2: {
                    int id = select_id(list);
                    if (id == -1) {
                        std::cout << "Отмена." << std::endl;
                        break;
                    }
                    list.remove(id);
                    std::cout << "Маршрут удалён." << std::endl;
                    break;
                }
                case 3: {
                    int id = select_id(list);
                    if (id == -1) {
                        std::cout << "Отмена." << std::endl;
                        break;
                    }
                    ROUTE updated;
                    std::cout << "Введите новые данные маршрута, каждое значение с новой строки:\n"
                              << "  начальный пункт\n  конечный пункт\n  номер маршрута\n";
                    std::cin >> updated;
                    list.edit(id, updated);
                    std::cout << "Маршрут изменён." << std::endl;
                    break;
                }
                case 4:
                    list.print();
                    break;
                case 5: {
                    int num = read_int("Введите номер маршрута: ");
                    if (list.count_by_num(num) == 0) {
                        std::cout << "Маршрут с номером " << num << " не найден." << std::endl;
                    } else {
                        list.print_by_num(num);
                    }
                    break;
                }
                case 6:
                    running = false;
                    break;
                default:
                    throw MyException("Нет такого пункта меню: " + std::to_string(choice));
            }
        } catch (const MyException& ex) {
            std::cout << "Ошибка: " << ex.what() << std::endl;
        }
    }
}
