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
    Instrument::print(os);
    os << "Type: " << this->type << "\n";
    os << "--- --- ---\n";
  }
  void Drums::save(std::ostream &os) const {
    os << "DRUMS" << " " << this->type;
    Instrument::save(os);
  }

  void Drums::load(std::istream &is) {
    is >> this->type;
    Instrument::load(is);
  }

  Drums::Drums() : Instrument(), type("None") {}
  Drums::Drums(const Drums & other): Instrument(other), type(other.type) {}
  Drums::Drums(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string type): Instrument(name, cost, count_in_orchestra, owner_name), type(type) {}