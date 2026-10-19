#ifndef INSTRUMENTS_H
#define INSTRUMENTS_H

#include <fstream>
#include <string>

class Instrument {
private:
  std::string name;
  float cost;
  int count_in_orchestra;
  std::string owner_name;

public:
  const std::string& get_name() const;
  float get_cost() const;
  int get_count_in_orchestra() const;
  const std::string& get_owner_name() const;

  void set_name(const std::string& name);
  void set_cost(float cost);
  void set_count_in_orchestra(int count_in_orchestra);
  void set_owner_name(const std::string& owner_name);

  virtual void print(std::ostream &os) const = 0;
  virtual void save(std::ostream &os) const = 0;
  virtual void load(std::istream &is) = 0;

protected:
  void print_base(std::ostream &os) const;
  void save_base(std::ostream &os) const;
  void load_base(std::istream &is);

public:
  Instrument();
  Instrument(const Instrument & other);
  Instrument(std::string name, float cost, int count_in_orchestra,
             std::string owner_name);
  virtual ~Instrument();

  friend std::ostream& operator<<(std::ostream &os, const Instrument &instrument);
  friend std::ofstream & operator<<(std::ofstream &ofs, const Instrument &instrument);
  friend std::ifstream & operator>>(std::ifstream &ifs, Instrument &instrument);
};

#endif