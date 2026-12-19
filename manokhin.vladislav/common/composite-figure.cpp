#include "composite-figure.hpp"

namespace manokhin
{
  CompositeFigure::CompositeFigure():
    size_(0),
    data_(nullptr)
  {}

  CompositeFigure::CompositeFigure(const size_t size, Shape **data):
    size_(size),
    data_(data)
  {}

  CompositeFigure::~CompositeFigure()
  {
    for (size_t i = 0; i < size_; i++)
    {
      delete data_[i];
    }
    delete[] data_;
  }

  void CompositeFigure::clear()
  {
    for (size_t i = 0; i < size_; i++)
    {
      delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
  }

  CompositeFigure::CompositeFigure(const CompositeFigure &rhs)
  {
    data_ = new Shape *[rhs.size_];
    size_ = 0;
    try
    {
      for (size_t i = 0; i < rhs.size_; i++)
      {
        data_[size_++] = rhs.data_[i]->clone();
      }
    }
    catch (const std::bad_alloc &)
    {
      clear();
      throw;
    }
  }

  CompositeFigure &CompositeFigure::operator=(const CompositeFigure &rhs)
  {
    if (this != &rhs)
    {
      CompositeFigure temp(rhs);
      std::swap(data_, temp.data_);
      std::swap(size_, temp.size_);
      return *this;
    }

    return *this;
  }

  CompositeFigure::CompositeFigure(CompositeFigure &&rhs) noexcept:
    size_(rhs.size_),
    data_(rhs.data_)
  {
    rhs.size_ = 0;
    rhs.data_ = nullptr;
  }

  CompositeFigure &CompositeFigure::operator=(CompositeFigure &&rhs) noexcept
  {
    if (this == &rhs)
    {
      return *this;
    }

    CompositeFigure temp(std::move(rhs));
    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
    return *this;
  }

  void CompositeFigure::add(Shape *shp, const size_t pos)
  {
    const size_t new_size = size_ + 1;
    Shape ** const temp = new Shape *[new_size];
    size_t p = 0;
    for (size_t i = 0; i < size_ + 1; i++)
    {
      if (i == pos)
      {
        temp[i] = shp;
        continue;
      }
      temp[i] = data_[p++];
    }
    delete[] data_;
    data_ = temp;
    size_ = new_size;
  }

  void CompositeFigure::add(CompositeFigure const &rhs, const size_t pos)
  {
    const size_t new_size = rhs.size() + size_;
    Shape **const temp = new Shape *[new_size];
    size_t p = 0;

    for (size_t i = 0; i < pos; i++)
    {
      temp[p++] = data_[i];
    }

    size_t j = 0;
    try
    {
      for (; j < rhs.size(); j++)
      {
        temp[p++] = rhs.data_[j]->clone();
      }
    }
    catch (...)
    {
      for (size_t i = pos; i < j + pos; i++)
      {
        delete temp[i];
      }
      delete[] temp;
      throw;
    }

    for (size_t i = pos; i < size_; i++)
    {
      temp[p++] = data_[i];
    }

    delete[] data_;
    data_ = temp;
    size_ = new_size;
  }

  void CompositeFigure::add(CompositeFigure &&rhs, const size_t pos)
  {
    if (this == &rhs)
    {
      return;
    }

    const size_t new_size = rhs.size() + size_;
    Shape **const temp = new Shape *[new_size];
    size_t p = 0;

    for (size_t i = 0; i < pos; i++)
    {
      temp[p++] = data_[i];
    }
    for (size_t i = 0; i < rhs.size(); i++)
    {
      temp[p++] = rhs.data_[i];
    }
    for (size_t i = pos; i < size_; i++)
    {
      temp[p++] = data_[i];
    }

    delete[] rhs.data_;
    rhs.data_ = nullptr;
    rhs.size_ = 0;

    delete[] data_;
    data_ = temp;
    size_ = new_size;
  }

  CompositeFigure CompositeFigure::add(Shape *shp, const size_t pos) const
  {
    CompositeFigure temp{*this};
    temp.add(shp, pos);
    return temp;
  }

  CompositeFigure CompositeFigure::add(CompositeFigure const &rhs, const size_t pos) const
  {
    CompositeFigure temp{*this};
    temp.add(rhs, pos);
    return temp;
  }

  CompositeFigure CompositeFigure::add(CompositeFigure &&rhs, const size_t pos) const
  {
    if (this == &rhs)
    {
      return *this;
    }
    CompositeFigure temp{*this};
    temp.add(std::move(rhs), pos);
    return temp;
  }

  void CompositeFigure::preappend(Shape *shp)
  {
    this->add(shp, 0);
  }
  void CompositeFigure::preappend(CompositeFigure const &rhs)
  {
    this->add(rhs, 0);
  }
  void CompositeFigure::preappend(CompositeFigure &&rhs)
  {
    this->add(std::move(rhs), 0);
  }
  CompositeFigure CompositeFigure::preappend(Shape *shp) const
  {
    return this->add(shp, 0);
  }
  CompositeFigure CompositeFigure::preappend(CompositeFigure const &rhs) const
  {
    return this->add(rhs, 0);
  }
  CompositeFigure CompositeFigure::preappend(CompositeFigure &&rhs) const
  {
    return this->add(std::move(rhs), 0);
  }

  void CompositeFigure::append(Shape *shp)
  {
    this->add(shp, size_);
  }
  void CompositeFigure::append(CompositeFigure const &rhs)
  {
    this->add(rhs, size_);
  }
  void CompositeFigure::append(CompositeFigure &&rhs)
  {
    this->add(std::move(rhs), size_);
  }
  CompositeFigure CompositeFigure::append(Shape *shp) const
  {
    return this->add(shp, size_);
  }
  CompositeFigure CompositeFigure::append(CompositeFigure const &rhs) const
  {
    return this->add(rhs, size_);
  }
  CompositeFigure CompositeFigure::append(CompositeFigure &&rhs) const
  {
    return this->add(std::move(rhs), size_);
  }

  size_t CompositeFigure::checkDublicates(const Shape *shp) const
  {
    for (size_t i = 0; i < size_; i++)
    {
      if (data_[i] == shp)
      {
        return 1;
      }
    }
    return 0;
  }

  CompositeFigure CompositeFigure::checkDublicates(CompositeFigure rhs, size_t &res) const
  {
    res = 0;
    for (size_t j = rhs.size_ - 1; j > 0; --j)
    {
      if (checkDublicates(rhs.data_[j]) == 1)
      {
        rhs.remove(j);
        res++;
      }
    }
    return rhs;
  }

  size_t CompositeFigure::checkDublicates(CompositeFigure &&rhs) const
  {
    size_t res = 0;
    for (size_t j = rhs.size_ - 1; j > 0; --j)
    {
      if (checkDublicates(rhs.data_[j]) == 1)
      {
        rhs.remove(j);
        res++;
      }
    }
    return res;
  }

  void CompositeFigure::merge(Shape *shp, size_t &res, const size_t pos)
  {
    res = checkDublicates(shp);
    if (res == 1)
    {
      return;
    }
    this->add(shp, pos);
  }
  void CompositeFigure::merge(CompositeFigure const &rhs, size_t &res, const size_t pos)
  {
    CompositeFigure temp = checkDublicates(rhs, res);
    this->add(std::move(temp), pos);
  }
  void CompositeFigure::merge(CompositeFigure &&rhs, size_t &res, const size_t pos)
  {
    if (this == &rhs)
    {
      res = size_;
      return;
    }
    res = checkDublicates(std::move(rhs));
    this->add(std::move(rhs), pos);
  }
  CompositeFigure CompositeFigure::merge(Shape *shp, size_t &res, const size_t pos) const
  {
    CompositeFigure temp{*this};
    temp.merge(shp, res, pos);
    return temp;
  }
  CompositeFigure CompositeFigure::merge(CompositeFigure const &rhs, size_t &res, const size_t pos) const
  {
    CompositeFigure temp{*this};
    temp.merge(rhs, res, pos);
    return temp;
  }
  CompositeFigure CompositeFigure::merge(CompositeFigure &&rhs, size_t &res, const size_t pos) const
  {
    if (this == &rhs)
    {
      res = size_;
      return *this;
    }
    CompositeFigure temp{*this};
    temp.merge(std::move(rhs), res, pos);
    return temp;
  }

  void CompositeFigure::merge()
  {
    for (size_t i = size_; i > 1; i--)
    {
      for (size_t j = 0; j < i; j++)
      {
        if (data_[i] == data_[j])
        {
          this->remove(i);
        }
      }
    }
  }

  CompositeFigure CompositeFigure::merge() const
  {
    CompositeFigure temp{*this};
    temp.merge();
    return temp;
  }

  void CompositeFigure::premerge(Shape *shp, size_t &res)
  {
    merge(shp, res, 0);
  }
  void CompositeFigure::premerge(CompositeFigure const &rhs, size_t &res)
  {
    merge(rhs, res, 0);
  }
  void CompositeFigure::premerge(CompositeFigure &&rhs, size_t &res)
  {
    merge(std::move(rhs), res, 0);
  }
  void CompositeFigure::premerge()
  {
    merge();
  }
  CompositeFigure CompositeFigure::premerge(Shape *shp, size_t &res) const
  {
    return this->merge(shp, res, 0);
  }
  CompositeFigure CompositeFigure::premerge(CompositeFigure const &rhs, size_t &res) const
  {
    return this->merge(rhs, res, 0);
  }
  CompositeFigure CompositeFigure::premerge(CompositeFigure &&rhs, size_t &res) const
  {
    return this->merge(std::move(rhs), res, 0);
  }
  CompositeFigure CompositeFigure::premerge() const
  {
    return this->merge();
  }

  void CompositeFigure::mergeAt(Shape *shp, size_t &res)
  {
    merge(shp, res, size_);
  }
  void CompositeFigure::mergeAt(CompositeFigure const &rhs, size_t &res)
  {
    merge(rhs, res, size_);
  }
  void CompositeFigure::mergeAt(CompositeFigure &&rhs, size_t &res)
  {
    merge(std::move(rhs), res, size_);
  }
  void CompositeFigure::mergeAt()
  {
    merge();
  }
  CompositeFigure CompositeFigure::mergeAt(Shape *shp, size_t &res) const
  {
    return this->merge(shp, res, size_);
  }
  CompositeFigure CompositeFigure::mergeAt(CompositeFigure const &rhs, size_t &res) const
  {
    return this->merge(rhs, res, size_);
  }
  CompositeFigure CompositeFigure::mergeAt(CompositeFigure &&rhs, size_t &res) const
  {
    return this->merge(std::move(rhs), res, size_);
  }
  CompositeFigure CompositeFigure::mergeAt() const
  {
    return this->merge();
  }

  Shape &CompositeFigure::at(const size_t pos)
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Out of range");
    }

