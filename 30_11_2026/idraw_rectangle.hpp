#ifndef IDRAW_RECTANGLE_HPP
#define IDRAW_RECTANGLE_HPP

#include "idraw.hpp"

namespace grebenshchikov
{
  struct Rectangle : IDraw
  {
    Rectangle(p_t a, p_t b);
    p_t begin() const override;
    p_t next(p_t curr) const override;
    char glyph() const override;

  private:
    p_t lower_left, upper_right;
  };
}

#endif
