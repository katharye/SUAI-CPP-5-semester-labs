#ifndef WINDS_HPP
#define WINDS_HPP

#include "instrument.hpp"
#include <string>

class Winds : public Instrument {
private:
  std::string manufacturer;
  std::string defect_description;
public:
  const std::string& get_manufacturer() const;
  const std::string& get_defect_description() const;
  void set_manufacturer(const std::string& manufacturer);
  void set_defect_description(const std::string& defect_description);

  void print(std::ostream &os) const override;
  void save(std::ostream &os) const override;
  void load(std::istream &is) override;

  Winds();
  Winds(const Winds & other);
  Winds(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string defect_description, std::string manufacturer);
  ~Winds() override;
};

#endif
