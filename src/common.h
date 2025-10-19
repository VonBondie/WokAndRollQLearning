#pragma once

inline unsigned C(unsigned n, unsigned r) {
  if (r > n) {
  return 0;
  }
  if (r == 0 || r == n) {
  return 1;
  }

  unsigned ans = 1;
  for (unsigned i = 0; i < r; i++) {
  ans *= n - i;
  }
  for (unsigned i = 0; i < r; i++) {
  ans /= i + 1;
  }
  return ans;
}

inline unsigned H(int n, int r) { return C(n + r - 1, r); }
