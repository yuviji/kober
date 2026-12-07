typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef double double_t;
double exp(double);
double floor(double);
double pow(double, double);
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

double __sin(double, double, int);
double __cos(double, double);
static const double pi = 3.141592653589793238462643383279502884;
static double sinpi(double x)
{
  int n;
  x = x * 0.5;
  x = 2 * (x - floor(x));
  n = 4 * x;
  n = (n + 1) / 2;
  x -= n * 0.5;
  x *= pi;
  switch (n)
  {
    default:

    case 0:
      return __sin(x, 0, 0);

    case 1:
      return __cos(x, 0);

    case 2:
      return __sin(-x, 0, 0);

    case 3:
      return -__cos(x, 0);

  }

}

static const double gmhalf = 5.524680040776729583740234375;
static const double Snum[12 + 1] = {23531376880.410759688572007674451636754734846804940, 42919803642.649098768957899047001988850926355848959, 35711959237.355668049440185451547166705960488635843, 17921034426.037209699919755754458931112671403265390, 6039542586.3520280050642916443072979210699388420708, 1439720407.3117216736632230727949123939715485786772, 248874557.86205415651146038641322942321632125127801, 31426415.585400194380614231628318205362874684987640, 2876370.6289353724412254090516208496135991145378768, 186056.26539522349504029498971604569928220784236328, 8071.6720023658162106380029022722506138218516325024, 210.82427775157934587250973392071336271166969580291, 2.5066282746310002701649081771338373386264310793408};
static const double Sden[12 + 1] = {0, 39916800, 120543840, 150917976, 105258076, 45995730, 13339535, 2637558, 357423, 32670, 1925, 66, 1};
static const double fact[] = {1, 1, 2, 6, 24, 120, 720, 5040.0, 40320.0, 362880.0, 3628800.0, 39916800.0, 479001600.0, 6227020800.0, 87178291200.0, 1307674368000.0, 20922789888000.0, 355687428096000.0, 6402373705728000.0, 121645100408832000.0, 2432902008176640000.0, 51090942171709440000.0, 1124000727777607680000.0};
static double S(double x)
{
  double_t num = 0;
  double_t den = 0;
  int i;
  if (x < 8)
    for (i = 12; i >= 0; i--)
  {
    num = (num * x) + Snum[i];
    den = (den * x) + Sden[i];
  }

  else
    for (i = 0; i <= 12; i++)
  {
    num = (num / x) + Snum[i];
    den = (den / x) + Sden[i];
  }

  return num / den;
}

double tgamma(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  double absx;
  double y;
  double_t dy;
  double_t z;
  double_t r;
  uint32_t ix = (u.i >> 32) & 0x7fffffff;
  int sign = u.i >> 63;
  if (ix >= 0x7ff00000)
    return x + __builtin_inff();
  if (ix < ((0x3ff - 54) << 20))
    return 1 / x;
  if (x == floor(x))
  {
    if (sign)
      return 0 / 0.0;
    if (x <= ((sizeof(fact)) / (sizeof(*fact))))
      return fact[((int) x) - 1];
  }
  if (ix >= 0x40670000)
  {
    if (sign)
    {
      do
      {
        if ((sizeof((float) (0x1p-126 / x))) == (sizeof(float)))
        {
          fp_force_evalf((float) (0x1p-126 / x));
        }
        else
          if ((sizeof((float) (0x1p-126 / x))) == (sizeof(double)))
        {
          fp_force_eval((float) (0x1p-126 / x));
        }
        else
        {
          fp_force_evall((float) (0x1p-126 / x));
        }
      }
      while (0);
      if ((floor(x) * 0.5) == floor(x * 0.5))
        return 0;
      return -0.0;
    }
    x *= 0x1p1023;
    return x;
  }
  absx = (sign) ? (-x) : (x);
  y = absx + gmhalf;
  if (absx > gmhalf)
  {
    dy = y - absx;
    dy -= gmhalf;
  }
  else
  {
    dy = y - gmhalf;
    dy -= absx;
  }
  z = absx - 0.5;
  r = S(absx) * exp(-y);
  if (x < 0)
  {
    r = (-pi) / ((sinpi(absx) * absx) * r);
    dy = -dy;
    z = -z;
  }
  r += ((dy * (gmhalf + 0.5)) * r) / y;
  z = pow(y, 0.5 * z);
  y = (r * z) * z;
  return y;
}

