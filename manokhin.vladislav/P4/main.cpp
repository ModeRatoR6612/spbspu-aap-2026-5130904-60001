#include <iostream>

#include "class.hpp"
#include "func.hpp"

namespace manokhin {
  constexpr short SIZE = 6;
}

int main()
{
  const char arr[6] = {'a', 'b', 'c', '_', 'e', 'f'};
  char *const data = static_cast< char * >(malloc(manokhin::SIZE * sizeof(char)));
  for (int i = 0; i < manokhin::SIZE; i++) {
    data[i] = arr[i];
  }
  const manokhin::String str2(6, 6, data);

  manokhin::String str;

  std::cin >> std::noskipws;

  try {
    manokhin::readStr(std::cin, str);
  } catch (const std::bad_alloc &) {
    std::cerr << "Bad alloc";
    return 1;
  }

  if (!std::cin) {
    std::cerr << "Bad input";
    return 1;
  }

  std::cout << manokhin::getIdenticalNumInRow(str.data(), str.size()) << '\n';

  try {
    manokhin::String res = manokhin::getNewStrFromDiffChars(str, str2);
    for (size_t i = 0; i < res.size(); i++) {
      std::cout << res[i];
    }
  } catch (const std::bad_alloc &) {
    std::cerr << "Bad alloc";
    return 1;
  }

  std::cout << '\n';
  return 0;
}
