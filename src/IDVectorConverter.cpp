#include "IDVectorConverter.h"
#include "common.h"
#include <stdexcept>

IDVectorConverter::IDVectorConverter(unsigned _n) {
  if (_n <= 0) {
  initialized = false;
  throw std::invalid_argument("Invalid n");
  }
  n = _n;
  initialize(n);
}

bool IDVectorConverter::initialize(unsigned _n) {
  if (_n <= 0) {
  initialized = false;
  return false;
  }
  n = _n;
  convert_table.resize(H(6, n));

  for (unsigned i = 0; i < H(6, n); i++) {
    unsigned remaining = i;
    convert_table[i].resize(6, 0);
    for (int k = n; k >= 1; k--) {
      unsigned x = 6 + k - 1;
      while (remaining < C(x - 1, k)) {
        x--;
      }
      remaining -= C(x - 1, k);
      unsigned c = x - k + 1;
      convert_table[i][c - 1]++;
    }
  }

  initialized = true;
  return true;
}

std::vector<unsigned> IDVectorConverter::convert(unsigned _id) const {
  if (!initialized || _id >= convert_table.size()) {
  throw std::out_of_range("Invalid ID");
  }
  return convert_table[_id];
}
