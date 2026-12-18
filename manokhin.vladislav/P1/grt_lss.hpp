#ifndef GRT_LSS_HPP
#define GRT_LSS_HPP
#include <cstddef>

namespace manokhin {
  struct GrtLss {
    void operator()(int prev, int cur, int far) noexcept
    {
      if (cur < prev && cur > far) {
        count_++;
      }
    }
    size_t operator()() const noexcept
    {
      return count_;
    }

  private:
    size_t count_ = 0;
  };
}

#endif
