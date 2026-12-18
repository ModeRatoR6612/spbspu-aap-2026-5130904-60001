#ifndef LOC_MIN_HPP
#define LOC_MIN_HPP
#include <stdexcept>

namespace manokhin {
  struct LocMin {
    void operator()(int prev, int cur, int far)
    {
      has_data_ = true;
      if (cur < prev && cur < far) {
        count_++;
      }
    }
    size_t operator()() const
    {
      if (!has_data_) {
        throw std::logic_error("too short sequence");
      }
      return count_;
    }

  private:
    size_t count_ = 0;
    bool has_data_ = false;
  };
}

#endif
