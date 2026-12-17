#include "idraw.hpp"
#include <limits>
#include <stdexcept>

namespace grebenshchikov
{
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

  void clear(IDraw** shps, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      delete shps[i];
      shps[i] = nullptr;
    }
  }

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
        const char symbol = shp.glyph();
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

          res[used++] = {curr.x, curr.y, symbol};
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
}
