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
    }
    if (cur == 0) {
      cur = far;
    }

    grt_lss(prev, cur, far);
    loc_min(prev, cur, far);

    prev = cur;
    cur = far;
  }

  if (std::cin.fail()) {
    std::cerr << "Unexpected input";
    return 1;
  }

  try {
    std::cout << grt_lss() << '\n';
    std::cout << loc_min() << '\n';
  } catch (const std::logic_error & e) {
    std::cerr << e.what() << '\n';
    return 2;
  }

  return 0;
}
