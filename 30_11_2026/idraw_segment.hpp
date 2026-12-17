#ifndef IDRAW_SEGMENT_HPP
#define IDRAW_SEGMENT_HPP

#include "idraw.hpp"

namespace grebenshchikov
{
  struct Segment : IDraw
  {
    Segment(p_t start, p_t end);
    p_t begin() const override;
    p_t next(p_t curr) const override;
    char glyph() const override;

  private:
    p_t a, b;
  };
}

#endif
