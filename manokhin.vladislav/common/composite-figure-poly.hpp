#ifndef COMPOSITE_FIGURE_POLY_HPP
#define COMPOSITE_FIGURE_POLY_HPP
#include "composite-figure.hpp"
#include "shape.hpp"

namespace manokhin {
  class CompositeFigurePoly : public Shape {
  public:
    CompositeFigurePoly(CompositeFigure composite);

    Shape * clone() override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double x, double y) override;
    void scale(double k) override;

    CompositeFigure get() const noexcept;
  private:
    CompositeFigure composite;
  };
}

#endif
