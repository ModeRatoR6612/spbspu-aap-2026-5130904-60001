#include "composite-figure-poly.hpp"
#include "math_oper.hpp"
#include <limits>

namespace manokhin
{
  CompositeFigurePoly::CompositeFigurePoly(CompositeFigure composite):
    composite_(composite)
  {}

  Shape * CompositeFigurePoly::clone()
  {
    return new CompositeFigurePoly(*this);
  }

  double CompositeFigurePoly::getArea() const
  {
    Shape ** const data = composite_.data();
    size_t area = 0;
    for (size_t i = 0; i < composite_.size(); i++)
    {
      area += data[i]->getArea();
    }
    return area;
  }

  rectangle_t CompositeFigurePoly::getFrameRect() const
  {
    Shape ** const data = composite_.data();
    const size_t size = composite_.size();

    double top_y = std::numeric_limits< double >::min();
    double bottom_y = std::numeric_limits< double >::max();
    double left_x = std::numeric_limits< double >::min();
    double right_x = std::numeric_limits< double >::max();

    for (size_t i = 0; i < size; i++)
    {
      rectangle_t const rect = data[i]->getFrameRect();

      const double rect_left_x = rect.pos.x - rect.width / 2;
      const double rect_right_x = rect.pos.x + rect.width / 2;
      const double rect_top_y = rect.pos.y + rect.height / 2;
      const double rect_bottom_y = rect.pos.y - rect.height / 2;

      top_y = max(top_y, rect_top_y);
      bottom_y = min(bottom_y, rect_bottom_y);
      left_x = min(left_x, rect_left_x);
      right_x = max(right_x, rect_right_x);
    }

    const point_t pos = {(right_x + left_x) / 2, (top_y + bottom_y) / 2};
    return rectangle_t{right_x - left_x, top_y - bottom_y, pos};
  }

  void CompositeFigurePoly::move(point_t p)
  {
    Shape ** const data = composite_.data();
    const size_t size = composite_.size();
    for (size_t i = 0; i < size; i++)
    {
      data[i]->move(p);
    }
  }

  void CompositeFigurePoly::move(double x, double y)
  {
    Shape ** const data = composite_.data();
    const size_t size = composite_.size();
    for (size_t i = 0; i < size; i++)
    {
      data[i]->move(x, y);
    }
  }

  void CompositeFigurePoly::scale(double k)
  {
    const size_t size = composite_.size();
    if (size == 0)
    {
      return;
    }

    Shape ** const data = composite_.data();
    const point_t center = getFrameRect().pos;

    for (size_t i = 0; i < size; i++)
    {
      const point_t before = data[i]->getFrameRect().pos;
      data[i]->move(center);
      const point_t after = data[i]->getFrameRect().pos;
      data[i]->scale(k);
      data[i]->move(-k * (after.x - before.x), -k * (after.y - before.y));
    }
  }

  CompositeFigure CompositeFigurePoly::get() const noexcept
  {
    return this->composite_;
  }
}
