#ifndef LOC_MIN_HPP
#define LOC_MIN_HPP
#include <stdexcept>
#include "interface.hpp"

namespace manokhin {
  struct LocMin: SeqCharacteristics {
    void operator()(int prev, int cur, int far) noexcept override
    {
      has_data_ = true;
      if (cur < prev && cur < far) {
        count_++;
      }
    }
    std::size_t operator()() const override
    {
      if (!has_data_) {
        throw std::logic_error("too short sequence");
      }
      return count_;
    }
  private:
    std::size_t count_ = 0;
    bool has_data_ = false;
  };
}

#endif
