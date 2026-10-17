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
    os << "STRINGS"<< " " << this->description << ";" << this->manufacturer << " ";
    save_base(os);
  }

  void Strings::load(std::istream &is) {
    is.ignore();
    std::getline(is, this->description,';');
    is >> this->manufacturer;
    load_base(is);
  }

  Strings::Strings() : Instrument(), description("None"), manufacturer("None") {
    std::cout << "Strings: конструктор по умолчанию вызван\n";
  }
  Strings::Strings(const Strings & other): Instrument(other), description(other.description), manufacturer(other.manufacturer) {
    std::cout << "Strings: конструктор копирования вызван\n";
  }
  Strings::Strings(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string description, std::string manufacturer): Instrument(name, cost, count_in_orchestra, owner_name), manufacturer(manufacturer), description(description) {
    std::cout << "Strings: конструктор с параметрами вызван\n";
  }

  Strings::~Strings() {
    std::cout << "Strings: деструктор вызван\n";
  }