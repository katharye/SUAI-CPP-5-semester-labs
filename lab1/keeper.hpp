#ifndef KEEPER_HPP
#define KEEPER_HPP

#include "instruments/instrument.hpp"
#include <fstream>

class Keeper {
private:
  Instrument** instruments;
  int size;

public:
  Keeper();
  Keeper(const Keeper& other);
  ~Keeper();

  void save(const std::string& filename) const;
  void load(const std::string& filename);
  void print() const;

  Keeper& operator=(const Keeper& other);
  Keeper& operator+(Instrument* instrument);
  Keeper& operator-(int index);
};

#endif
