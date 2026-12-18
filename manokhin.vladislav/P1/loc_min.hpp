#ifndef LOC_MIN_HPP
#define LOC_MIN_HPP
#include <stdexcept>

namespace manokhin {
  struct LocMin {
    void operator()(int prev, int cur, int far)
    {
      if (prev == 0) {
        throw std::logic_error("too short sequence");
      }
      if (cur < prev && cur < far) {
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
