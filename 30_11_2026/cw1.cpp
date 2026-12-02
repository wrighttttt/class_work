#include <cstddef>
#include <cassert>
namespace grebenshchikov
{
  struct p_t
  { 
    int x, y; 
  };

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  bool operator==(p_t a, p_t b)
  {
    return a.x == b.x && a.y == b.y
  }

  bool operator!=(p_t a, p_t b)
  {
    return !(a == b)
  }


  template< class T >
  T* extend(const T* a, size_t sz, size_t d) {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz) 
  {
    p_t first = shp.begin();
    size_t cap_res = 1, 
    p_t* res = new p_t[cap_res];

    res[0] = first;
    size_t sz_res = 1;

    try
    {
      p_t curr = shp.next(first);

      while (curr != first)
      {
        if (sz_res == cap_res)
        {
          p_t* tmp = extend(res, sz_res, cap_res);
          delete[] res;
          res = tmp;
          cap_res *= 2;
        }

        res[sz_res++] = curr;
        curr = shp.next(curr);
      }
    } catch (...)
    {
      delete[] res;
      throw;
    }

    *pts = res;
    sz = sz_res;
  }

  struct Pt: IDraw
  {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
  private:
    p_t a;
  };

  struct Segment: IDraw
  {
    Segment(p_t start, p_t end):
      a{start}, b{end}
    {}

    p_t begin() const override
    {
      return a;
    }

    p_t next(p_t curr) const override
    {
      if (curr == a)
      {
        return b;
      }
      return a;
    }

    private:
      p_t a, b;
  };

  Pt::Pt(p_t t):
  a{t}
  {}
  p_t Pt::begin() const
  {
    return a;
  }
  p_t Pt::next(p_t) const
  {
    return a;
  }


}

int main()
{
  IDraw* shp = new Pt(p_t{1, 2});
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;

  Segment segment(p_t{0, 0}, p_t{3, 2});
  p_t* segment_dots = nullptr;
  size_t segment_size = 0;

  points(segment, &segment_dots, segment_size);

  assert(segment_size == 2);
  assert((segment_dots[0] == p_t{0, 0}));
  assert((segment_dots[1] == p_t{3, 2}));

delete[] segment_dots;
}

