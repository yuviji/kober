float atan2f(float, float);
float logf(float);
static const double DP1 = 3.140625;
static const double DP2 = 9.67502593994140625E-4;
static const double DP3 = 1.509957990978376432E-7;
static const float float_pi = 3.14159265358979323846;
static float _redupif(float xx)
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

float _Complex catanf(float _Complex z)
{
  float _Complex w;
  float a;
  float t;
  float x;
  float x2;
  float y;
  x = (float) z;
  y = +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1];
  x2 = x * x;
  a = (1.0f - x2) - (y * y);
  t = 0.5f * atan2f(2.0f * x, a);
  w = _redupif(t);
  t = y - 1.0f;
  a = x2 + (t * t);
  t = y + 1.0f;
  a = (x2 + (t * t)) / a;
  w = ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {w, 0.25f * logf(a)}}).__z;
  return w;
}

