#include "strings.hpp"
#include "instrument.hpp"
#include <iostream>
#include <string>

  const std::string& Strings::get_manufacturer() const {
    return manufacturer;
  }
  const std::string& Strings::get_description() const {
    return description;
  }
  void Strings::set_manufacturer(const std::string& manufacturer) {
    this->manufacturer = manufacturer;
  }
  void Strings::set_description(const std::string& description) {
    this->description = description;
  }

  void Strings::print(std::ostream &os) const {
    print_base(os);
    os << "Manufacturer: " << this->manufacturer << "\n";
    os << "Description: " << this->description << "\n";
    os << "--- --- ---\n";
  }
  void Strings::save(std::ostream &os) const {
    os << "STRINGS\n";
    save_base(os);
    os << this->manufacturer << "\n";
    os << this->description << "\n";
  }

  void Strings::load(std::istream &is) {
    load_base(is);
    std::getline(is, this->manufacturer);
    std::getline(is, this->description);
  }

  Strings::Strings() : Instrument(), manufacturer("None"), description("None") {
    std::cout << "Strings: конструктор по умолчанию вызван\n";
  }
  Strings::Strings(const Strings & other): Instrument(other), manufacturer(other.manufacturer), description(other.description) {
    std::cout << "Strings: конструктор копирования вызван\n";
  }
  Strings::Strings(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string description, std::string manufacturer): Instrument(name, cost, count_in_orchestra, owner_name), manufacturer(manufacturer), description(description) {
    std::cout << "Strings: конструктор с параметрами вызван\n";
  }

  Strings::~Strings() {
    std::cout << "Strings: деструктор вызван\n";
  }
