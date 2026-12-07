typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef double double_t;
double exp(double);
double fabs(double);
static const double erx = 8.45062911510467529297e-01;
static const double pp0 = 1.28379167095512558561e-01;
static const double pp1 = -3.25042107247001499370e-01;
static const double pp2 = -2.84817495755985104766e-02;
static const double pp3 = -5.77027029648944159157e-03;
static const double pp4 = -2.37630166566501626084e-05;
static const double qq1 = 3.97917223959155352819e-01;
static const double qq2 = 6.50222499887672944485e-02;
static const double qq3 = 5.08130628187576562776e-03;
static const double qq4 = 1.32494738004321644526e-04;
static const double qq5 = -3.96022827877536812320e-06;
static const double pa0 = -2.36211856075265944077e-03;
static const double pa1 = 4.14856118683748331666e-01;
static const double pa2 = -3.72207876035701323847e-01;
static const double pa3 = 3.18346619901161753674e-01;
static const double pa4 = -1.10894694282396677476e-01;
static const double pa5 = 3.54783043256182359371e-02;
static const double pa6 = -2.16637559486879084300e-03;
static const double qa1 = 1.06420880400844228286e-01;
static const double qa2 = 5.40397917702171048937e-01;
static const double qa3 = 7.18286544141962662868e-02;
static const double qa4 = 1.26171219808761642112e-01;
static const double qa5 = 1.36370839120290507362e-02;
static const double qa6 = 1.19844998467991074170e-02;
static const double ra0 = -9.86494403484714822705e-03;
static const double ra1 = -6.93858572707181764372e-01;
static const double ra2 = -1.05586262253232909814e+01;
static const double ra3 = -6.23753324503260060396e+01;
static const double ra4 = -1.62396669462573470355e+02;
static const double ra5 = -1.84605092906711035994e+02;
static const double ra6 = -8.12874355063065934246e+01;
static const double ra7 = -9.81432934416914548592e+00;
static const double sa1 = 1.96512716674392571292e+01;
static const double sa2 = 1.37657754143519042600e+02;
static const double sa3 = 4.34565877475229228821e+02;
static const double sa4 = 6.45387271733267880336e+02;
static const double sa5 = 4.29008140027567833386e+02;
static const double sa6 = 1.08635005541779435134e+02;
static const double sa7 = 6.57024977031928170135e+00;
static const double sa8 = -6.04244152148580987438e-02;
static const double rb0 = -9.86494292470009928597e-03;
static const double rb1 = -7.99283237680523006574e-01;
static const double rb2 = -1.77579549177547519889e+01;
static const double rb3 = -1.60636384855821916062e+02;
static const double rb4 = -6.37566443368389627722e+02;
static const double rb5 = -1.02509513161107724954e+03;
static const double rb6 = -4.83519191608651397019e+02;
static const double sb1 = 3.03380607434824582924e+01;
static const double sb2 = 3.25792512996573918826e+02;
static const double sb3 = 1.53672958608443695994e+03;
static const double sb4 = 3.19985821950859553908e+03;
static const double sb5 = 2.55305040643316442583e+03;
static const double sb6 = 4.74528541206955367215e+02;
static const double sb7 = -2.24409524465858183362e+01;
static double erfc1(double x)
{
  double_t s;
  double_t P;
  double_t Q;
  s = fabs(x) - 1;
  P = pa0 + (s * (pa1 + (s * (pa2 + (s * (pa3 + (s * (pa4 + (s * (pa5 + (s * pa6)))))))))));
  Q = 1 + (s * (qa1 + (s * (qa2 + (s * (qa3 + (s * (qa4 + (s * (qa5 + (s * qa6)))))))))));
  return (1 - erx) - (P / Q);
}

static double erfc2(uint32_t ix, double x)
{
  double_t s;
  double_t R;
  double_t S;
  double z;
  if (ix < 0x3ff40000)
    return erfc1(x);
  x = fabs(x);
  s = 1 / (x * x);
  if (ix < 0x4006db6d)
  {
    R = ra0 + (s * (ra1 + (s * (ra2 + (s * (ra3 + (s * (ra4 + (s * (ra5 + (s * (ra6 + (s * ra7)))))))))))));
    S = 1.0 + (s * (sa1 + (s * (sa2 + (s * (sa3 + (s * (sa4 + (s * (sa5 + (s * (sa6 + (s * (sa7 + (s * sa8)))))))))))))));
  }
  else
  {
    R = rb0 + (s * (rb1 + (s * (rb2 + (s * (rb3 + (s * (rb4 + (s * (rb5 + (s * rb6)))))))))));
    S = 1.0 + (s * (sb1 + (s * (sb2 + (s * (sb3 + (s * (sb4 + (s * (sb5 + (s * (sb6 + (s * sb7)))))))))))));
  }
  z = x;
  do
  {
    z = ((union 
    {
      uint64_t _i;
      double _f;
    }){(((uint64_t) (((union 
    {
      double _f;
      uint64_t _i;
    }){z})._i >> 32)) << 32) | ((uint32_t) 0)})._f;
  }
  while (0);
  return (exp(((-z) * z) - 0.5625) * exp(((z - x) * (z + x)) + (R / S))) / x;
}

double erfc(double x)
{
  double r;
  double s;
  double z;
  double y;
  uint32_t ix;
  int sign;
  do
  {
    ix = ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i >> 32;
  }
  while (0);
  sign = ix >> 31;
  ix &= 0x7fffffff;
  if (ix >= 0x7ff00000)
  {
    return (2 * sign) + (1 / x);
  }
  if (ix < 0x3feb0000)
  {
    if (ix < 0x3c700000)
      return 1.0 - x;
    z = x * x;
    r = pp0 + (z * (pp1 + (z * (pp2 + (z * (pp3 + (z * pp4)))))));
    s = 1.0 + (z * (qq1 + (z * (qq2 + (z * (qq3 + (z * (qq4 + (z * qq5)))))))));
    y = r / s;
    if (sign || (ix < 0x3fd00000))
    {
      return 1.0 - (x + (x * y));
    }
    return 0.5 - ((x - 0.5) + (x * y));
  }
  if (ix < 0x403c0000)
  {
    return (sign) ? (2 - erfc2(ix, x)) : (erfc2(ix, x));
  }
  return (sign) ? (2 - 0x1p-1022) : (0x1p-1022 * 0x1p-1022);
}

