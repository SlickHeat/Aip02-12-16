#include <iostream>
#include <cassert>
#include <cstddef>
#include <stdexcept>

namespace tretyakov
{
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

  bool operator!=(p_t a, p_t b)
  {
    return a.x == b.x && a.y == b.y;
  }
  bool operator==(p_t a, p_t b)
  {
    return !(a == b);
  }

  template< class T > // Шаблон
  T* extend(const T* a, size_t sz, size_t d)
  {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i)
    {
      try
      {
        r[i] = a[i];
      }
      catch(const std::exception& e)
      {
        delete [] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz)
  {
    const p_t first = shp.begin();
    size_t cap_res = 1; // Ёмкость
    size_t sz_res = 0; // Заполнено
    p_t* res = new p_t[cap_res];
    res[sz_res++] = first;
    p_t curr = shp.next(first);
    while (curr != first)
    {
      if (sz_res == cap_res)
      {
        try
        {
          p_t* tmp = extend(res, sz_res, sz_res);
          delete [] res;
          res = tmp;
          cap_res *= 2;
        }
        catch (const std::exception& e)
        {
          delete [] res;
          throw;
        }
      }
      res[sz_res++] = first;
      curr = shp.next(first);
    }
    sz = sz_res;
    *pts = res;
  }

  struct Pt: IDraw
  {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
  private:
    p_t a;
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

  struct Seg: IDraw
  {
    Seg(p_t a, p_t b);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    p_t a_;
    p_t b_;
  };

  Seg::Seg(p_t a, p_t b):
    a_{a},
    b_{b}
  {}

  p_t Seg::begin() const
  {
    return a_;
  }

  p_t Seg::next(p_t curr) const
  {
    if (curr == a_)
    {
      return b_;
    }
  }
}

int main()
{
  tretyakov::p_t point = {1, 2};
  tretyakov::p_t exp_a = {0, 0}, exp_b = {5, 5};
  tretyakov::IDraw* shp = new tretyakov::Pt(point);
  tretyakov::IDraw* shp2 = new tretyakov::Seg(exp_a, exp_b);
  tretyakov::p_t* dots = nullptr;
  tretyakov::p_t* dots2[2] = {nullptr, nullptr};
  size_t sz = 0;
  size_t sz2 = 0;
  try
  {
    points(*shp, &dots, sz);
    points(*shp2, dots2, sz2);
  }
  catch (const std::exception& e)
  {
    delete shp;
    delete shp2;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert(sz2 == 2 && "bad seg extraction");
  assert(dots[0] == point && "bad point inside");
  assert(dots2[0][0] == exp_a && "bad point A inside Seg");
  assert(dots2[0][1] == exp_b && "bad point B inside Seg");
  delete [] dots;
  delete [] dots2[0];
  delete shp;
  delete shp2;
  return 0;
}

