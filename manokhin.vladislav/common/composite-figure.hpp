#ifndef COMPOSITE_FIGURE
#define COMPOSITE_FIGURE
#include "base-types.hpp"
#include "geo_figures.hpp"

namespace manokhin {
  class CompositeFigure {
  public:
    CompositeFigure();
    CompositeFigure(const size_t, Shape **);

    ~CompositeFigure();

    void clear();

    CompositeFigure(const CompositeFigure & );
    CompositeFigure & operator=(const CompositeFigure & );

    CompositeFigure(CompositeFigure && ) noexcept;
    CompositeFigure & operator=(CompositeFigure && ) noexcept;

    void add(Shape *, const size_t);
    void add(CompositeFigure const &, const size_t);
    void add(CompositeFigure &&, const size_t);
    CompositeFigure add(Shape *, const size_t) const;
    CompositeFigure add(CompositeFigure const &, const size_t) const;
    CompositeFigure add(CompositeFigure &&, const size_t) const;

    void preappend(Shape *);
    void preappend(CompositeFigure const &);
    void preappend(CompositeFigure &&);
    CompositeFigure preappend(Shape *) const;
    CompositeFigure preappend(CompositeFigure const &) const;
    CompositeFigure preappend(CompositeFigure &&) const;

    void append(Shape *);
    void append(CompositeFigure const &);
    void append(CompositeFigure &&);
    CompositeFigure append(Shape *) const;
    CompositeFigure append(CompositeFigure const &) const;
    CompositeFigure append(CompositeFigure &&) const;

    size_t checkDublicates(const Shape * shp) const;
    CompositeFigure checkDublicates(const CompositeFigure rhs, size_t & res) const;
    size_t checkDublicates(CompositeFigure && rhs) const;

    void merge(Shape *, size_t & res, const size_t pos);
    void merge(CompositeFigure const &, size_t & res, const size_t pos);
    void merge(CompositeFigure &&, size_t & res, const size_t pos);
    void merge();
    CompositeFigure merge(Shape *, size_t & res, const size_t pos) const;
    CompositeFigure merge(CompositeFigure const &, size_t & res, const size_t pos) const;
    CompositeFigure merge(CompositeFigure &&, size_t & res, const size_t pos) const;
    CompositeFigure merge() const;

    void premerge(Shape *, size_t & res);
    void premerge(CompositeFigure const &, size_t & res);
    void premerge(CompositeFigure &&, size_t & res);
    void premerge();
    CompositeFigure premerge(Shape *, size_t & res) const;
    CompositeFigure premerge(CompositeFigure const &, size_t & res) const;
    CompositeFigure premerge(CompositeFigure &&, size_t & res) const;
    CompositeFigure premerge() const;

    void mergeAt(Shape *, size_t & res);
    void mergeAt(CompositeFigure const &, size_t & res);
    void mergeAt(CompositeFigure &&, size_t & res);
    void mergeAt();
    CompositeFigure mergeAt(Shape *, size_t & res) const;
    CompositeFigure mergeAt(CompositeFigure const &, size_t & res) const;
    CompositeFigure mergeAt(CompositeFigure &&, size_t & res) const;
    CompositeFigure mergeAt() const;

    Shape & at(const size_t);
    Shape const & at(const size_t) const;
    Shape & get(const size_t) noexcept;
    Shape const & get(const size_t) const noexcept;

    Shape & last();
    Shape const & last() const;
    Shape & first();
    Shape const & first() const;

    void remove(const size_t) noexcept;

    void dropFirst() noexcept;
    void dropLast() noexcept;

    size_t size() const noexcept;
    Shape ** data() const noexcept;

    bool empty() const noexcept;

  private:
    size_t size_;
    Shape ** data_;
  };
}

#endif
