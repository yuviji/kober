inline static void fn_38ac64221d_2(float v0)
{
  volatile float v1;
  v1 = v0;
}

inline static void fn_38ac64221d_3(double v0)
{
  volatile double v1;
  v1 = v0;
}

inline static void fn_38ac64221d_4(long double v0)
{
  volatile long double v1;
  v1 = v0;
}

static void fn_38ac64221d_5(uint16_t *v0, size_t v5, uint32_t v3)
{
  size_t v4;
  uint32_t v2;
  uint32_t v6;
  v2 = v3;
  v6 = 0x7FFF & (-v3);
  for (v4 = 0; v4 < v5; v4++)
  {
    uint32_t v1;
    v1 = v0[v4];
    v1 = (v1 ^ v6) + v2;
    v0[v4] = v1 & 0x7FFF;
    v2 = (v1 >> 15) & 1;
  }

}

long double fn_38ac64221d(long double v27)
{
  long double v19;
  uint32_t v18 = 0;
  double v17 = 0;
  union s1 v23 = {v27};
  unsigned int v7 = v23.f1.f3 & 0x7fff;
  {
    long v3[64] = {0};
    uint16_t *v0 = (uint16_t *) v3;
    uint16_t *v2 = (uint16_t *) v3;
    size_t v10 = 43;
    int32_t v13 = (int32_t) v27;
    uint32_t v14 = (int32_t) v27;
    int32_t v15 = (int32_t) v27;
    int32_t v16 = (int32_t) v27;
    {
      size_t v9;
      int32_t v4;
      int32_t v5;
      uint64_t v11;
      uint32_t v12;
      v4 = 0;
      v5 = 0;
      for (v9 = 0; v9 < v10; v9++)
      {
        uint32_t v25;
        uint64_t v26;
        uint32_t v30;
        uint32_t v31;
        uint16_t v21;
        uint16_t v22;
        v25 = v0[v9];
        v26 = v2[v9];
        v30 = ((v25 * ((uint32_t) v13)) + (v26 * ((uint32_t) v14))) + ((uint32_t) v4);
        v31 = ((v25 * ((uint32_t) v15)) + (v26 * ((uint32_t) v16))) + ((uint32_t) v5);
        if (v9 > 0)
        {
          v0[v9 - 1] = v30 & 0x7FFF;
          v2[v9 - 1] = v31 & 0x7FFF;
        }
        v21 = v30 >> 15;
        v22 = v31 >> 15;
        v4 = *((int16_t *) (&v21));
        v5 = *((int16_t *) (&v22));
      }

      v0[v10 - 1] = (uint16_t) v4;
      v2[v10 - 1] = (uint16_t) v5;
      v11 = ((uint32_t) v4) >> 31;
      v12 = ((uint32_t) v5) >> 31;
      fn_38ac64221d_5(v0, v10, v11);
      fn_38ac64221d_5(v2, v10, v12);
      {
        v18 = (uint32_t) (v11 | (v12 << 1));
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v18 < 5)
  {
    {
      v19 = (long double) v18;
      goto L2;
    }
  }
  long double v8;
  long double v20;
  long double v1;
  {
    double v28 = (double) v27;
    {
      union 
      {
        double f0;
        uint64_t f1;
      } v24 = {v28};
      int v6 = (v24.f1 >> 52) & 0x7ff;
      double_t v29;
      if ((v6 > (0x3ff + 52)) || (v28 == 0))
      {
        v17 = (double) v28;
        goto L0;
      }
      if (v24.f1 >> 63)
        v29 = ((v28 - d_38ac64221d_1) + d_38ac64221d_1) - v28;
      else
        v29 = ((v28 + d_38ac64221d_1) - d_38ac64221d_1) - v28;
      if (v6 <= (0x3ff - 1))
      {
        do
        {
          if ((sizeof(v29)) == (sizeof(float)))
          {
            fn_38ac64221d_2(v29);
          }
          else
            if ((sizeof(v29)) == (sizeof(double)))
          {
            fn_38ac64221d_3(v29);
          }
          else
          {
            fn_38ac64221d_4(v29);
          }
        }
        while (0);
        {
          v17 = (double) ((v24.f1 >> 63) ? (-1) : (0));
          goto L0;
        }
      }
      if (v29 > 0)
      {
        v17 = (double) ((v28 + v29) - 1);
        goto L0;
      }
      {
        v17 = (double) (v28 + v29);
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v17 > 11)
  {
    {
      v19 = (long double) v17;
      goto L2;
    }
  }
  v8 = 0.5;
  if (v23.f1.f3 & 0x8000)
    v8 = -v8;
  v23.f1.f3 = v7;
  v1 = v23.f0;
  if ((v7 < (0x3fff + 13)) || ((v7 == (0x3fff + 13)) && ((v23.f1.f2 >> 32) < 0xb17217f7)))
  {
    v20 = fn_38ac64221d_1(v1);
    if (v7 < 0x3fff)
    {
      if (v7 < (0x3fff - 32))
      {
        v19 = v27;
        goto L2;
      }
      {
        v19 = v8 * ((2 * v20) - ((v20 * v20) / (1 + v20)));
        goto L2;
      }
    }
    {
      v19 = v8 * (v20 + (v20 / (v20 + 1)));
      goto L2;
    }
  }
  v20 = expl(0.5 * v1);
  {
    v19 = (v8 * v20) * v20;
    goto L2;
  }
  L2:
  return v19;

}

