#include <algorithm>
#include <cstdlib>
#include "idraw_segment.hpp"

namespace
{
  using distance_t = unsigned long long;

  distance_t distance(int a, int b)
  {
    return std::abs(static_cast<long long>(b) - a);
  }

  int coordinate(int a, int b, distance_t step, distance_t length)
  {
    // Добавляем половину делителя для округления до ближайшей клетки.
    const long long offset = (distance(a, b) * step + length / 2) / length;
    return static_cast<int>(a < b ? a + offset : a - offset);
  }
}

namespace grebenshchikov
{
  Segment::Segment(p_t start, p_t end) : a{start}, b{end}
  {}

  p_t Segment::begin() const
  {
    return a;
  }

  p_t Segment::next(p_t curr) const
  {
    if (curr == b)
      return a;

    // По длинной оси каждый шаг сдвигает точку на одну клетку.
    const distance_t length = std::max(distance(a.x, b.x), distance(a.y, b.y));
    const distance_t step = std::max(distance(a.x, curr.x), distance(a.y, curr.y)) + 1;
    return {coordinate(a.x, b.x, step, length), coordinate(a.y, b.y, step, length)};
  }

  char Segment::glyph() const
  {
    return '+';
  }
}
