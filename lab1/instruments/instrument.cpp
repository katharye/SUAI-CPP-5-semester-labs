#include "instrument.hpp"
#include "../myexception/myexception.hpp"
#include <iostream>
#include <ostream>

const std::string& Instrument::get_name() const { return this->name; }
float Instrument::get_cost() const { return this->cost; }
int Instrument::get_count_in_orchestra() const {
  return this->count_in_orchestra;
}
const std::string& Instrument::get_owner_name() const {
  return this->owner_name;
}

void Instrument::set_name(const std::string& name) { this->name = name; }
void Instrument::set_cost(float cost) {
  if (cost < 0) {
    throw MyException("Цена не может быть отрицательной!");
  }
  this->cost = cost;
}
void Instrument::set_count_in_orchestra(int count_in_orchestra) {
  if (count_in_orchestra <= 0) {
    throw MyException(
        "Количество инструментов в оркестре не может быть меньше нуля!");
  }
  this->count_in_orchestra = count_in_orchestra;
}
void Instrument::set_owner_name(const std::string& owner_name) {
  this->owner_name = owner_name;
}

void Instrument::print_base(std::ostream &os) const {
  os << "--- --- ---\n";
  os << this->name << "\n";
  os << "--- --- ---" << "\n";
  os << "Cost: " << this->cost << "\n";
  os << "Count in orchestra: " << this->count_in_orchestra << "\n";
  os << "Owner name: " << this->owner_name << "\n";
  os << "--- --- ---\n";
}

void Instrument::save_base(std::ostream &os) const {
  os << this->name << " " << this->cost << " " << this->count_in_orchestra << " " << this->owner_name << "\n";
}

void Instrument::load_base(std::istream &is) {
  is >> this->name >> this->cost >> this->count_in_orchestra >> this->owner_name;
}

Instrument::Instrument()
    : name("None"), cost(0.0), count_in_orchestra(1), owner_name("None") {
  std::cout << "Instrument: конструктор по умолчанию вызван\n";
}

Instrument::Instrument(const Instrument &other)
    : Instrument(other.name, other.cost, other.count_in_orchestra,
                             other.owner_name) {
  std::cout << "Instrument: конструктор копирования вызван\n";
}

Instrument::Instrument(std::string name, float cost, int count_in_orchestra,
                       std::string owner_name)
    : name(name), cost(cost), count_in_orchestra(count_in_orchestra),
      owner_name(owner_name) {
  std::cout << "Instrument: конструктор с параметрами вызван\n";
}

Instrument::~Instrument() {
  std::cout << "Instrument: деструктор вызван\n";
}


std::ostream& operator<<(std::ostream &os, const Instrument &instrument) {
    instrument.print(os);
    return os;
  }
std::ofstream & operator<<(std::ofstream &ofs, const Instrument &instrument) {
    instrument.save(ofs);
    return ofs;
  }
std::ifstream & operator>>(std::ifstream &ifs, Instrument &instrument) {
    instrument.load(ifs);
    return ifs;
  }