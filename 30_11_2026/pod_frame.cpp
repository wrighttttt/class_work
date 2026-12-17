#include "pod_frame.hpp"
#include <algorithm>
#include <limits>
#include <ostream>
#include <stdexcept>

namespace grebenshchikov
{
  frame_t frame(const p_t* pts, size_t sz)
  {
    if (sz == 0)
      throw std::invalid_argument("empty frame");

    frame_t fr{pts[0], pts[0]};

    for (size_t i = 1; i < sz; ++i)
    {
      fr.aa.x = std::min(fr.aa.x, pts[i].x);
      fr.aa.y = std::min(fr.aa.y, pts[i].y);
      fr.bb.x = std::max(fr.bb.x, pts[i].x);
      fr.bb.y = std::max(fr.bb.y, pts[i].y);
    }

    return fr;
  }

  static size_t span(int first, int last)
  {
    const long long n = static_cast<long long>(last) - first + 1;
    if (n <= 0 || static_cast<unsigned long long>(n) > std::numeric_limits<size_t>::max())
      throw std::length_error("invalid frame size");

    return static_cast<size_t>(n);
  }

  size_t cols(frame_t fr)
  {
    return span(fr.aa.x, fr.bb.x);
  }

  size_t rows(frame_t fr)
  {
    return span(fr.aa.y, fr.bb.y);
  }

  char* canvas(frame_t fr)
  {
    const size_t width = cols(fr);
    const size_t height = rows(fr);

    if (height > std::numeric_limits<size_t>::max() / width)
      throw std::length_error("canvas too large");

    return new char[width * height];
  }

  void draw(frame_t fr, char* cnv, const p_t* pts, size_t sz)
  {
    const size_t width = cols(fr);
    std::fill_n(cnv, width * rows(fr), ' ');

    for (size_t i = 0; i < sz; ++i)
    {
      if (pts[i].x < fr.aa.x || pts[i].x > fr.bb.x || pts[i].y < fr.aa.y || pts[i].y > fr.bb.y)
        throw std::out_of_range("point outside frame");

      const size_t col = static_cast<long long>(pts[i].x) - fr.aa.x;
      const size_t row = static_cast<long long>(fr.bb.y) - pts[i].y;
      cnv[row * width + col] = pts[i].glyph;
    }
  }

  void out(std::ostream& os, frame_t fr, const char* cnv)
  {
    const size_t width = cols(fr);
    const size_t height = rows(fr);

    for (size_t row = 0; row < height; ++row)
    {
      for (size_t col = 0; col < width; ++col)
        os << cnv[row * width + col];

      os << '\n';
    }
  }
}
