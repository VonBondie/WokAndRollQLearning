#pragma once
#include <map>
#include <vector>

// 前方宣言
class IDVectorConverter;

class Action {
public:
  Action(unsigned _n, unsigned _id);
  Action(unsigned _n, const std::vector<unsigned> &_v);
  bool isValid() const;
  unsigned getID() const;
  const std::vector<unsigned> &getVector() const;

private:
  unsigned n;
  unsigned id;
  std::vector<unsigned> v;
  bool is_valid;
  bool validateID(unsigned _id) const;
  bool validateVector(const std::vector<unsigned> &_v) const;
  std::vector<unsigned> convertIDToVector(unsigned _id) const;
  unsigned convertVectorToID(const std::vector<unsigned> &_v) const;
};