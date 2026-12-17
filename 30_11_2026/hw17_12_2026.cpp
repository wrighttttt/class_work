#include <cassert>
#include <iostream>
#include "paint.hpp"

int main()
{
  using namespace grebenshchikov;

  Pt point({1, 2});
  Segment segment({0, 0}, {3, 2});
  Rectangle rectangle({-5, -1}, {-2, 1});
  const IDraw* shps[] = {&point, &segment, &rectangle};

  p_t* dots = nullptr;
  std::size_t sz = 0;
  char* cnv = nullptr;

  try
  {
    points(point, &dots, sz);
    assert(sz == 1 && (dots[0] == p_t{1, 2}));
    delete[] dots;
    dots = nullptr;

    points(shps, 3, &dots, sz);
    assert(sz == 17);
    assert((dots[1] == p_t{0, 0}));
    assert((dots[2] == p_t{1, 1}));
    assert((dots[3] == p_t{2, 1}));
    assert((dots[4] == p_t{3, 2}));
    assert(dots[0].glyph == '*' && dots[1].glyph == '+' && dots[5].glyph == '#');

    const frame_t fr = frame(dots, sz);
    cnv = canvas(fr);
    draw(fr, cnv, dots, sz);
    out(std::cout, fr, cnv);
  }
  catch (...)
  {
    delete[] cnv;
    delete[] dots;
    return 1;
  }

  delete[] cnv;
  delete[] dots;
  return 0;
}
