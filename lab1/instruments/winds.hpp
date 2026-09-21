#include "instrument.hpp"
#include <string>

class Strins : public Instrument {
private:
  std::string brand_name;
  std::string defect_description;
public:
  const std::string& get_brand_name() const;
  const std::string& get_defect_description() const;
  void set_brand_name(const std::string& brand_name);
  void set_defect_description(const std::string& defect_description);
  

  void print(std::ostream &os) const override;
  void save(std::ostream &os) const override;
  void load(std::istream &is) override;

  Strins();
  Strins(const Strins & other);
  Strins(std::string name, float cost, int count_in_orchestra,
             std::string owner_name, std::string defect_description, std::string brand_name);
  ~Strins() override = default;

};