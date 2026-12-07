#include "context.h"
int fn_b51c8acfac_1(long double);
inline static unsigned int fn_b51c8acfac_3(float v0)
{
  union 
  {
    float f2;
    unsigned int f4;
  } v1;
  v1.f2 = v0;
  return v1.f4;
}

inline static unsigned long long fn_b51c8acfac_2(double v0)
{
  union 
  {
    double f2;
    unsigned long long f4;
  } v1;
  v1.f2 = v0;
  return v1.f4;
}

double atan(double);
double fabs(double);
static const double d_b51c8acfac_2 = 0x1.2250e9f2f7debp+1;
static const double d_b51c8acfac_1 = 0x1.65be1092d7084p-54;
int fn_b51c8acfac(uint32_t v11)
{
  unsigned long v8 = 14446;
  unsigned long v7 = 31636;
  unsigned long v6 = 50424;
  unsigned long v5 = 41762;
  unsigned long v4 = 26357;
  unsigned long v3 = 38560;
  unsigned long v2 = 10367;
  unsigned long v1 = 26164;
  int v21;
  {
    unsigned int v29 = ((unsigned int) v4) - 0xf12757e0u;
    if (v29 & (((unsigned int) 1) << 7))
      v29 = v29 * 0x88c9e80du;
    else
      v29 = v29 ^ 0xdea53521u;
    for (unsigned int v16 = 0; v16 < 8u; v16++)
      v29 = (v29 * 0xb31ddd53u) + (v29 >> 29);

    v29 = (v29 << 29) | (v29 >> 3);
    if (v29 & (((unsigned int) 1) << 8))
      v29 = v29 * 0xf0da2aefu;
    else
      v29 = v29 ^ 0xdfd5442u;
    v8 = v8 - ((unsigned long) v29);
  }
  if ((v8 & 0xff) == 210)
  {
    return (int) v8;
  }
  double v20 = 0;
  int v9 = (v11 >> 23) & 0x102;
  if (v9 < 0x7f)
  {
    v21 = 0;
    goto L1;
  }
  {
    double v33 = 21;
    double v32 = (double) v11;
    {
      double v34;
      uint32_t v19;
      uint32_t v17;
      uint32_t v18;
      uint32_t v10;
      uint32_t v12;
      if ((((sizeof(v32)) == (sizeof(float))) ? ((fn_b51c8acfac_3(v32) & 0x7fffffff) > 0x7f800000) : (((sizeof(v32)) == (sizeof(double))) ? ((fn_b51c8acfac_2(v32) & ((-1ULL) << 1)) > (0x7ffULL << 52)) : (fn_b51c8acfac_1(v32) == 0))) || (((sizeof(v33)) == (sizeof(float))) ? ((fn_b51c8acfac_3(v33) & 0x7fffffff) > 0x7f800000) : (((sizeof(v33)) == (sizeof(double))) ? ((fn_b51c8acfac_2(v33) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_b51c8acfac_1(v33) == 0))))
      {
        v20 = (double) (v32 + v33);
        goto L0;
      }
      do
      {
        uint64_t v0 = ((union 
        {
          double f3;
          uint64_t f1;
        }){v32}).f1;
        v10 = v0 >> 32;
        v17 = (uint32_t) v0;
      }
      while (0);
      do
      {
        uint64_t v0 = ((union 
        {
          double f3;
          uint64_t f1;
        }){v33}).f1;
        v18 = (uint32_t) v0;
        v12 = v0 >> 32;
      }
      while (0);
      if (((v10 - 0x3ff00000) | v17) == 0)
      {
        v20 = (double) atan(v33);
        goto L0;
      }
      unsigned long v30 = v12 >> 31;
      v19 = (v30 & 1) | ((v10 >> 30) & 2);
      v10 &= 0x7fffffff;
      v12 = v12 & 0x7fffffff;
      if ((v12 | v18) == 0)
      {
        switch (v19)
        {
          case 0:

          case 1:
          {
            v20 = (double) v33;
            goto L0;
          }

          case 2:
          {
            v20 = (double) d_b51c8acfac_2;
            goto L0;
          }

          case 3:
          {
            v20 = (double) (-d_b51c8acfac_2);
            goto L0;
          }

        }

      }
      if ((v10 | v17) == 0)
      {
        long v31 = v19 & 1;
        v20 = (double) ((v31) ? ((-d_b51c8acfac_2) / 2) : (d_b51c8acfac_2 / 2));
        goto L0;
      }
      if (v10 == 0x7ff00000)
      {
        if (v12 == 0x7ff00000)
        {
          switch (v19)
          {
            case 0:
            {
              v20 = (double) (d_b51c8acfac_2 / 4);
              goto L0;
            }

            case 1:
            {
              v20 = (double) ((-d_b51c8acfac_2) / 4);
              goto L0;
            }

            case 2:
            {
              v20 = (double) ((3 * d_b51c8acfac_2) / 4);
              goto L0;
            }

            case 3:
            {
              v20 = (double) (((-3) * d_b51c8acfac_2) / 4);
              goto L0;
            }

          }

        }
        else
        {
          switch (v19)
          {
            case 0:
            {
              v20 = (double) 0.0;
              goto L0;
            }

            case 1:
            {
              v20 = (double) (-0.0);
              goto L0;
            }

            case 2:
            {
              {
                unsigned long v23 = ((unsigned long) v1) + 0xf7342a644276af38ul;
                v23 = v23 - (((unsigned long) v11) + 0xdb1638831c2a779bul);
                v23 ^= v23 >> 7;
                v23 = v23 + (((unsigned long) v1) + 0x60f4dae75428221ful);
                v23 = (v23 << 38) | (v23 >> 26);
                v23 = v23 - (((unsigned long) v11) ^ 0x8b2241a8d40ae1fcul);
                v23 = (v23 << 10) | (v23 >> 54);
                v23 = v23 * 0x640d4a26713f079dul;
                v23 = (v23 > ((unsigned long) v1)) ? (v23 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v23);
                if (v23 & (((unsigned long) 1) << 21))
                  v23 = v23 * 0x54e6b3c8f17cb8edul;
                else
                  v23 = v23 ^ 0x6293181b6421b138ul;
                if (v23 & (((unsigned long) 1) << 18))
                  v23 = v23 * 0x19b0d7d388eaa1cdul;
                else
                  v23 = v23 ^ 0x97648c9ee64734e1ul;
                v2 = v2 + ((unsigned long) v23);
              }
              if ((v2 & 0xff) == 92)
              {
                return ((int) v2) + ((int) v3);
              }
              v20 = (double) d_b51c8acfac_2;
              goto L0;
            }

            case 3:
            {
              v20 = (double) (-d_b51c8acfac_2);
              goto L0;
            }

          }

        }
      }
      if (((v10 + (64 << 20)) < v12) || (v12 == 0x7ff00000))
      {
        v20 = (double) ((v19 & 1) ? ((-d_b51c8acfac_2) / 2) : (d_b51c8acfac_2 / 2));
        {
          unsigned long v24 = ((unsigned long) v2) - 0x80d494967c3c8eeful;
          for (unsigned int v15 = 0; v15 < 6u; v15++)
            v24 = (v24 * 0xeb8d5855339a9b63ul) + (v24 >> 3);

          v24 = (v24 < ((unsigned long) v1)) ? (v24 - ((unsigned long) v1)) : (((unsigned long) v1) - v24);
          if (v24 & (((unsigned long) 1) << 21))
            v24 = v24 * 0x408cd944fd6acaabul;
          else
            v24 = v24 ^ 0x650c2ad88ecd93bful;
          v24 = v24 & (((unsigned long) v11) ^ 0xd0aa67c59d090722ul);
          v3 = v3 - ((unsigned long) v24);
        }
        goto L0;
      }
      if ((v19 & 2) && ((v12 + (64 << 20)) < v10))
        v34 = 0;
      else
        v34 = atan(fabs(v33 / v32));
      switch (v19)
      {
        case 0:
        {
          v20 = (double) v34;
          {
            unsigned int v22 = ((unsigned int) v11) + 0x4a2167b5u;
            v22 = (v22 << 1) | (v22 >> 31);
            v22 ^= v22 >> 20;
            v22 = (v22 < ((unsigned int) v11)) ? (v22 - ((unsigned int) v11)) : (((unsigned int) v11) ^ v22);
            v22 = v22 * 0x2f1ccda9u;
            for (unsigned int v13 = 0; v13 < 7u; v13++)
              v22 = (v22 * 0xf6c560du) + (v22 >> 2);

            v22 = (v22 << 12) | (v22 >> 20);
            for (unsigned int v14 = 0; v14 < 7u; v14++)
              v22 = (v22 * 0xcb683b5fu) + (v22 >> 7);

            v22 = v22 ^ (((unsigned int) v11) + 0x4bc6bd98u);
            v22 = v22 & (((unsigned int) v11) + 0x7abc9d9cu);
            v1 = v1 ^ ((unsigned long) v22);
          }
          goto L0;
        }

        case 1:
        {
          v20 = (double) (-v34);
          goto L0;
        }

        case 2:
        {
          v20 = (double) (d_b51c8acfac_2 - (v34 - d_b51c8acfac_1));
          goto L0;
        }

        default:
        {
          v20 = (double) ((v34 - d_b51c8acfac_1) - d_b51c8acfac_2);
          goto L0;
        }

      }

    }
    L0:
    ;

  }
  {
    unsigned long v25 = ((unsigned long) v3) + 0xd39404ee5f40b6cul;
    if (v25 & (((unsigned long) 1) << 16))
      v25 = v25 * 0x76e1d930c388d7ful;
    else
      v25 = v25 ^ 0x61ac16d2b330330eul;
    v25 = v25 - (((unsigned long) v11) + 0x6ab5309f242a6e53ul);
    v25 ^= v25 << 26;
    v25 ^= v25 >> 47;
    v25 ^= v25 >> 23;
    v25 ^= v25 << 44;
    v4 = v4 + ((unsigned long) v25);
  }
  if ((v4 & 0xff) == 131)
  {
    return (int) v4;
  }
  {
    unsigned long v28 = ((unsigned long) v2) + 0x1a38ce399ca5f57dul;
    v28 = (v28 < ((unsigned long) v6)) ? (v28 - ((unsigned long) v6)) : (((unsigned long) v6) - v28);
    v28 = v28 & (((unsigned long) v11) ^ 0x39398759d0b583e2ul);
    if (v28 & (((unsigned long) 1) << 21))
      v28 = v28 * 0xf56afec309ac7e05ul;
    else
      v28 = v28 ^ 0x2b5419450a103295ul;
    v28 = v28 ^ (((unsigned long) v1) + 0xbe40ad89a041c671ul);
    v7 = v7 + ((unsigned long) v28);
  }
  if ((v7 & 0xff) == 64)
  {
    return (int) v7;
  }
  if (v20 == 0)
  {
    {
      v21 = (int) v20;
      goto L1;
    }
  }
  if (!(v9 <= (0x7f + 23)))
  {
    v21 = 2;
    goto L1;
  }
  if (v11 & ((1 << ((0x7f + 23) - v9)) - 1))
  {
    v21 = 0;
    goto L1;
  }
  if (v11 & (1 << ((0x7f + 23) - v9)))
  {
    v21 = 1;
    goto L1;
  }
  {
    unsigned int v26 = ((unsigned int) v4) - 0xf957ac47u;
    v26 = v26 | (((unsigned int) v3) + 0x80d11eb7u);
    v26 = (v26 << 1) | (v26 >> 31);
    v26 ^= v26 >> 22;
    v26 = (v26 << 7) | (v26 >> 25);
    if (v26 & (((unsigned int) 1) << 5))
      v26 = v26 * 0xea765739u;
    else
      v26 = v26 ^ 0xd627db98u;
    v5 = v5 ^ ((unsigned long) v26);
  }
  if ((v5 & 0xff) == 55)
  {
    return (int) v5;
  }
  {
    v21 = 2;
    goto L1;
  }
  L1:
  return (v21 ^ ((int) v1)) + ((int) v3);

  {
    unsigned int v27 = ((unsigned int) v5) + 0xb1089ccfu;
    v27 = v27 * 0x22f2c7edu;
    v27 = v27 * 0xf3f3cb61u;
    v27 ^= v27 >> 25;
    v27 = (v27 < ((unsigned int) v3)) ? (v27 - ((unsigned int) v3)) : (((unsigned int) v3) - v27);
    v6 = v6 - ((unsigned long) v27);
  }
  if ((v6 & 0xff) == 15)
  {
    return (int) v6;
  }
}

