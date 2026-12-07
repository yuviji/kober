typedef double double_t;
double fabs(double);
static const double erx = 8.45062911510467529297e-01;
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
double erfc1(double x)
{
  double_t s;
  double_t P;
  double_t Q;
  s = fabs(x) - 1;
  P = pa0 + (s * (pa1 + (s * (pa2 + (s * (pa3 + (s * (pa4 + (s * (pa5 + (s * pa6)))))))))));
  Q = 1 + (s * (qa1 + (s * (qa2 + (s * (qa3 + (s * (qa4 + (s * (qa5 + (s * qa6)))))))))));
  return (1 - erx) - (P / Q);
}

