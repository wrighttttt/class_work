#ifndef POD_FRAME_HPP
#define POD_FRAME_HPP

#include <cstddef>
#include <iosfwd>
#include "pod_point.hpp"

namespace grebenshchikov
{
  using std::size_t;

  struct frame_t
  {
    p_t aa, bb;
  };

  frame_t frame(const p_t* pts, size_t sz);
  size_t cols(frame_t fr);
  size_t rows(frame_t fr);
  char* canvas(frame_t fr);
  void draw(frame_t fr, char* cnv, const p_t* pts, size_t sz);
  void out(std::ostream& os, frame_t fr, const char* cnv);
}

#endif
