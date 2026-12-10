#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace grebenshchikov
{
  using std::size_t;

  struct p_t
  {
    int x, y;
  };

  struct IDraw
  {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  bool operator==(p_t a, p_t b)
  {
    return a.x == b.x && a.y == b.y;
  }

  bool operator!=(p_t a, p_t b)
  {
    return !(a == b);
  }

  template<class T>
  T* extend(const T* a, size_t sz, size_t d)
  {
    if (d > std::numeric_limits<size_t>::max() - sz)
      throw std::length_error("too many elements");

    T* r = new T[sz + d];
    try
    {
      for (size_t i = 0; i < sz; ++i)
        r[i] = a[i];
    }
    catch (...)
    {
      delete[] r;
      throw;
    }
    return r;
  }

  struct Pt : IDraw
  {
    explicit Pt(p_t t) : a{t}
    {}

    p_t begin() const override
    {
      return a;
    }
    p_t next(p_t) const override
    {
      return a;
    }

  private:
    p_t a;
  };

  struct Segment : IDraw
  {
    Segment(p_t start, p_t end) : a{start}, b{end}
    {}

    p_t begin() const override
    {
      return a;
    }

    p_t next(p_t curr) const override
    {
      if (curr == a)
        return b;
      return a;
    }

  private:
    p_t a, b;
  };

  struct Rectangle : IDraw
  {
    Rectangle(p_t a, p_t b) :
      lower_left{std::min(a.x, b.x), std::min(a.y, b.y)},
      upper_right{std::max(a.x, b.x), std::max(a.y, b.y)}
    {}

    p_t begin() const override
    { 
      return lower_left;
    }

    p_t next(p_t curr) const override
    {
      if (curr.x < upper_right.x)
        return {curr.x + 1, curr.y};

      if (curr.y < upper_right.y)
        return {lower_left.x, curr.y + 1};

      return begin();
    }

  private:
    p_t lower_left, upper_right;
  };

  void points(const IDraw* const* shps, size_t count, p_t** pts, size_t& sz)
  {
    p_t* res = nullptr;
    size_t capacity = 0;
    size_t used = 0;

    try
    {
      for (size_t i = 0; i < count; ++i)
      {
        if (shps[i] == nullptr)
          continue;

        const IDraw& shp = *shps[i];
        const p_t first = shp.begin();
        p_t curr = first;

        while (true)
        {
          if (used == capacity)
          {
            size_t extra = capacity;
            if (extra == 0)
              extra = 1;

            p_t* tmp = extend(res, used, extra);
            delete[] res;
            res = tmp;
            capacity += extra;
          }

          res[used++] = curr;
          curr = shp.next(curr);

          if (curr == first)
            break;
        }
      }
    }
    catch (...)
    {
      delete[] res;
      throw;
    }

    *pts = res;
    sz = used;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz)
  {
    const IDraw* shps[] = {&shp};
    points(shps, 1, pts, sz);
  }

  struct frame_t
  {
    p_t aa, bb;
  };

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

  size_t span(int first, int last)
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
      const size_t col = static_cast<long long>(pts[i].x) - fr.aa.x;
      const size_t row = static_cast<long long>(fr.bb.y) - pts[i].y;
      cnv[row * width + col] = '*';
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
    assert(sz == 15);
    assert((dots[1] == p_t{0, 0}));
    assert((dots[2] == p_t{3, 2}));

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