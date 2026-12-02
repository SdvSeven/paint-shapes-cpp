#include <cstddef>
#include <cassert>
namespace top {
  struct p_t { int x, y; };
  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };
  bool operator!=(p_t, p_t);
  bool operator==(p_t, p_t);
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
  void points(const IDraw& shp, p_t** pts, size_t& sz);
  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
   private:
    p_t a;
  };
  struct HSeg: IDraw {
    HSeg(p_t t, size_t len);
    p_t begin() const override;
    p_t next(p_t) const override;
   private:
    p_t a;
    size_t l;
  };
}

int main() {
  using namespace top;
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

  shp = new HSeg(p_t{-1, 3}, 4);
  dots[0] = nullptr;
  sz = 0;
  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 4 && "bad points extraction");
  assert((dots[0][0] == p_t{-1, 3}) && "bad point inside");
  assert((dots[0][3] == p_t{2, 3}) && "bad point inside");
  assert((dots[0][1] != p_t{-1, 3}) && "bad point inside");
  delete [] dots[0];
  delete shp;
}

bool top::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}
bool top::operator!=(p_t a, p_t b)
{
  return !(a == b);
}

void top::points(const IDraw& shp, p_t** pts, size_t& sz)
{
  p_t curr = shp.begin();
  size_t cap_res = 1, sz_res = 0;
  p_t* res = new p_t[cap_res];
  do {
    if (sz_res == cap_res) {
      try {
        p_t* tmp = extend(res, sz_res, sz_res);
        delete [] res;
        res = tmp;
        cap_res *= 2;
      } catch (...) {
        delete [] res;
        throw;
      }
    }
    res[sz_res++] = curr;
    curr = shp.next(curr);
  } while (curr != shp.begin());
  sz = sz_res;
  *pts = res;
}

top::Pt::Pt(p_t t):
 a{t}
{}
top::p_t top::Pt::begin() const
{
  return a;
}
top::p_t top::Pt::next(p_t) const
{
  return a;
}

top::HSeg::HSeg(p_t t, size_t len):
 a{t},
 l{len}
{
  assert(len > 0 && "empty segment");
}
top::p_t top::HSeg::begin() const
{
  return a;
}
top::p_t top::HSeg::next(p_t curr) const
{
  if (curr.x - a.x + 1 < static_cast< int >(l)) {
    return p_t{curr.x + 1, curr.y};
  }
  return a;
}
