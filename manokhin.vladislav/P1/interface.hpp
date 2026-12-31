#ifndef INTERFACE_HPP
#define INTERFACE_HPP
#include <cstddef>

namespace manokhin {
  struct SeqCharacteristics {
    virtual ~SeqCharacteristics() = default;
    virtual size_t operator()() const = 0;
    virtual void operator()(int, int, int) = 0;
  };
}

#endif
