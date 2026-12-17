#include "pod_point.hpp"

namespace grebenshchikov
{
  // Сравниваем координаты независимо от символа фигуры.
  bool operator==(p_t a, p_t b)
  {
    return a.x == b.x && a.y == b.y;
  }

  bool operator!=(p_t a, p_t b)
  {
    return !(a == b);
  }
}
