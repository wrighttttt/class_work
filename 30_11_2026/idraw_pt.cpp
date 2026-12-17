#include "idraw_pt.hpp"

namespace grebenshchikov
{
  Pt::Pt(p_t t) : a{t}
  {}

  p_t Pt::begin() const
  {
    return a;
  }

  p_t Pt::next(p_t) const
  {
    return a;
  }

  char Pt::glyph() const
  {
    return '*';
  }
}
