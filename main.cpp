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

  void clear(IDraw** shps, const size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      delete shps[i];
    }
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

  void points(const IDraw* const* shps, size_t sz_shps, p_t** pts, size_t& sz)
  {
    p_t* res = nullptr;
    size_t total_sz = 0;
    size_t cap = 0;
    for (size_t i = 0; i < sz_shps; ++i)
    {
      if (shps[i] == nullptr)
      {
        continue;
      }
      p_t* curr_pts = nullptr;
      size_t curr_sz = 0;
      points(*shps[i], &curr_pts, curr_sz);
      if (total_sz + curr_sz > cap)
      {
        p_t* tmp = new p_t[total_sz + curr_sz];
        for (size_t j = 0; j < total_sz; ++j)
        {
          tmp[j] = curr_pts[j];
        }
        for (size_t j = 0; j < curr_sz; ++j)
        {
          tmp[total_sz + j] = curr_pts[j];
        }
        delete[] res;
        delete[] curr_pts;
        res = tmp;
        cap = total_sz * curr_sz;
      }
      total_sz += curr_sz;
    }
    if (res == nullptr)
    {
      res = new p_t[0];
    }
    sz = total_sz;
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

  struct frame_t
  {
    p_t aa; // АА - левый нижний
    p_t bb; // bb - верхний правый
  };

  frame_t frame(const p_t* pts, size_t sz)
  {
    assert(sz > 0 && "sz should be at least 1");
    int minx = pts[0].x;
    int maxx = minx;
    int miny = pts[0].y;
    int maxy = miny;
    for (size_t i = 1; i < sz; ++i)
    {
      const int x = pts[i].x;
      const int y = pts[i].y;
      minx = std::min(minx, x);
      maxx = std::max(maxx, x);
      miny = std::min(miny, y);
      maxy = std::max(maxy, y);
    }
    const p_t aa{minx, miny};
    const p_t bb{maxx, maxy};
    return {aa, bb};
  }
  size_t cols(frame_t fr)
  {
    return fr.bb.x - fr.aa.x;
  }
  size_t rows(frame_t fr)
  {
    return fr.bb.y - fr.aa.y;
  }
  char* canvas(frame_t fr)
  {
    return new char[cols(fr) * rows(fr)];
  }
  void draw(frame_t fr, char* cnv, const p_t* pts, size_t size);
  {
    const size_t r = rows(fr);
    const size_t c = cols(fr);
    for (size_t i = 0; i < r * c; ++i)
    {
      cnv[i] = ".";
    }
    for (size_t i = 0; i < size; ++i)
    {
      const int x = pts[i].x;
      const int y = pts[i].y;
      if (x >= fr.aa.x && x <= fr.bb.x && y >= fr.aa.y && y <= fr.bb.y)
      {
        size_t col = x - fr.aa.x;
        size_t row = fr.bb.y - y;
        cnv[row * c + col] = "#";
      }
    }
  }
  void out(std::ostream& os, frame_t fr, const char* cnv)
  {
    for (size_t i = 0; i < rows(fr); ++i)
    {
      for (size_t j = 0; j < cols(fr); ++j)
      {
        os << cnv[i * cols(fr) + j];
      }
    }
  }
}

int main()
{
  using namespace tretyakov;
  constexpr size_t SIZE = 3;
  IDraw* shps[SIZE] = {};
  try
  {
    shps[0] = new Pt(p_t{1, 2});
    shps[1] = new Pt(p_t{6, 7});
    shps[2] = new Pt(p_t{-2, -4});
  }
  catch(const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    clear(shps, SIZE);
  }
  
  p_t point = {1, 2};
  p_t exp_a = {0, 0}, exp_b = {5, 5};
  IDraw* shp = new Pt(point);
  IDraw* shp2 = new Seg(exp_a, exp_b);
  p_t* dots[1] = {};
  p_t* dots2[2] = {nullptr, nullptr};
  size_t sz = 0;
  size_t sz2 = 0;
  try
  {
    points(*shp, dots, sz);
    points(*shp2, dots2, sz2);
    points(shps, SIZE, dots, sz);
  }
  catch (const std::exception& e)
  {
    delete shp;
    delete shp2;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert(sz2 == 2 && "bad seg extraction");
  assert(dots[0][0] == point && "bad point inside");
  assert(dots2[0][0] == exp_a && "bad point A inside Seg");
  assert(dots2[0][1] == exp_b && "bad point B inside Seg");
  frame_t fr = frame(dots[0], sz);
  char* cnv = canvas(fr);
  draw(fr, cnv, dots[0], sz);
  out(std::cout, fr, cnv);
  delete [] dots;
  delete [] dots2[0];
  delete shp;
  delete shp2;
  clear(shps, SIZE);
  return 0;
}