    return *data_[pos];
  }

  Shape const &CompositeFigure::at(const size_t pos) const
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Out of range");
    }

    return *data_[pos];
  }

  Shape &CompositeFigure::get(const size_t pos) noexcept
  {
    return *data_[pos];
  }

  Shape const &CompositeFigure::get(const size_t pos) const noexcept
  {
    return *data_[pos];
  }

  Shape &CompositeFigure::last()
  {
    return at(size_ - 1);
  }

  Shape const &CompositeFigure::last() const
  {
    return at(size_ - 1);
  }

  Shape &CompositeFigure::first()
  {
    return at(0);
  }

  Shape const &CompositeFigure::first() const
  {
    return at(0);
  }

  void CompositeFigure::remove(const size_t pos) noexcept
  {
    delete data_[pos];
    for (size_t i = pos + 1; i < size_; i++)
    {
      data_[i - 1] = data_[i];
    }
    size_--;
  }

  void CompositeFigure::dropFirst() noexcept
  {
    remove(0);
  }

  void CompositeFigure::dropLast() noexcept
  {
    remove(size_ - 1);
  }

  size_t CompositeFigure::size() const noexcept
  {
    return size_;
  }

  Shape **CompositeFigure::data() const noexcept
  {
    return data_;
  }

  bool CompositeFigure::empty() const noexcept
  {
    return size_ == 0;
  }
}
