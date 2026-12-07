long long fn_1b4e39aef8(long double v4)
{
  double v2 = 0;
  {
    double v5 = (double) v4;
    int v1 = (int) v4;
    {
      union 
      {
        double f0;
        uint64_t f1;
      } v3;
      double_t v6 = v5;
      if (!(v1 > 1023))
      {
        if (v1 < (-1022))
        {
          v6 *= 0x1p-1022 * 0x1p53;
          v1 += 1022 - 53;
          if (v1 <= (-1022))
          {
            v6 *= 0x1p-1022 * 0x1p53;
            v1 += 1021 - 53;
            if (v1 <= (-1022))
              v1 = -1022;
          }
        }
      }
      else
      {
        v6 *= 0x1p1023;
        v1 -= 1023;
        if (v1 > 895)
        {
          v6 *= 0x1p1023;
          v1 -= 1023;
          if (v1 > 1023)
            v1 = 1023;
        }
      }
      v3.f1 = ((uint64_t) (0x3ff + v1)) << 52;
      v5 = v6 * v3.f0;
      {
        v2 = (double) v5;
        goto L0;
      }
    }
    L0:
    ;

  }
  ;
  #pragma STDC FENV_ACCESS ON
  int v0;
  v0 = fn_1b4e39aef8_2(32);
  v4 = fn_1b4e39aef8_3(v4);
  if ((!v0) && ((v4 > 0x7fffffffffffffffLL) || (v4 < ((-0x7fffffffffffffffLL) - 1))))
    fn_1b4e39aef8_1(32);
  return v4 + ((long long) v2);
}

