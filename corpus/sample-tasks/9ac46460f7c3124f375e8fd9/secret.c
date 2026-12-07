inline static unsigned int fn_dd3ab46cd1_2(float v0)
{
  union 
  {
    float f0;
    unsigned int f1;
  } v1;
  v1.f0 = v0;
  return v1.f1;
}

inline static unsigned long long fn_dd3ab46cd1_3(double v0)
{
  union 
  {
    double f0;
    unsigned long long f1;
  } v1;
  v1.f0 = v0;
  return v1.f1;
}

inline static void fn_dd3ab46cd1_5(float v0)
{
  volatile float v1;
  v1 = v0;
}

inline static void fn_dd3ab46cd1_6(double v0)
{
  volatile double v1;
  v1 = v0;
}

inline static void fn_dd3ab46cd1_7(long double v0)
{
  volatile long double v1;
  v1 = v0;
}

static uint32_t fn_dd3ab46cd1_8(uint32_t v1, int v0)
{
  return (v1 >> v0) | (v1 << (32 - v0));
}

static void fn_dd3ab46cd1_9(struct s1 *v11, const uint8_t *v3)
{
  uint32_t v0[64];
  uint32_t v12;
  uint32_t v13;
  uint32_t v1;
  uint32_t v2;
  uint32_t v4;
  uint32_t v5;
  uint32_t v6;
  uint32_t v7;
  uint32_t v8;
  uint32_t v9;
  int v10;
  for (v10 = 0; v10 < 16; v10++)
  {
    v0[v10] = ((uint32_t) v3[4 * v10]) << 24;
    v0[v10] |= ((uint32_t) v3[(4 * v10) + 1]) << 16;
    v0[v10] |= ((uint32_t) v3[(4 * v10) + 2]) << 8;
    v0[v10] |= v3[(4 * v10) + 3];
  }

  for (; v10 < 64; v10++)
    v0[v10] = ((((fn_dd3ab46cd1_8(v0[v10 - 2], 17) ^ fn_dd3ab46cd1_8(v0[v10 - 2], 19)) ^ (v0[v10 - 2] >> 10)) + v0[v10 - 7]) + ((fn_dd3ab46cd1_8(v0[v10 - 15], 7) ^ fn_dd3ab46cd1_8(v0[v10 - 15], 18)) ^ (v0[v10 - 15] >> 3))) + v0[v10 - 16];

  v1 = v11->f3[0];
  v2 = v11->f3[1];
  v4 = v11->f3[2];
  v5 = v11->f3[3];
  v6 = v11->f3[4];
  v7 = v11->f3[5];
  v8 = v11->f3[6];
  v9 = v11->f3[7];
  for (v10 = 0; v10 < 64; v10++)
  {
    v12 = (((v9 + ((fn_dd3ab46cd1_8(v6, 6) ^ fn_dd3ab46cd1_8(v6, 11)) ^ fn_dd3ab46cd1_8(v6, 25))) + (v8 ^ (v6 & (v7 ^ v8)))) + d_dd3ab46cd1_1[v10]) + v0[v10];
    v13 = ((fn_dd3ab46cd1_8(v1, 2) ^ fn_dd3ab46cd1_8(v1, 13)) ^ fn_dd3ab46cd1_8(v1, 22)) + ((v1 & v2) | (v4 & (v1 | v2)));
    v9 = v8;
    v8 = v7;
    v7 = v6;
    v6 = v5 + v12;
    v5 = v4;
    v4 = v2;
    v2 = v1;
    v1 = v12 + v13;
  }

  v11->f3[0] += v1;
  v11->f3[1] += v2;
  v11->f3[2] += v4;
  v11->f3[3] += v5;
  v11->f3[4] += v6;
  v11->f3[5] += v7;
  v11->f3[6] += v8;
  v11->f3[7] += v9;
}

inline static float fn_dd3ab46cd1_10(float v0)
{
  float v1 = v0;
  return v1;
}

inline static double fn_dd3ab46cd1_11(double v0)
{
  double v1 = v0;
  return v1;
}

