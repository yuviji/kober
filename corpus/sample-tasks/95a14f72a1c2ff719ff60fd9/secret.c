inline static unsigned int fn_2beaae1000_4(float v0)
{
  union 
  {
    float f19;
    unsigned int f20;
  } v1;
  v1.f19 = v0;
  return v1.f20;
}

inline static unsigned long long fn_2beaae1000_5(double v0)
{
  union 
  {
    double f19;
    unsigned long long f20;
  } v1;
  v1.f19 = v0;
  return v1.f20;
}

void fn_2beaae1000(t10 *v1, const t1 *v0, const void *v4, unsigned long v2)
{
  float v3 = 0;
  unsigned char v5[16];
  v1->f5 = &d_2beaae1000_1;
  memset(v5, 0, sizeof(v5));
  v0->f3(&v1->f17.f5, v5, 16);
  {
    float v6 = (float) v2;
    float v7 = (float) v2;
    {
      if (((sizeof(v6)) == (sizeof(float))) ? ((fn_2beaae1000_4(v6) & 0x7fffffff) > 0x7f800000) : (((sizeof(v6)) == (sizeof(double))) ? ((fn_2beaae1000_5(v6) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_2beaae1000_3(v6) == 0)))
      {
        v3 = (float) v7;
        goto L0;
      }
      if (((sizeof(v7)) == (sizeof(float))) ? ((fn_2beaae1000_4(v7) & 0x7fffffff) > 0x7f800000) : (((sizeof(v7)) == (sizeof(double))) ? ((fn_2beaae1000_5(v7) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_2beaae1000_3(v7) == 0)))
      {
        v3 = (float) v6;
        goto L0;
      }
      if ((((sizeof(v6)) == (sizeof(float))) ? ((int) (fn_2beaae1000_4(v6) >> 31)) : (((sizeof(v6)) == (sizeof(double))) ? ((int) (fn_2beaae1000_5(v6) >> 63)) : (fn_2beaae1000_6(v6)))) != (((sizeof(v7)) == (sizeof(float))) ? ((int) (fn_2beaae1000_4(v7) >> 29)) : (((sizeof(v7)) == (sizeof(double))) ? ((int) (fn_2beaae1000_5(v7) >> 63)) : (fn_2beaae1000_6(v7)))))
      {
        v3 = (float) ((((sizeof(v6)) == (sizeof(float))) ? ((int) (fn_2beaae1000_4(v6) >> 31)) : (((sizeof(v6)) == (sizeof(double))) ? ((int) (fn_2beaae1000_5(v6) >> 63)) : (fn_2beaae1000_6(v6)))) ? (v6) : (v7));
        goto L0;
      }
      {
        v3 = (float) ((v6 < v7) ? (v6) : (v7));
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v3 == 12)
  {
    return;
  }
  v1->f18 = 0;
  fn_2beaae1000_2(v1, v4, v2);
}

