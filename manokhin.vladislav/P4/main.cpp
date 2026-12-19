#include <iostream>

#include "class.hpp"
#include "func.hpp"

namespace manokhin {
  constexpr short SIZE_OF_SAMPLE = 6;
}

int main()
{
  const char chars[6] = {'a', 'b', 'c', '_', 'e', 'f'};
  char *const data = static_cast< char * >(malloc(manokhin::SIZE_OF_SAMPLE * sizeof(char)));
  for (int i = 0; i < manokhin::SIZE_OF_SAMPLE; i++) {
    data[i] = chars[i];
  }
  const manokhin::String str2(6, 6, data);

  std::cin >> std::noskipws;

  size_t size = 0;
  size_t cap = 0;
  manokhin::String *arr = nullptr;

  try {
    manokhin::readStr(std::cin, arr, size, cap, manokhin::isSep);
  } catch (const std::bad_alloc &) {
    manokhin::remove(size, arr);
    std::cerr << "Bad alloc";
    return 1;
  }

  if (!std::cin) {
    manokhin::remove(size, arr);
    std::cerr << "Bad input";
    return 1;
  }

  for (size_t i = 0; i < size; ++i) {
    std::cout << manokhin::getIdenticalNumInRow(arr[i].data(), arr[i].size()) << '\n';
  }

  for (size_t i = 0; i < size; ++i) {
    try {
      manokhin::String res = manokhin::getNewStrFromDiffChars(arr[i], str2);
      for (size_t j = 0; j < res.size(); j++) {
        std::cout << res[j];
      }
      std::cout << '\n';
    } catch (const std::bad_alloc &) {
      manokhin::remove(size, arr);
      std::cerr << "Bad alloc";
      return 1;
    }
  }

  manokhin::remove(size, arr);
  return 0;
}
