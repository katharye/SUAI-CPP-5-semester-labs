#include "keeper.hpp"
#include "instruments/drums.hpp"
#include "instruments/strings.hpp"
#include "instruments/winds.hpp"
#include "myexception/myexception.hpp"
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

Keeper::Keeper() : instruments(nullptr), size(0) {
  std::cout << "Keeper: конструктор по умолчанию вызван\n";
}

Keeper::Keeper(const Keeper& other) : instruments(nullptr), size(other.size) {
  std::cout << "Keeper: конструктор копирования вызван\n";
  if (size > 0) {
    instruments = new Instrument*[size];
    for (int i = 0; i < size; ++i) {
      Drums* drums = dynamic_cast<Drums*>(other.instruments[i]);
      if (drums) {
        instruments[i] = new Drums(*drums);
        continue;
      }
      Strings* strings = dynamic_cast<Strings*>(other.instruments[i]);
      if (strings) {
        instruments[i] = new Strings(*strings);
        continue;
      }
      Winds* winds = dynamic_cast<Winds*>(other.instruments[i]);
      if (winds) {
        instruments[i] = new Winds(*winds);
        continue;
      }
    }
  }
}

Keeper::~Keeper() {
  std::cout << "Keeper: деструктор вызван\n";
  if (instruments != nullptr) {
    for (int i = 0; i < size; ++i) {
      delete instruments[i];
    }
    delete[] instruments;
  }
}

void Keeper::save(const std::string& filename) const {
  std::ofstream ofs(filename);
  if (!ofs.is_open()) {
    throw MyException("Не удалось открыть файл для записи: " + filename);
  }
  ofs << size << "\n";
  for (int i = 0; i < size; ++i) {
    instruments[i]->save(ofs);
  }
  ofs.close();
}

void Keeper::load(const std::string& filename) {
  std::ifstream ifs(filename);
  if (!ifs.is_open()) {
    throw MyException("Не удалось открыть файл для чтения: " + filename);
  }

  int new_size = 0;
  ifs >> new_size;
  if (ifs.fail() || new_size < 0) {
    throw MyException("Некорректный формат файла");
  }
  ifs.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  // Читаем во временный массив: старые данные заменяем только при успехе.
  Instrument** new_instruments = nullptr;
  int loaded = 0;
  try {
    if (new_size > 0) {
      new_instruments = new Instrument*[new_size];
      for (; loaded < new_size; ++loaded) {
        std::string type;
        std::getline(ifs, type);
        if (!type.empty() && type.back() == '\r') {
          type.pop_back();
        }

        Instrument* item = nullptr;
        if (type == "DRUMS") {
          item = new Drums();
        } else if (type == "STRINGS") {
          item = new Strings();
        } else if (type == "WINDS") {
          item = new Winds();
        } else {
          throw MyException("Неизвестный тип инструмента: " + type);
        }

        try {
          item->load(ifs);
          if (ifs.fail()) {
            throw MyException("Ошибка чтения данных инструмента");
          }
        } catch (...) {
          delete item;
          throw;
        }
        new_instruments[loaded] = item;
      }
    }
  } catch (...) {
    for (int i = 0; i < loaded; ++i) {
      delete new_instruments[i];
    }
    delete[] new_instruments;
    throw;
  }

  if (instruments != nullptr) {
    for (int i = 0; i < size; ++i) {
      delete instruments[i];
    }
    delete[] instruments;
  }
  instruments = new_instruments;
  size = new_size;
}

void Keeper::print() const {
  if (size == 0) {
    std::cout << "Контейнер пуст\n";
    return;
  }
  for (int i = 0; i < size; ++i) {
    std::cout << "Инструмент #" << i + 1 << ":\n";
    instruments[i]->print(std::cout);
  }
}

Instrument* Keeper::get_instrument(int index) const {
  if (index < 0 || index >= size) {
    throw MyException("Некорректный индекс");
  }
  return instruments[index];
}

int Keeper::get_size() const {
  return size;
}

Keeper& Keeper::operator=(const Keeper& other) {
  std::cout << "Keeper: оператор присваивания вызван\n";
  if (this == &other) {
    return *this;
  }

  if (instruments != nullptr) {
    for (int i = 0; i < size; ++i) {
      delete instruments[i];
    }
    delete[] instruments;
    instruments = nullptr;
  }

  size = other.size;
  if (size > 0) {
    instruments = new Instrument*[size];
    for (int i = 0; i < size; ++i) {
      Drums* drums = dynamic_cast<Drums*>(other.instruments[i]);
      if (drums) {
        instruments[i] = new Drums(*drums);
        continue;
      }
      Strings* strings = dynamic_cast<Strings*>(other.instruments[i]);
      if (strings) {
        instruments[i] = new Strings(*strings);
        continue;
      }
      Winds* winds = dynamic_cast<Winds*>(other.instruments[i]);
      if (winds) {
        instruments[i] = new Winds(*winds);
        continue;
      }
    }
  }

  return *this;
}

Keeper& Keeper::operator+(Instrument* instrument) {
  std::cout << "Keeper: оператор + вызван\n";
  Instrument** new_instruments = new Instrument*[size + 1];
  for (int i = 0; i < size; ++i) {
    new_instruments[i] = instruments[i];
  }
  new_instruments[size] = instrument;
  if (instruments != nullptr) {
    delete[] instruments;
  }
  instruments = new_instruments;
  size++;
  return *this;
}

Keeper& Keeper::operator-(int index) {
  std::cout << "Keeper: оператор - вызван\n";
  if (index < 0 || index >= size) {
    throw MyException("Некорректный индекс для удаления");
  }

  delete instruments[index];
  Instrument** new_instruments = size > 1 ? new Instrument*[size - 1] : nullptr;
  for (int i = 0, j = 0; i < size; ++i) {
    if (i != index) {
      new_instruments[j++] = instruments[i];
    }
  }
  delete[] instruments;
  instruments = new_instruments;
  size--;
  return *this;
}
