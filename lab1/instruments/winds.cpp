#include "winds.hpp"
#include "instrument.hpp"
#include <iostream>
#include <string>

  const std::string& Winds::get_manufacturer() const {
    return manufacturer;
  }
  const std::string& Winds::get_defect_description() const {
    return defect_description;
  }
  void Winds::set_manufacturer(const std::string& manufacturer) {
    this->manufacturer = manufacturer;
  }
  void Winds::set_defect_description(const std::string& defect_description) {
    this->defect_description = defect_description;
  }

  void Winds::print(std::ostream &os) const {
    print_base(os);
    os << "Manufacturer: " << this->manufacturer << "\n";
    os << "Defect description: " << this->defect_description << "\n";
    os << "--- --- ---\n";
  }
  void Winds::save(std::ostream &os) const {
    os << "WINDS"<< " " << this->defect_description << ";" << this->manufacturer << " ";
    save_base(os);
  }

  void Winds::load(std::istream &is) {
    is.ignore();
    std::getline(is, this->defect_description,';');
    is >> this->manufacturer;
    load_base(is);
  }

  Winds::Winds() : Instrument(), defect_description("None"), manufacturer("None") {
    std::cout << "Winds: конструктор по умолчанию вызван\n";
  }
  Winds::Winds(const Winds & other): Instrument(other), defect_description(other.defect_description), manufacturer(other.manufacturer) {
    std::cout << "Winds: конструктор копирования вызван\n";
  }
  Winds::Winds(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string defect_description, std::string manufacturer): Instrument(name, cost, count_in_orchestra, owner_name), manufacturer(manufacturer), defect_description(defect_description) {
    std::cout << "Winds: конструктор с параметрами вызван\n";
  }

  Winds::~Winds() {
    std::cout << "Winds: деструктор вызван\n";
  }