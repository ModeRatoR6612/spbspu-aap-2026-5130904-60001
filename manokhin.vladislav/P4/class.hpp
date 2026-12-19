#ifndef CLASS_HPP
#define CLASS_HPP
#include <cstdlib>
#include <cstddef>
#include <iosfwd>
#include <new>

namespace manokhin {
  class String {
  public:
    String() = default;

    ~String()
    {
      if (data_ != nullptr) {
        free(data_);
      }
    }

    String(size_t size, size_t cap, char * data):
      size_(size),
      cap_(cap),
      data_(data)
    {}

    String(const String & rhs):
      size_(rhs.size_),
      cap_(rhs.cap_),
      data_(static_cast< char * >(malloc(cap_ * sizeof(char))))
    {
      if (data_ == nullptr) {
        throw std::bad_alloc();
      }

      for (size_t i = 0; i < size_; i++) {
        data_[i] = rhs.data_[i];
      }
    }

    String & operator=(const String & rhs)
    {
      if (this == &rhs) {
        return *this;
      }

      if (cap_ < rhs.cap_) {
        char * const temp = static_cast< char * >(malloc(rhs.cap_ * sizeof(char)));
        if (temp == nullptr) {
          throw std::bad_alloc();
        }
        free(data_);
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
      size_(rhs.size_),
      cap_(rhs.cap_),
      data_(rhs.data_)
    {
      rhs.data_ = nullptr;
      rhs.cap_ = 0;
      rhs.size_ = 0;
    }

    String & operator=(String && rhs) noexcept
    {
      if (this == &rhs) {
        return *this;
      }

      free(data_);
      data_ = rhs.data_;
      size_ = rhs.size_;
      cap_ = rhs.cap_;

      rhs.data_ = nullptr;
      rhs.size_ = 0;
      rhs.cap_ = 0;
      return *this;
    }

    void add(const size_t pos, const size_t size, const char * str)
    {
      char * const temp = static_cast< char * >(malloc((cap_ + size) * sizeof(char)));
      if (temp == nullptr) {
        throw std::bad_alloc();
      }

      for (size_t i = 0; i < pos; i++) {
        temp[i] = data_[i];
      }
      for (size_t i = 0; i < size; i++) {
        temp[i + pos] = str[i];
      }
      for (size_t i = pos; i < size_; i++) {
        temp[i + size] = data_[i];
      }

      free(data_);
      data_ = temp;
      cap_ += size;
      size_ += size;
    }

    void append(const char ch)
    {
      add(size_, 1, &ch);
    }

    String add(const size_t pos, const size_t size, const char * str) const
    {
      char * const new_data = static_cast< char * >(malloc((cap_ + size) * sizeof(char)));
      if (new_data == nullptr) {
        throw std::bad_alloc();
      }

      for (size_t i = 0; i < pos; i++) {
        new_data[i] = data_[i];
      }
      for (size_t i = 0; i < size; i++) {
        new_data[i + pos] = str[i];
      }
      for (size_t i = pos; i < size_; i++) {
        new_data[i + size] = data_[i];
      }

      return String(size_ + size, cap_ + size, new_data);
    }

    void remove(const size_t pos) noexcept
    {
      for (size_t i = pos; i + 1 < size_; i++) {
        data_[i] = data_[i + 1];
      }
      size_--;
    }

    String remove(const size_t pos) const
    {
      String new_str(*this);
      new_str.remove(pos);
      return new_str;
    }

    char get(const size_t pos) const noexcept
    {
      return data_[pos];
    }

    char & operator[](const size_t pos) noexcept
    {
      return data_[pos];
    }

    char * data() const noexcept
    {
      return data_;
    }

    size_t size() const noexcept
    {
      return size_;
    }
    size_t cap() const noexcept
    {
      return cap_;
    }

    std::istream & readStr(std::istream & input, String & str);

  private:
    size_t size_ = 0;
    size_t cap_ = 0;
    char * data_ = nullptr;
  };
}
#endif
