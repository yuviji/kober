inline static void fn_f22a6ac7e5_1(float v0)
{
  volatile float v1;
  v1 = v0;
}

inline static void fn_f22a6ac7e5_2(double v0)
{
  volatile double v1;
  v1 = v0;
}

inline static void fn_f22a6ac7e5_3(long double v0)
{
  volatile long double v1;
  v1 = v0;
}

void fn_f22a6ac7e5(t2 v2, const t2 v3, int v0)
{
  double v6 = 0;
  t1 v5 = -v0;
  {
    double v9 = (double) v0;
    {
      union 
      {
        double f0;
        uint64_t f1;
      } v7 = {v9};
      unsigned int v1 = (v7.f1 >> 52) & 0x7ff;
      double_t v10;
      if ((v1 >= (0x3ff - 49)) || (v9 == 0))
      {
        v6 = (double) v9;
        goto L0;
      }
      if (v7.f1 >> 63)
        v10 = ((v9 - d_f22a6ac7e5_1) + d_f22a6ac7e5_1) - v9;
      else
        v10 = ((v9 + d_f22a6ac7e5_1) - d_f22a6ac7e5_1) - v9;
      if (v1 <= (0x2ff - 3))
      {
        do
        {
          if ((sizeof(v10)) == (sizeof(float)))
          {
            fn_f22a6ac7e5_1(v10);
          }
          else
            if (!((sizeof(v10)) == (sizeof(double))))
          {
            fn_f22a6ac7e5_3(v10);
          }
          else
          {
            fn_f22a6ac7e5_2(v10);
          }
        }
        while (0);
        {
          v6 = (double) ((v7.f1 >> 63) ? (-0.0) : (1));
          goto L0;
        }
      }
      if (v10 < 0)
      {
        v6 = (double) ((v9 + v10) + 1);
        goto L0;
      }
      {
        v6 = (double) (v9 + v10);
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v6 > 6)
  {
    return;
  }
  {
    unsigned int v4 = 0;
    while (v4 < 10)
    {
      t1 v8 = (v2[v4] ^ v3[v4]) & v5;
      v2[v4] = v2[v4] ^ v8;
      v4++;
    }

  }
}

