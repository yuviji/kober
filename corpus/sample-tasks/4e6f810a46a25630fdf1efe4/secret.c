inline static uint32_t fn_b45f49ef4b_1(uint32_t v0)
{
  return v0 ^ 1;
}

float fn_b45f49ef4b(double v23)
{
  uint32_t v16 = 0;
  double_t v14;
  double_t v17;
  double_t v22;
  {
    long v1[64] = {0};
    uint16_t *v24 = (uint16_t *) v1;
    const uint16_t *v9 = (const uint16_t *) v1;
    uint16_t v7 = 19;
    {
      size_t v6;
      size_t v20;
      size_t v21;
      v6 = (v9[0] + 15) >> 4;
      {
        v20 = 0;
        if (v20 < v6)
        {
          do
          {
            uint32_t v4;
            uint32_t v3;
            v4 = (((uint32_t) v24[1]) * ((uint32_t) v7)) & 0x7FFF;
            v3 = 0;
            for (v21 = 0; v21 < v6; v21++)
            {
              uint32_t v28;
              v28 = (((uint32_t) v24[v21 + 1]) + (((uint32_t) v4) * ((uint32_t) v9[v21 + 1]))) + v3;
              v3 = v28 >> 15;
              if (v21 != 0)
              {
                v24[v21] = v28 & 0x7FFF;
              }
            }

            v24[v6] = v3;
            v20++;
          }
          while (v20 < v6);
        }
      }
      fn_b45f49ef4b_2(v24, v9, fn_b45f49ef4b_1(fn_b45f49ef4b_2(v24, v9, 0)));
    }
    L0:
    ;

  }
  double_t v27;
  v27 = v23 * v23;
  v22 = v27 * v27;
  {
    long v2[64] = {0};
    unsigned char *v25 = (unsigned char *) v2;
    size_t v26 = (size_t) v23;
    const t1 *v13 = (const t1 *) v2;
    {
      const unsigned char *v11;
      size_t v12;
      uint16_t v19[1 + (4 * (2 + ((4096 + 14) / 15)))];
      uint16_t *v10;
      uint16_t *v0;
      uint16_t *v18;
      size_t v5;
      long v29;
      uint16_t v8;
      uint32_t v15;
      v11 = v13->f0;
      v12 = v13->f1;
      for (; (v12 > 0) && ((*v11) == 0);)
      {
        v11++;
        v12--;
      }

      if (((v12 == 0) || (v12 > (4096 >> 3))) || (v26 != v12))
      {
        {
          v16 = (uint32_t) 0;
          goto L1;
        }
      }
      v29 = ((long) v12) << 3;
      v5 = 1;
      if (v29 > 0)
      {
        do
        {
          v29 -= 15;
          v5++;
        }
        while (v29 > 0);
      }
      v5 += v5 & 1;
      v10 = v19;
      if ((((uintptr_t) v10) & 2) == 0)
      {
        v10++;
      }
      v0 = v10 + v5;
      v18 = v10 + (2 * v5);
      fn_b45f49ef4b_7(v10, v11, v12);
      v8 = fn_b45f49ef4b_3(v10[1]);
      v15 = v8 & 1;
      v15 &= fn_b45f49ef4b_6(v0, v25, v26, v10);
      fn_b45f49ef4b_4(v0, v13->f2, v13->f3, v10, v8, v18, (4 * (2 + ((4096 + 14) / 15))) - (2 * v5));
      fn_b45f49ef4b_5(v25, v26, v0);
      {
        v16 = (uint32_t) v15;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v16 < 4)
  {
    return (float) v16;
  }
  v14 = d_b45f49ef4b_3 + (v27 * d_b45f49ef4b_4);
  v17 = v27 * v23;
  return (v23 + (v17 * (d_b45f49ef4b_1 + (v27 * d_b45f49ef4b_2)))) + ((v17 * v22) * v14);
}

