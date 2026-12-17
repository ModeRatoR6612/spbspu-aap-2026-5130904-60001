#include "composite-figure-poly.hpp"

namespace  manokhin {
  Shape * CompositeFigurePoly::clone() {
    return new CompositeFigurePoly(*this);
  }

  double CompositeFigurePoly::getArea() const {
    Shape ** data = composite.data();
    size_t area = 0;
    for (size_t i = 0; i < composite.size(); i++) {
      area += data[i]->getArea();
    }
    return area;
  }


}
