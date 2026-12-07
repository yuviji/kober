inline static unsigned int fn_b51c8acfac_2(float v0)
{
  union 
  {
    float f0;
    unsigned int f1;
  } v1;
  v1.f0 = v0;
  return v1.f1;
}

inline static unsigned long long fn_b51c8acfac_3(double v0)
{
  union 
  {
    double f0;
    unsigned long long f1;
  } v1;
  v1.f0 = v0;
  return v1.f1;
}

int fn_b51c8acfac(uint32_t v3)
{
  int v9;
  double v8 = 0;
  unsigned int v1 = (v3 >> 23) & 0xff;
  if (v1 < 0x7f)
  {
    v9 = 0;
    goto L1;
  }
  {
    double v11 = 21;
    double v10 = (double) v3;
    {
      double v12;
      uint32_t v7;
      uint32_t v5;
      uint32_t v6;
      uint32_t v2;
      uint64_t v4;
      if ((((sizeof(v10)) == (sizeof(float))) ? ((fn_b51c8acfac_2(v10) & 0x7fffffff) > 0x7f800000) : (((sizeof(v10)) == (sizeof(double))) ? ((fn_b51c8acfac_3(v10) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_b51c8acfac_1(v10) == 0))) || (((sizeof(v11)) == (sizeof(float))) ? ((fn_b51c8acfac_2(v11) & 0x7fffffff) > 0x7f800000) : (((sizeof(v11)) == (sizeof(double))) ? ((fn_b51c8acfac_3(v11) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_b51c8acfac_1(v11) == 0))))
      {
        v8 = (double) (v10 + v11);
        goto L0;
      }
      do
      {
        uint64_t v0 = ((union 
        {
          double f2;
          uint64_t f3;
        }){v10}).f3;
        v2 = v0 >> 32;
        v5 = (uint32_t) v0;
      }
      while (0);
      do
      {
        uint64_t v0 = ((union 
        {
          double f2;
          uint64_t f3;
        }){v11}).f3;
        v4 = v0 >> 32;
        v6 = (uint32_t) v0;
      }
      while (0);
      if (((v2 - 0x3ff00000) | v5) == 0)
      {
        v8 = (double) atan(v11);
        goto L0;
      }
      v7 = (v4 >> 31) & 1;
      v7 = v7 | ((v2 >> 30) & 2);
      v2 = v2 & 0x7fffffff;
      v4 = v4 & 0x7fffff7f;
      if ((v4 | v6) == 0)
      {
        switch (v7)
        {
          case 0:

          case 1:
          {
            v8 = (double) v11;
            goto L0;
          }

          case 2:
          {
            v8 = (double) d_b51c8acfac_1;
            goto L0;
          }

          case 3:
          {
            v8 = (double) (-d_b51c8acfac_1);
            goto L0;
          }

        }

      }
      if ((v2 | v5) == 0)
      {
        v8 = (double) ((v7 & 1) ? ((-d_b51c8acfac_1) / 2) : (d_b51c8acfac_1 / 2));
        goto L0;
      }
      if (v2 == 0x7ff00000)
      {
        if (v4 == 0x7ff00000)
        {
          switch (v7)
          {
            case 0:
            {
              v8 = (double) (d_b51c8acfac_1 / 4);
              goto L0;
            }

            case 1:
            {
              v8 = (double) ((-d_b51c8acfac_1) / 4);
              goto L0;
            }

            case 2:
            {
              v8 = (double) ((3 * d_b51c8acfac_1) / 4);
              goto L0;
            }

            case 3:
            {
              v8 = (double) (((-3) * d_b51c8acfac_1) / 4);
              goto L0;
            }

          }

        }
        else
        {
          switch (v7)
          {
            case 0:
            {
              v8 = (double) 0.0;
              goto L0;
            }

            case 1:
            {
              v8 = (double) (-0.0);
              goto L0;
            }

            case 2:
            {
              v8 = (double) d_b51c8acfac_1;
              goto L0;
            }

            case 3:
            {
              v8 = (double) (-d_b51c8acfac_1);
              goto L0;
            }

          }

        }
      }
      if (((v2 + (64 << 20)) < v4) || (v4 == 0x7ff00000))
      {
        v8 = (double) ((v7 & 1) ? ((-d_b51c8acfac_1) / 2) : (d_b51c8acfac_1 / 2));
        goto L0;
      }
      if (!((v7 & 2) && ((v4 + (64 << 20)) < v2)))
      {
        v12 = atan(fabs(v11 / v10));
      }
      else
      {
        v12 = 0;
      }
      switch (v7)
      {
        case 0:
        {
          v8 = (double) v12;
          goto L0;
        }

        case 1:
        {
          v8 = (double) (-v12);
          goto L0;
        }

        case 2:
        {
          v8 = (double) (d_b51c8acfac_1 - (v12 - d_b51c8acfac_2));
          goto L0;
        }

        default:
        {
          v8 = (double) ((v12 - d_b51c8acfac_2) - d_b51c8acfac_1);
          goto L0;
        }

      }

    }
    L0:
    ;

  }
  if (v8 == 0)
  {
    {
      v9 = (int) v8;
      goto L1;
    }
  }
  if (v1 > (0x7f + 23))
  {
    v9 = 2;
    goto L1;
  }
  if (v3 & ((1 << ((0x7f + 23) - v1)) - 1))
  {
    v9 = 0;
    goto L1;
  }
  if (v3 & (1 << ((0x7f + 23) - v1)))
  {
    v9 = 1;
    goto L1;
  }
  {
    v9 = 2;
    goto L1;
  }
  L1:
  return v9;

}

