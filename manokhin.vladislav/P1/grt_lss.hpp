#ifndef GRT_LSS_HPP
#define GRT_LSS_HPP
#include <cstddef>
#include "interface.hpp"

namespace manokhin {
  struct GrtLss: SeqCharacteristics {
    void operator()(int prev, int cur, int far) noexcept override
    {
      if (cur < prev && cur > far) {
        count_++;
      }
    }
    size_t operator()() const noexcept override
    {
      return count_;
    }

  private:
    size_t count_ = 0;
  };
}

#endif
