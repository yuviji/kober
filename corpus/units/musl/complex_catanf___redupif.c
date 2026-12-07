static const double DP1 = 3.140625;
static const double DP2 = 9.67502593994140625E-4;
static const double DP3 = 1.509957990978376432E-7;
static const float float_pi = 3.14159265358979323846;
float _redupif(float xx)
{
  float x;
  float t;
  long i;
  x = xx;
  t = x / float_pi;
  if (t >= 0.0f)
    t += 0.5f;
  else
    t -= 0.5f;
  i = t;
  t = i;
  t = ((x - (t * DP1)) - (t * DP2)) - (t * DP3);
  return t;
}

