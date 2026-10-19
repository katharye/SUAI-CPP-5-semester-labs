#ifndef DRUMS_HPP
#define DRUMS_HPP

#include "instrument.hpp"
#include <string>

class Drums : public Instrument {
private:
  std::string type;
public:
  const std::string& get_type() const;
  void set_type(const std::string& type);

  void print(std::ostream &os) const override;
  void save(std::ostream &os) const override;
  void load(std::istream &is) override;

  Drums();
  Drums(const Drums & other);
  Drums(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string type);
  ~Drums() override;
};

#endif
