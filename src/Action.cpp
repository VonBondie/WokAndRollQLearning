#include "Action.h"
#include "IDVectorConverter.h"
#include "IDVectorConverterManager.h"
#include "common.h"
#include <numeric>
#include <stdexcept>

Action::Action(unsigned _n, unsigned _id) {
  if (_n <= 0) {
    is_valid = false;
    throw std::invalid_argument("Invalid n");
  }
  n = _n;

  if (!validateID(_id)) {
    throw std::invalid_argument("Invalid ID");
    is_valid = false;
  }

  id = _id;
  v = convertIDToVector(id);
  is_valid = true;
}

Action::Action(unsigned _n, const std::vector<unsigned> &_v) {
  if (_n <= 0) {
    is_valid = false;
    throw std::invalid_argument("Invalid n");
  }
  n = _n;

  if (!validateVector(_v)) {
    throw std::invalid_argument("Invalid Vector");
    is_valid = false;
  }
  v = _v;
  id = convertVectorToID(v);
  is_valid = true;
}

bool Action::validateID(unsigned _id) const {
  return _id >= 0 && _id < H(6, n);
}

bool Action::validateVector(const std::vector<unsigned> &_v) const {
  return std::accumulate(_v.begin(), _v.end(), 0) <= static_cast<int>(n);
}

unsigned Action::convertVectorToID(const std::vector<unsigned> &_v) const {
  unsigned id = 0;

  int k = 1;

  std::vector<unsigned> v = _v;
  for (unsigned i = 1; i <= _v.size(); i++) {
    while (v[i - 1] > 0) {
      v[i - 1]--;
      unsigned x = i + k - 1;
      id += C(x - 1, k);
      k++;
    }
  }
  return id;
}

std::vector<unsigned> Action::convertIDToVector(unsigned _id) const {
  IDVectorConverterManager &manager = IDVectorConverterManager::getInstance();
  return manager.getConverter(n).convert(_id);
}

unsigned Action::getID() const { return id; }

const std::vector<unsigned> &Action::getVector() const { return v; }

bool Action::isValid() const { return is_valid; }