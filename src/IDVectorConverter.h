#pragma once
#include "common.h"
#include <vector>

class IDVectorConverter {
public:
  IDVectorConverter() = default;
  IDVectorConverter(unsigned _n);
  std::vector<unsigned> convert(unsigned _id) const;
  bool initialize(unsigned _n);

private:
  unsigned n;
  bool initialized;

  std::vector<std::vector<unsigned>> convert_table;
};