double fn_dd3ab46cd1(double v15, long double v17)
{
  double v8;
  float v7 = 0;
  union 
  {
    double f11;
    uint64_t f12;
  } v14 = {v15};
  int v1;
  if ((((sizeof(v15)) == (sizeof(float))) ? ((fn_dd3ab46cd1_2(v15) & 0x7fffffff) > 0x7f800000) : (((sizeof(v15)) == (sizeof(double))) ? ((fn_dd3ab46cd1_3(v15) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_dd3ab46cd1_1(v15) == 0))) || (((sizeof(v17)) == (sizeof(float))) ? ((fn_dd3ab46cd1_2(v17) & 0x7fffffff) > 0x7f800000) : (((sizeof(v17)) == (sizeof(double))) ? ((fn_dd3ab46cd1_3(v17) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_dd3ab46cd1_1(v17) == 0))))
  {
    v8 = v15 + v17;
    goto L2;
  }
  if (v15 == v17)
  {
    v8 = v17;
    goto L2;
  }
  {
    double_t v16 = (double_t) v17;
    uint32_t v11 = (uint32_t) v17;
    {
      uint64_t v3;
      uint64_t v12;
      uint64_t v13;
      double_t v2;
      double_t v19;
      double_t v6;
      double_t v4;
      double_t v18;
      double_t v10;
      v2 = fn_dd3ab46cd1_11(v16 + d_dd3ab46cd1_2.f6);
      v3 = ((union 
      {
        double f13;
        uint64_t f14;
      }){v2}).f14;
      v2 = v2 - d_dd3ab46cd1_2.f6;
      v6 = v16 - v2;
      v13 = d_dd3ab46cd1_2.f5[v3 % (1 << 5)];
      v12 = v3 + v11;
      v13 += v12 << (52 - 5);
      v10 = ((union 
      {
        uint64_t f14;
        double f13;
      }){v13}).f13;
      v19 = (d_dd3ab46cd1_2.f7[0] * v6) + d_dd3ab46cd1_2.f7[1];
      v4 = v6 * v6;
      v18 = (d_dd3ab46cd1_2.f7[2] * v6) + 1;
      v18 = (v19 * v4) + v18;
      v18 = v18 * v10;
      {
        v7 = (float) fn_dd3ab46cd1_10(v18);
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v7 > 4)
  {
    {
      v8 = (double) v7;
      goto L2;
    }
  }
  if (v15 == 0)
  {
    v14.f12 = 1;
    if (((sizeof(v17)) == (sizeof(float))) ? ((int) (fn_dd3ab46cd1_2(v17) >> 31)) : (((sizeof(v17)) == (sizeof(double))) ? ((int) (fn_dd3ab46cd1_3(v17) >> 63)) : (fn_dd3ab46cd1_4(v17))))
      v14.f12 |= 1ULL << 63;
  }
  else
    if (v15 < v17)
  {
    if (((sizeof(v15)) == (sizeof(float))) ? ((int) (fn_dd3ab46cd1_2(v15) >> 31)) : (((sizeof(v15)) == (sizeof(double))) ? ((int) (fn_dd3ab46cd1_3(v15) >> 63)) : (fn_dd3ab46cd1_4(v15))))
      v14.f12--;
    else
      v14.f12++;
  }
  else
  {
    if (((sizeof(v15)) == (sizeof(float))) ? ((int) (fn_dd3ab46cd1_2(v15) >> 31)) : (((sizeof(v15)) == (sizeof(double))) ? ((int) (fn_dd3ab46cd1_3(v15) >> 63)) : (fn_dd3ab46cd1_4(v15))))
      v14.f12++;
    else
      v14.f12--;
  }
  {
    long v0[64] = {0};
    struct s1 *v9 = (struct s1 *) v0;
    {
      unsigned int v5 = v9->f2 % 64;
      v9->f4[v5++] = 0x80;
      if (v5 > 56)
      {
        memset(v9->f4 + v5, 0, 64 - v5);
        v5 = 0;
        fn_dd3ab46cd1_9(v9, v9->f4);
      }
      memset(v9->f4 + v5, 0, 56 - v5);
      v9->f2 *= 8;
      v9->f4[56] = v9->f2 >> 56;
      v9->f4[57] = v9->f2 >> 48;
      v9->f4[58] = v9->f2 >> 40;
      v9->f4[59] = v9->f2 >> 32;
      v9->f4[60] = v9->f2 >> 24;
      v9->f4[61] = v9->f2 >> 16;
      v9->f4[62] = v9->f2 >> 8;
      v9->f4[63] = v9->f2;
      fn_dd3ab46cd1_9(v9, v9->f4);
    }
    L0:
    ;

  }
  v1 = (v14.f12 >> 52) & 0x7ff;
  if (v1 == 0x7ff)
    do
  {
    if (!((sizeof(v15 + v15)) == (sizeof(float))))
    {
      if ((sizeof(v15 + v15)) == (sizeof(double)))
      {
        fn_dd3ab46cd1_6(v15 + v15);
      }
      else
      {
        fn_dd3ab46cd1_7(v15 - v15);
      }
    }
    else
    {
      fn_dd3ab46cd1_5(v15 + v15);
    }
  }
  while (0);
  if (v1 == 0)
    do
  {
    if ((sizeof((v15 * v15) + (v14.f11 * v14.f11))) == (sizeof(float)))
    {
      fn_dd3ab46cd1_5((v15 * v15) + (v14.f11 * v14.f11));
    }
    else
      if ((sizeof((v15 * v15) + (v14.f11 * v14.f11))) == (sizeof(double)))
    {
      fn_dd3ab46cd1_6((v15 * v15) + (v14.f11 * v14.f11));
    }
    else
    {
      fn_dd3ab46cd1_7((v15 * v15) + (v14.f11 * v14.f11));
    }
  }
  while (0);
  {
    v8 = v14.f11;
    goto L2;
  }
  L2:
  return v8;

}

