#ifndef STRINGS_HPP
#define STRINGS_HPP

#include "instrument.hpp"
#include <string>

class Strings : public Instrument {
private:
  std::string manufacturer;
  std::string description;
public:
  const std::string& get_manufacturer() const;
  const std::string& get_description() const;
  void set_manufacturer(const std::string& manufacturer);
  void set_description(const std::string& description);

  void print(std::ostream &os) const override;
  void save(std::ostream &os) const override;
  void load(std::istream &is) override;

  Strings();
  Strings(const Strings & other);
  Strings(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string description, std::string manufacturer);
  ~Strings() override;
};

#endif
