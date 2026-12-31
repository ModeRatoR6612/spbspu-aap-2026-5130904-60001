#include <iostream>
#include <stdexcept>
#include "grt_lss.hpp"
#include "loc_min.hpp"
#include "interface.hpp"

int main()
{
  int prev = 0, cur = 0, far = 0;
  manokhin::LocMin loc_min;
  manokhin::GrtLss grt_lss;
  manokhin::SeqCharacteristics * seq_ch[2] = {&loc_min, &grt_lss};

  while (std::cin >> far && far != 0) {
    if (prev == 0) {
      prev = far;
    }
    if (cur == 0) {
      cur = far;
    }

    for (auto * ch : seq_ch) {
      (*ch)(prev, cur, far);
    }

    prev = cur;
    cur = far;
  }

  if (std::cin.fail()) {
    std::cerr << "Unexpected input";
    return 1;
  }

  try {
    std::cout << (*seq_ch[1])() << '\n';
    std::cout << (*seq_ch[0])() << '\n';
  } catch (const std::logic_error & e) {
    std::cerr << e.what() << '\n';
    return 2;
  }

  return 0;
}
