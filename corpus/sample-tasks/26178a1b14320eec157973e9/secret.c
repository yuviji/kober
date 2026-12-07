inline static uint32_t fn_5cac2e799e_2(uint32_t v0)
{
  return (((v0 >> 24) | ((v0 >> 8) & 0xff00)) | ((v0 << 8) & 0xff0000)) | (v0 << 24);
}

void fn_5cac2e799e(uint16_t *v2, const uint16_t *v0, const uint16_t *v1)
{
  double v7 = 0;
  t1 v6 = 0;
  {
    const char *v5 = (const char *) v1;
    {
      unsigned int v8;
      const unsigned char *v3 = fn_5cac2e799e_5(v5, &v8);
      if (((!v3) || (fn_5cac2e799e_2(*((uint32_t *) v3)) != 0xff88ff89)) || ((20 + fn_5cac2e799e_2(*((uint32_t *) (v3 + 8)))) != v8))
      {
        if (v3)
          fn_5cac2e799e_4((void *) v3, v8);
        *fn_5cac2e799e_3() = 2;
        {
          v6 = (t1) ((t1) (-1));
          goto L0;
        }
      }
      {
        v6 = (t1) ((t1) v3);
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v6 == 0)
  {
    goto L2;
  }
  uint16_t v9[18];
  {
    double v11 = 33;
    int v4 = 24;
    {
      union 
      {
        double f0;
        uint64_t f1;
      } v10;
      double_t v12 = v11;
      if (v4 > 1023)
      {
        v12 *= 0x1p1023;
        v4 -= 1023;
        if (v4 > 1023)
        {
          v12 *= 0x1p1023;
          v4 -= 1023;
          if (v4 > 1023)
            v4 = 991;
        }
      }
      else
        if (v4 < (-1022))
      {
        v12 *= 0x1p-1022 * 0x1p53;
        v4 += 1022 - 53;
        if (v4 < (-1022))
        {
          v12 *= 0x1p-1022 * 0x1p53;
          v4 += 1022 - 53;
          if (v4 < (-1022))
            v4 = -1022;
        }
      }
      v10.f1 = ((uint64_t) (0x3ff + v4)) << 52;
      v11 = v12 * v10.f0;
      {
        v7 = (double) v11;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v7 > 1)
  {
    goto L2;
  }
  fn_5cac2e799e_1(v9, v0, v1, d_5cac2e799e_1, 0x4A1B);
  memcpy(v2, v9, sizeof(v9));
  L2:
  return;

}

