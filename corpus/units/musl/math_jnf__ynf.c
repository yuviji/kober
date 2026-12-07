typedef unsigned int uint32_t;
float y0f(float);
float y1f(float);
float ynf(int n, float x)
{
  uint32_t ix;
  uint32_t ib;
  int nm1;
  int sign;
  int i;
  float a;
  float b;
  float temp;
  do
  {
    ix = ((union 
    {
      float _f;
      uint32_t _i;
    }){x})._i;
  }
  while (0);
  sign = ix >> 31;
  ix &= 0x7fffffff;
  if (ix > 0x7f800000)
    return x;
  if (sign && (ix != 0))
    return 0 / 0.0f;
  if (ix == 0x7f800000)
    return 0.0f;
  if (n == 0)
    return y0f(x);
  if (n < 0)
  {
    nm1 = -(n + 1);
    sign = n & 1;
  }
  else
  {
    nm1 = n - 1;
    sign = 0;
  }
  if (nm1 == 0)
    return (sign) ? (-y1f(x)) : (y1f(x));
  a = y0f(x);
  b = y1f(x);
  do
  {
    ib = ((union 
    {
      float _f;
      uint32_t _i;
    }){b})._i;
  }
  while (0);
  for (i = 0; (i < nm1) && (ib != 0xff800000);)
  {
    i++;
    temp = b;
    b = (((2.0f * i) / x) * b) - a;
    do
    {
      ib = ((union 
      {
        float _f;
        uint32_t _i;
      }){b})._i;
    }
    while (0);
    a = temp;
  }

  return (sign) ? (-b) : (b);
}

