long double fabsl(long double);
static const long double T3 = 0.333333333333333333180L;
static const long double T5 = 0.133333333333333372290L;
static const long double T7 = 0.0539682539682504975744L;
static const long double pio4 = 0.785398163397448309628L;
static const long double pio4lo = -1.25413940316708300586e-20L;
static const double T9 = 0.021869488536312216;
static const double T11 = 0.0088632355256619590;
static const double T13 = 0.0035921281113786528;
static const double T15 = 0.0014558334756312418;
static const double T17 = 0.00059003538700862256;
static const double T19 = 0.00023907843576635544;
static const double T21 = 0.000097154625656538905;
static const double T23 = 0.000038440165747303162;
static const double T25 = 0.000018082171885432524;
static const double T27 = 0.0000024196006108814377;
static const double T29 = 0.0000078293456938132840;
static const double T31 = -0.0000032609076735050182;
static const double T33 = 0.0000023261313142559411;
long double __tanl(long double x, long double y, int odd)
{
  long double z;
  long double r;
  long double v;
  long double w;
  long double s;
  long double a;
  long double t;
  int big;
  int sign;
  big = fabsl(x) >= 0.67434;
  if (big)
  {
    sign = 0;
    if (x < 0)
    {
      sign = 1;
      x = -x;
      y = -y;
    }
    x = (pio4 - x) + (pio4lo - y);
    y = 0.0;
  }
  z = x * x;
  w = z * z;
  r = T5 + (w * (T9 + (w * (T13 + (w * (T17 + (w * (T21 + (w * (T25 + (w * (T29 + (w * T33)))))))))))));
  v = z * (T7 + (w * (T11 + (w * (T15 + (w * (T19 + (w * (T23 + (w * (T27 + (w * T31))))))))))));
  s = z * x;
  r = (y + (z * ((s * (r + v)) + y))) + (T3 * s);
  w = x + r;
  if (big)
  {
    s = 1 - (2 * odd);
    v = s - (2.0 * (x + (r - ((w * w) / (w + s)))));
    return (sign) ? (-v) : (v);
  }
  if (!odd)
    return w;
  z = w;
  z = (z + 0x1p32) - 0x1p32;
  v = r - (z - x);
  t = (a = (-1.0) / w);
  t = (t + 0x1p32) - 0x1p32;
  s = 1.0 + (t * z);
  return t + (a * (s + (t * v)));
}

