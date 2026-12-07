typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
int __fpclassifyl(long double);
inline static unsigned int __FLOAT_BITS(float __f)
{
  union 
  {
    float __f;
    unsigned int __i;
  } __u;
  __u.__f = __f;
  return __u.__i;
}

inline static unsigned long long __DOUBLE_BITS(double __f)
{
  union 
  {
    double __f;
    unsigned long long __i;
  } __u;
  __u.__f = __f;
  return __u.__i;
}

long double fabsl(long double);
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
inline static void fp_force_evalf(float x)
{
  volatile float y;
  y = x;
}

inline static void fp_force_eval(double x)
{
  volatile double y;
  y = x;
}

inline static void fp_force_evall(long double x)
{
  volatile long double y;
  y = x;
}

static const long double atanhi[] = {4.63647609000806116202e-01L, 7.85398163397448309628e-01L, 9.82793723247329067960e-01L, 1.57079632679489661926e+00L};
static const long double atanlo[] = {1.18469937025062860669e-20L, -1.25413940316708300586e-20L, 2.55232234165405176172e-20L, -2.50827880633416601173e-20L};
static const long double aT[] = {3.33333333333333333017e-01L, -1.99999999999999632011e-01L, 1.42857142857046531280e-01L, -1.11111111100562372733e-01L, 9.09090902935647302252e-02L, -7.69230552476207730353e-02L, 6.66661718042406260546e-02L, -5.88158892835030888692e-02L, 5.25499891539726639379e-02L, -4.70119845393155721494e-02L, 4.03539201366454414072e-02L, -2.91303858419364158725e-02L, 1.24822046299269234080e-02L};
static long double T_even(long double x)
{
  return aT[0] + (x * (aT[2] + (x * (aT[4] + (x * (aT[6] + (x * (aT[8] + (x * (aT[10] + (x * aT[12])))))))))));
}

static long double T_odd(long double x)
{
  return aT[1] + (x * (aT[3] + (x * (aT[5] + (x * (aT[7] + (x * (aT[9] + (x * aT[11])))))))));
}

long double atanl(long double x)
{
  union ldshape u = {x};
  long double w;
  long double s1;
  long double s2;
  long double z;
  int id;
  unsigned int e = u.i.se & 0x7fff;
  unsigned int sign = u.i.se >> 15;
  unsigned int expman;
  if (e >= ((0x3fff + 64) + 1))
  {
    if (((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0)))
      return x;
    return (sign) ? (-atanhi[3]) : (atanhi[3]);
  }
  expman = ((u.i.se & 0x7fff) << 8) | ((u.i.m >> 55) & 0xff);
  if (expman < (((0x3fff - 2) << 8) + 0xc0))
  {
    if (e < (0x3fff - ((64 + 1) / 2)))
    {
      if (e == 0)
        do
      {
        if ((sizeof((float) x)) == (sizeof(float)))
        {
          fp_force_evalf((float) x);
        }
        else
          if ((sizeof((float) x)) == (sizeof(double)))
        {
          fp_force_eval((float) x);
        }
        else
        {
          fp_force_evall((float) x);
        }
      }
      while (0);
      return x;
    }
    id = -1;
  }
  else
  {
    x = fabsl(x);
    if (expman < ((0x3fff << 8) + 0x30))
    {
      if (expman < (((0x3fff - 1) << 8) + 0x60))
      {
        id = 0;
        x = ((2.0 * x) - 1.0) / (2.0 + x);
      }
      else
      {
        id = 1;
        x = (x - 1.0) / (x + 1.0);
      }
    }
    else
    {
      if (expman < (((0x3fff + 1) << 8) + 0x38))
      {
        id = 2;
        x = (x - 1.5) / (1.0 + (1.5 * x));
      }
      else
      {
        id = 3;
        x = (-1.0) / x;
      }
    }
  }
  z = x * x;
  w = z * z;
  s1 = z * T_even(w);
  s2 = w * T_odd(w);
  if (id < 0)
    return x - (x * (s1 + s2));
  z = atanhi[id] - (((x * (s1 + s2)) - atanlo[id]) - x);
  return (sign) ? (-z) : (z);
}

