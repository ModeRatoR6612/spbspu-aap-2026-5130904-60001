#include <iostream>
#include "grt_lss.hpp"
#include "loc_min.hpp"

int main()
{
  int prev = 0, cur = 0, far = 0;
  manokhin::LocMin loc_min;
  manokhin::GrtLss grt_lss;

  while (std::cin >> far && far != 0) {
    if (prev == 0) {
      prev = far;
      continue;
    }
    if (cur == 0) {
      cur = far;
      continue;
    }

    grt_lss(prev, cur, far);

    try {
      loc_min(prev, cur, far);
    } catch (...) {
      std::cout << grt_lss() << '\n';
      std::cerr << "Too short sequence";
      return 2;
    }

    prev = cur;
    cur = far;
  }

  if (std::cin.fail()) {
    std::cerr << "Unexpected input";
    return 1;
  }

  std::cout << grt_lss() << '\n';
  std::cout << loc_min() << '\n';

  return 0;
}
