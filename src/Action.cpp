#include "Action.h"
#include <numeric>
#include <stdexcept>
#include <cmath>
#include "common.h"

Action::Action(unsigned _n, unsigned _id) {
  is_valid = false;
  if (_n <= 0) {
    throw std::invalid_argument("Invalid n");
  }
  n = _n;

  if (!validateID(_id)) {
    throw std::invalid_argument("Invalid ID");
  }

  id = _id;
  v = convertIDToVector(id);
  if(!validateVector(v)) {
    throw std::invalid_argument("Invalid ID");
  }
  is_valid = true;
}

Action::Action(unsigned _n, const std::vector<unsigned> &_v) {
  is_valid = false;
  if (_n <= 0) {
    throw std::invalid_argument("Invalid n");
  }
  n = _n;

  if (!validateVector(_v)) {
    throw std::invalid_argument("Invalid Vector");
  }
  v = _v;
  id = convertVectorToID(v);
  if(!validateID(id)) {
    throw std::invalid_argument("Invalid Vector");
  }
  is_valid = true;
}

bool Action::validateID(unsigned _id) const {
  return _id >= 0 && _id < C(n+6, 6);
}

bool Action::validateVector(const std::vector<unsigned> &_v) const {
  return std::accumulate(_v.begin(), _v.end(), 0) <= static_cast<int>(n);
}

unsigned Action::convertVectorToID(const std::vector<unsigned> &_v) const {
  unsigned id = 0;
  unsigned N = std::accumulate(_v.begin(), _v.end(), 0);
  
  // Base id;
  unsigned B = C(N+5, 6);
  id += B;

  // Relative id;
  for(int i = 6; i >= 2; i--) {
    for(unsigned k = 0; k < _v[i-1]; k++) {
      id += C(N - k + i - 2, i - 2);
    }
    N -= _v[i-1];
  }
  return id;
}

std::vector<unsigned> Action::convertIDToVector(unsigned _id) const {
  std::vector<unsigned> v(6);

  unsigned N = 0;
  while(id >= C(N+5, 6)) {
    N++;
  }
  N--;

  unsigned R = _id - C(N+5, 6);
  for(int i = 6; i >= 2; i--) {
    int k = 0;
    while(R >= C(N - k + i - 2, i - 2)) {
      R -= C(N - k + i - 2, i - 2);
      k++;
    }
    v[i-1] = k;
    N -= k;
  }
  v[0] = N;

  return v;
}

unsigned Action::getID() const { return id; }

const std::vector<unsigned> &Action::getVector() const { return v; }

bool Action::isValid() const { return is_valid; }