typedef float float_t;
float fabsf(float);
static const float erx = 8.4506291151e-01;
static const float pa0 = -2.3621185683e-03;
static const float pa1 = 4.1485610604e-01;
static const float pa2 = -3.7220788002e-01;
static const float pa3 = 3.1834661961e-01;
static const float pa4 = -1.1089469492e-01;
static const float pa5 = 3.5478305072e-02;
static const float pa6 = -2.1663755178e-03;
static const float qa1 = 1.0642088205e-01;
static const float qa2 = 5.4039794207e-01;
static const float qa3 = 7.1828655899e-02;
static const float qa4 = 1.2617121637e-01;
static const float qa5 = 1.3637083583e-02;
static const float qa6 = 1.1984500103e-02;
float erfc1(float x)
{
  float_t s;
  float_t P;
  float_t Q;
  s = fabsf(x) - 1;
  P = pa0 + (s * (pa1 + (s * (pa2 + (s * (pa3 + (s * (pa4 + (s * (pa5 + (s * pa6)))))))))));
  Q = 1 + (s * (qa1 + (s * (qa2 + (s * (qa3 + (s * (qa4 + (s * (qa5 + (s * qa6)))))))))));
  return (1 - erx) - (P / Q);
}

