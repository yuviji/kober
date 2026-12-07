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

long double floorl(long double);
long double scalbnl(long double, int);
static const long double P0 = -1.586135578666346600772998894928250240826E4L;
static const long double P1 = 2.642771505685952966904660652518429479531E3L;
static const long double P2 = -3.423199068835684263987132888286791620673E2L;
static const long double P3 = 1.800826371455042224581246202420972737840E1L;
static const long double P4 = -5.238523121205561042771939008061958820811E-1L;
static const long double Q0 = -9.516813471998079611319047060563358064497E4L;
static const long double Q1 = 3.964866271411091674556850458227710004570E4L;
static const long double Q2 = -7.207678383830091850230366618190187434796E3L;
static const long double Q3 = 7.206038318724600171970199625081491823079E2L;
static const long double Q4 = -4.002027679107076077238836622982900945173E1L;
static const long double C1 = 6.93145751953125E-1L;
static const long double C2 = 1.428606820309417232121458176568075500134E-6L;
static const long double minarg = -4.5054566736396445112120088E1L;
static const long double maxarg = 1.1356523406294143949492E4L;
long double expm1l(long double x)
{
  long double px;
  long double qx;
  long double xx;
  int k;
  if (((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0)))
    return x;
  if (x > maxarg)
    return x * 0x1p16383L;
  if (x == 0.0)
    return x;
  if (x < minarg)
    return -1.0;
  xx = C1 + C2;
  px = floorl(0.5 + (x / xx));
  k = px;
  x -= px * C1;
  x -= px * C2;
  px = ((((((((P4 * x) + P3) * x) + P2) * x) + P1) * x) + P0) * x;
  qx = ((((((((x + Q4) * x) + Q3) * x) + Q2) * x) + Q1) * x) + Q0;
  xx = x * x;
  qx = x + ((0.5 * xx) + ((xx * px) / qx));
  px = scalbnl(1.0, k);
  x = (px * qx) + (px - 1.0);
  return x;
}

