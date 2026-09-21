#include "strings.hpp"
#include "instrument.hpp"
#include <iostream>
#include <string>

  const std::string& Strins::get_brand_name() const {
    return brand_name;
  }
  const std::string& Strins::get_description() const {
    return description;
  }
  void Strins::set_brand_name(const std::string& brand_name) {
    this->brand_name = brand_name;
  }
  void Strins::set_description(const std::string& description) {
    this->description = description;
  }

  void Strins::print(std::ostream &os) const {
    Instrument::print(os);
    os << "Brand name: " << this->brand_name << "\n";
    os << "Description: " << this->description << "\n";
    os << "--- --- ---\n";
  }
  void Strins::save(std::ostream &os) const {
    os << "STRINGS"<< " " << this->description << ";" << this->brand_name << " ";
    Instrument::save(os);
  }

  void Strins::load(std::istream &is) {
    std::getline(is, this->description,';');
    is >> this->brand_name;
    Instrument::load(is);
  }

  Strins::Strins() : Instrument(), description("None"), brand_name("None") {}
  Strins::Strins(const Strins & other): Instrument(other), description(other.description), brand_name(other.brand_name) {}
  Strins::Strins(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string description, std::string brand_name): Instrument(name, cost, count_in_orchestra, owner_name), brand_name(brand_name), description(description) {}