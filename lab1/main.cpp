#include "keeper.hpp"
#include "instruments/drums.hpp"
#include "instruments/strings.hpp"
#include "instruments/winds.hpp"
#include "myexception/myexception.hpp"
#include <iostream>
#include <limits>

void clearInputBuffer() {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void clearScreen() {
  for (int i = 0; i < 50; ++i) {
    std::cout << "\n";
  }
}

void waitForEnter() {
  std::cout << "\nНажмите Enter для продолжения...";
  clearInputBuffer();
}

void addInstrument(Keeper& keeper) {
  clearScreen();
  std::cout << "--- Добавление инструмента ---\n";
  std::cout << "Выберите тип инструмента:\n";
  std::cout << "1. Ударные (Drums)\n";
  std::cout << "2. Струнные (Strings)\n";
  std::cout << "3. Духовые (Winds)\n";
  std::cout << "Ваш выбор: ";

  int choice;
  std::cin >> choice;
  if (std::cin.fail()) {
    std::cin.clear();
    clearInputBuffer();
    std::cout << "Ошибка: введите число!\n";
    waitForEnter();
    return;
  }
  clearInputBuffer();

  std::string name, owner_name;
  float cost;
  int count_in_orchestra;

  std::cout << "Название: ";
  std::getline(std::cin, name);

  std::cout << "Стоимость: ";
  std::cin >> cost;
  if (std::cin.fail()) {
    std::cin.clear();
    clearInputBuffer();
    std::cout << "Ошибка: введите число!\n";
    waitForEnter();
    return;
  }
  clearInputBuffer();

  std::cout << "Количество в оркестре: ";
  std::cin >> count_in_orchestra;
  if (std::cin.fail()) {
    std::cin.clear();
    clearInputBuffer();
    std::cout << "Ошибка: введите число!\n";
    waitForEnter();
    return;
  }
  clearInputBuffer();

  std::cout << "ФИО владельца: ";
  std::getline(std::cin, owner_name);

  try {
    switch (choice) {
      case 1: {
        std::string type;
        std::cout << "Тип ударных: ";
        std::getline(std::cin, type);
        Drums* drums = new Drums(name, cost, count_in_orchestra, owner_name, type);
        keeper + drums;
        break;
      }
      case 2: {
        std::string description, manufacturer;
        std::cout << "Описание: ";
        std::getline(std::cin, description);
        std::cout << "Производитель: ";
        std::getline(std::cin, manufacturer);
        Strings* strings = new Strings(name, cost, count_in_orchestra, owner_name, description, manufacturer);
        keeper + strings;
        break;
      }
      case 3: {
        std::string defect_description, manufacturer;
        std::cout << "Описание дефектов: ";
        std::getline(std::cin, defect_description);
        std::cout << "Производитель: ";
        std::getline(std::cin, manufacturer);
        Winds* winds = new Winds(name, cost, count_in_orchestra, owner_name, defect_description, manufacturer);
        keeper + winds;
        break;
      }
      default:
        std::cout << "Некорректный выбор!\n";
        waitForEnter();
        return;
    }
    std::cout << "Инструмент успешно добавлен!\n";
    waitForEnter();
  } catch (const MyException& e) {
    std::cout << "Ошибка: " << e.what() << "\n";
    waitForEnter();
  }
}

void editInstrument(Keeper& keeper) {
  clearScreen();
  std::cout << "--- Редактирование инструмента ---\n";

  if (keeper.get_size() == 0) {
    std::cout << "Контейнер пуст! Сначала добавьте инструменты.\n";
    waitForEnter();
    return;
  }

  keeper.print();

  std::cout << "Введите номер инструмента для редактирования: ";
  int index;
  std::cin >> index;
  if (std::cin.fail()) {
    std::cin.clear();
    clearInputBuffer();
    std::cout << "Ошибка: введите число!\n";
    waitForEnter();
    return;
  }
  clearInputBuffer();

  try {
    Instrument* instrument = keeper.get_instrument(index - 1);

    std::string name, owner_name;
    float cost;
    int count_in_orchestra;

    std::cout << "Новое название: ";
    std::getline(std::cin, name);

    std::cout << "Новая стоимость: ";
    std::cin >> cost;
    if (std::cin.fail()) {
      std::cin.clear();
      clearInputBuffer();
      std::cout << "Ошибка: введите число!\n";
      waitForEnter();
      return;
    }
    clearInputBuffer();

    std::cout << "Новое количество в оркестре: ";
    std::cin >> count_in_orchestra;
    if (std::cin.fail()) {
      std::cin.clear();
      clearInputBuffer();
      std::cout << "Ошибка: введите число!\n";
      waitForEnter();
      return;
    }
    clearInputBuffer();

    std::cout << "Новый ФИО владельца: ";
    std::getline(std::cin, owner_name);

    instrument->set_name(name);
    instrument->set_cost(cost);
    instrument->set_count_in_orchestra(count_in_orchestra);
    instrument->set_owner_name(owner_name);

    Drums* drums = dynamic_cast<Drums*>(instrument);
    if (drums) {
      std::string type;
      std::cout << "Новый тип ударных: ";
      std::getline(std::cin, type);
      drums->set_type(type);
    }

    Strings* strings = dynamic_cast<Strings*>(instrument);
    if (strings) {
      std::string description, manufacturer;
      std::cout << "Новое описание: ";
      std::getline(std::cin, description);
      std::cout << "Новый производитель: ";
      std::getline(std::cin, manufacturer);
      strings->set_description(description);
      strings->set_manufacturer(manufacturer);
    }

    Winds* winds = dynamic_cast<Winds*>(instrument);
    if (winds) {
      std::string defect_description, manufacturer;
      std::cout << "Новое описание дефектов: ";
      std::getline(std::cin, defect_description);
      std::cout << "Новый производитель: ";
      std::getline(std::cin, manufacturer);
      winds->set_defect_description(defect_description);
      winds->set_manufacturer(manufacturer);
    }

    std::cout << "Инструмент успешно отредактирован!\n";
    waitForEnter();
  } catch (const MyException& e) {
    std::cout << "Ошибка: " << e.what() << "\n";
    waitForEnter();
  }
}

void deleteInstrument(Keeper& keeper) {
  clearScreen();
  std::cout << "--- Удаление инструмента ---\n";

  if (keeper.get_size() == 0) {
    std::cout << "Контейнер пуст! Нечего удалять.\n";
    waitForEnter();
    return;
  }

  keeper.print();

  std::cout << "Введите номер инструмента для удаления: ";
  int index;
  std::cin >> index;
  if (std::cin.fail()) {
    std::cin.clear();
    clearInputBuffer();
    std::cout << "Ошибка: введите число!\n";
    waitForEnter();
    return;
  }
  clearInputBuffer();

  try {
    keeper - (index - 1);
    std::cout << "Инструмент успешно удален!\n";
    waitForEnter();
  } catch (const MyException& e) {
    std::cout << "Ошибка: " << e.what() << "\n";
    waitForEnter();
  }
}

int main() {
  Keeper* keeper = nullptr;
  int choice;

  while (true) {
    clearScreen();
    std::cout << "\n===== Меню =====\n";
    std::cout << "1. Создать контейнер\n";
    std::cout << "2. Импорт контейнера из файла\n";
    std::cout << "3. Экспорт контейнера в файл\n";
    std::cout << "4. Удалить контейнер\n";
    std::cout << "5. Добавить инструмент в контейнер\n";
    std::cout << "6. Редактировать инструмент в контейнере\n";
    std::cout << "7. Удалить инструмент из контейнера\n";
    std::cout << "8. Вывести все инструменты\n";
    std::cout << "0. Выход\n";
    std::cout << "Ваш выбор: ";

    std::cin >> choice;
    if (std::cin.fail()) {
      std::cin.clear();
      clearInputBuffer();
      std::cout << "Ошибка: введите число!\n";
      waitForEnter();
      continue;
    }
    clearInputBuffer();

    try {
      switch (choice) {
        case 1:
          if (keeper != nullptr) {
            std::cout << "Контейнер уже существует!\n";
            waitForEnter();
          } else {
            keeper = new Keeper();
            std::cout << "Контейнер создан!\n";
            waitForEnter();
          }
          break;

        case 2: {
          if (keeper == nullptr) {
            keeper = new Keeper();
          }
          std::string filename;
          std::cout << "Введите имя файла для импорта: ";
          std::getline(std::cin, filename);
          try {
            keeper->load(filename);
            std::cout << "Контейнер загружен из файла!\n";
          } catch (const MyException& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
          }
          waitForEnter();
          break;
        }

        case 3: {
          if (keeper == nullptr) {
            std::cout << "Контейнер не существует!\n";
            waitForEnter();
          } else if (keeper->get_size() == 0) {
            std::cout << "Контейнер пуст! Нечего сохранять.\n";
            waitForEnter();
          } else {
            std::string filename;
            std::cout << "Введите имя файла для экспорта: ";
            std::getline(std::cin, filename);
            try {
              keeper->save(filename);
              std::cout << "Контейнер сохранен в файл!\n";
            } catch (const MyException& e) {
              std::cout << "Ошибка: " << e.what() << "\n";
            }
            waitForEnter();
          }
          break;
        }

        case 4:
          if (keeper == nullptr) {
            std::cout << "Контейнер не существует!\n";
            waitForEnter();
          } else {
            delete keeper;
            keeper = nullptr;
            std::cout << "Контейнер удален!\n";
            waitForEnter();
          }
          break;

        case 5:
          if (keeper == nullptr) {
            std::cout << "Сначала создайте контейнер!\n";
            waitForEnter();
          } else {
            addInstrument(*keeper);
          }
          break;

        case 6:
          if (keeper == nullptr) {
            std::cout << "Контейнер не существует!\n";
            waitForEnter();
          } else {
            editInstrument(*keeper);
          }
          break;

        case 7:
          if (keeper == nullptr) {
            std::cout << "Контейнер не существует!\n";
            waitForEnter();
          } else {
            deleteInstrument(*keeper);
          }
          break;

        case 8:
          if (keeper == nullptr) {
            std::cout << "Контейнер не существует!\n";
            waitForEnter();
          } else {
            clearScreen();
            keeper->print();
            waitForEnter();
          }
          break;

        case 0:
          if (keeper != nullptr) {
            delete keeper;
          }
          std::cout << "Выход из программы.\n";
          return 0;

        default:
          std::cout << "Некорректный выбор!\n";
          waitForEnter();
          break;
      }
    } catch (const MyException& e) {
      std::cout << "Исключение: " << e.what() << "\n";
    } catch (...) {
      std::cout << "Неизвестная ошибка!\n";
    }
  }

  return 0;
}
