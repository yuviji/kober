float fn_311974d673(float v25)
{
  size_t v19 = 0;
  const float *v15;
  const float *v17;
  float_t v26;
  float_t v18;
  float_t v21;
  uint64_t v11;
  {
    long v0[64] = {0};
    const t2 *v2 = (const t2 *) v0;
    void *v9 = (void *) v0;
    void *v3 = (void *) v0;
    size_t v14 = (size_t) v25;
    {
      unsigned char *v0;
      unsigned char *v10;
      v10 = v9;
      v0 = v3;
      while (v14 > 0)
      {
        unsigned char v24[8];
        int v8;
        memcpy(v24, v0, 8);
        fn_311974d673_1(v2->f7, v2->f6, v0);
        {
          v8 = 0;
          while (v8 < 8)
          {
            v0[v8] ^= v10[v8];
            v8++;
          }

        }
        memcpy(v10, v24, 8);
        v0 += 8;
        v14 = v14 - 8;
      }

    }
    L0:
    ;

  }
  {
    long v1[64] = {0};
    const t4 **v20 = (const t4 **) v1;
    const t3 *v4 = (const t3 *) v1;
    const void *v12 = (const void *) v1;
    size_t v13 = (size_t) v25;
    const t5 *v16 = (const t5 *) v1;
    void *v6 = (void *) v1;
    unsigned int v7 = 31;
    const void *v22 = (const void *) v1;
    size_t v23 = (size_t) v25;
    {
      size_t v5;
      v5 = fn_311974d673_3(v20, v4, v12, v13, v16, v6, v7, v22, v23);
      if (v5 == 0)
      {
        {
          v19 = (size_t) 0;
          goto L1;
        }
      }
      {
        v19 = (size_t) (v5 & (-((size_t) fn_311974d673_2(v6, v5, v16))));
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v19 > 3)
  {
    return (float) v19;
  }
  do
  {
    v11 = ((union 
    {
      float f18;
      uint32_t f19;
    }){v25}).f19;
  }
  while (0);
  v11 &= 0x7fffffff;
  if (v11 >= 0x41000100)
  {
    v15 = d_311974d673_1;
    v17 = d_311974d673_2;
  }
  else
    if (v11 >= 0x409173eb)
  {
    v15 = d_311974d673_3;
    v17 = d_311974d673_4;
  }
  else
    if (v11 >= 0x4036d917)
  {
    v15 = d_311974d673_5;
    v17 = d_311974d673_6;
  }
  else
  {
    v15 = d_311974d673_7;
    v17 = d_311974d673_8;
  }
  v26 = 1.0f / (v25 * v25);
  v18 = v15[0] + (v26 * (v15[1] + (v26 * (v15[2] + (v26 * (v15[3] + (v26 * (v15[4] + (v26 * v15[5])))))))));
  v21 = 1.0f + (v26 * (v17[0] + (v26 * (v17[1] + (v26 * (v17[2] + (v26 * (v17[3] + (v26 * v17[4])))))))));
  return 1.0f + (v18 / v21);
}

