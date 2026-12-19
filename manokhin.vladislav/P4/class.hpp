#ifndef CLASS_HPP
#define CLASS_HPP

#include <cstddef>
namespace manokhin {

}
class String {
public:
  String(const String & rhs):
    size_(rhs.size_), cap_(rhs.cap_), data_(new char[cap_])
  {
    for (size_t i = 0; i < size_; i++) {
      data_[i] = rhs.data_[i];
    }
  }

  String & operator=(const String & rhs) {
    if (this == &rhs) return *this;

    if ( cap_ < rhs.cap_ ) {
      char * temp = new char[rhs.cap_];
      delete [] data_;
      data_ = temp;
    }

    size_ = rhs.size_;
    cap_ = rhs.cap_;

    for (size_t i = 0; i < size_; i++) {
      data_[i] = rhs.data_[i];
    }

    return *this;
  }

  String(String && rhs) noexcept:
    size_(rhs.size_), cap_(rhs.cap_), data_(rhs.data_)
  {
    rhs.data_ = nullptr;
    rhs.cap_ = 0;
    rhs.size_ = 0;
  }

  String & operator=(String && rhs) noexcept {
    if (this == &rhs) return *this;

    delete [] data_;
    data_ = rhs.data_;
    size_ = rhs.size_;
    cap_  = rhs.cap_;

    rhs.data_ = nullptr;
    rhs.size_ = 0;
    rhs.cap_  = 0;
    return *this;
  }

  void add(size_t pos) {
    if ( size_ + 1 > cap_ ) extend()
  }
private:
  size_t size_ = 0;
  size_t cap_ = 0;
  char * data_ = nullptr;
};

#endif
