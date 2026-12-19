#ifndef FUNC_HPP
#define FUNC_HPP
#include "class.hpp"
#include <iostream>

namespace manokhin {
  constexpr int COEFFICIENT = 2;
  using isSepPs = bool (*)(char);

  bool isSep(char const ch)
  {
    return ch == ' ' || ch == '\t';
  }

  void remove(const size_t size, String *&arr)
  {
    for (size_t i = 0; i < size; ++i) {
      arr[i].~String();
    }
    free(arr);
  }

  char *extendStr(const char *str, size_t &size, const int k = COEFFICIENT)
  {
    char *const new_str = static_cast< char * >(malloc((size * k) * sizeof(char)));
    if (new_str == nullptr) {
      std::cerr << "Bad alloc";
      throw std::bad_alloc();
    }

    for (size_t i = 0; i < size; ++i) {
      new_str[i] = str[i];
    }

    size *= k;
    return new_str;
  }

  String *extendArr(String *arr, size_t &cap, const int k = COEFFICIENT)
  {
    const size_t size = cap;
    if (cap == 0) {
      cap = 1;
    }

    String *const new_arr = static_cast< String * >(malloc((cap * k) * sizeof(String)));
    if (new_arr == nullptr) {
      throw std::bad_alloc();
    }

    for (size_t i = 0; i < size; ++i) {
      new (&new_arr[i]) String(std::move(arr[i]));
    }

    cap *= k;
    return new_arr;
  }

  std::istream &readStr(std::istream &input, size_t &size, char *&str, size_t &cap)
  {
    char ch = ' ';

    while (input >> ch && ch != '\n') {
      if (size >= cap) {
        char *const new_str = extendStr(str, cap);
        free(str);
        str = new_str;
      }

      str[size++] = ch;
    }
    return input;
  }

  std::istream &readStr(std::istream &input, String *&arr, size_t &size, size_t &cap, const isSepPs is_sep)
  {
    char ch = 0;
    bool first_word = true ? cap == size : false;

    while (input >> ch && ch != '\n') {
      if (is_sep(ch) || first_word) {
        if (size >= cap) {
          String *const new_arr = extendArr(arr, cap);
          remove(size, arr);
          arr = new_arr;
        }

        new (&arr[size++]) String();

        if (first_word) {
          arr[size - 1].append(ch);
          first_word = false;
        }
      } else {
        arr[size - 1].append(ch);
      }
    }

    return input;
  }

  int getIdenticalNumInRow(const char *str, const size_t size) noexcept
  {
    for (size_t i = 1; i < size; ++i) {
      if (str[i] == str[i - 1]) {
        return 1;
      }
    }
    return 0;
  }

  char *getNewStrFromDiffChars(
      const char *str, const size_t size, const char *str2, const size_t size2, char *res, size_t &p) noexcept
  {
    bool is_found = false;
    for (size_t i = 0; i < size; ++i) {
      is_found = false;
      for (size_t j = 0; j < size2; ++j) {
        if (str[i] == str2[j]) {
          is_found = true;
          break;
        }
      }
      if (!is_found) {
        res[p++] = str[i];
      }
    }
    for (size_t i = 0; i < size2; ++i) {
      is_found = false;
      for (size_t j = 0; j < size; ++j) {
        if (str2[i] == str[j]) {
          is_found = true;
          break;
        }
      }
      if (!is_found) {
        res[p++] = str2[i];
      }
    }
    return res;
  }

  String getNewStrFromDiffChars(const String &str1, const String &str2)
  {
    char *buf = static_cast< char * >(malloc((str1.size() + str2.size()) * sizeof(char)));
    if (buf == nullptr) {
      throw std::bad_alloc();
    }
    size_t p = 0;
    buf = getNewStrFromDiffChars(str1.data(), str1.size(), str2.data(), str2.size(), buf, p);
    return String(p, p, buf);
  }
}
#endif
