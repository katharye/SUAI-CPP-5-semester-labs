#include "drums.hpp"
#include "instrument.hpp"
#include <iostream>

  const std::string& Drums::get_type() const {
    return this->type;
  }
  void Drums::set_type(const std::string& type) {
    this->type = type;
  }

  void Drums::print(std::ostream &os) const {
    print_base(os);
    os << "Type: " << this->type << "\n";
    os << "--- --- ---\n";
  }
  void Drums::save(std::ostream &os) const {
    os << "DRUMS\n";
    os << this->type << "\n";
    save_base(os);
  }

  void Drums::load(std::istream &is) {
    std::getline(is, this->type);
    load_base(is);
  }

  Drums::Drums() : Instrument(), type("None") {
    std::cout << "Drums: конструктор по умолчанию вызван\n";
  }
  Drums::Drums(const Drums & other): Instrument(other), type(other.type) {
    std::cout << "Drums: конструктор копирования вызван\n";
  }
  Drums::Drums(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string type): Instrument(name, cost, count_in_orchestra, owner_name), type(type) {
    std::cout << "Drums: конструктор с параметрами вызван\n";
  }

  Drums::~Drums() {
    std::cout << "Drums: деструктор вызван\n";
  }
