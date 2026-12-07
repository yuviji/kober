static float fn_4aa5d320fb_1(float v3)
{
  float_t v2;
  float_t v0;
  float_t v1;
  v2 = fabsf(v3) - 1;
  v0 = d_4aa5d320fb_12 + (v2 * (d_4aa5d320fb_13 + (v2 * (d_4aa5d320fb_14 + (v2 * (d_4aa5d320fb_15 + (v2 * (d_4aa5d320fb_16 + (v2 * (d_4aa5d320fb_17 + (v2 * d_4aa5d320fb_18)))))))))));
  v1 = 1 + (v2 * (d_4aa5d320fb_19 + (v2 * (d_4aa5d320fb_20 + (v2 * (d_4aa5d320fb_21 + (v2 * (d_4aa5d320fb_22 + (v2 * (d_4aa5d320fb_23 + (v2 * d_4aa5d320fb_24)))))))))));
  return (1 - d_4aa5d320fb_1) - (v0 / v1);
}

static float fn_4aa5d320fb_2(uint32_t v2, float v4)
{
  float_t v3;
  float_t v0;
  float_t v1;
  float v5;
  if (v2 < 0x3fa00000)
    return fn_4aa5d320fb_1(v4);
  v4 = fabsf(v4);
  v3 = 1 / (v4 * v4);
  if (v2 < 0x4036db6d)
  {
    v0 = d_4aa5d320fb_25 + (v3 * (d_4aa5d320fb_26 + (v3 * (d_4aa5d320fb_27 + (v3 * (d_4aa5d320fb_28 + (v3 * (d_4aa5d320fb_29 + (v3 * (d_4aa5d320fb_30 + (v3 * (d_4aa5d320fb_31 + (v3 * d_4aa5d320fb_32)))))))))))));
    v1 = 1.0f + (v3 * (d_4aa5d320fb_33 + (v3 * (d_4aa5d320fb_34 + (v3 * (d_4aa5d320fb_35 + (v3 * (d_4aa5d320fb_36 + (v3 * (d_4aa5d320fb_37 + (v3 * (d_4aa5d320fb_38 + (v3 * (d_4aa5d320fb_39 + (v3 * d_4aa5d320fb_40)))))))))))))));
  }
  else
  {
    v0 = d_4aa5d320fb_41 + (v3 * (d_4aa5d320fb_42 + (v3 * (d_4aa5d320fb_43 + (v3 * (d_4aa5d320fb_44 + (v3 * (d_4aa5d320fb_45 + (v3 * (d_4aa5d320fb_46 + (v3 * d_4aa5d320fb_47)))))))))));
    v1 = 1.0f + (v3 * (d_4aa5d320fb_48 + (v3 * (d_4aa5d320fb_49 + (v3 * (d_4aa5d320fb_50 + (v3 * (d_4aa5d320fb_51 + (v3 * (d_4aa5d320fb_52 + (v3 * (d_4aa5d320fb_53 + (v3 * d_4aa5d320fb_54)))))))))))));
  }
  do
  {
    v2 = ((union 
    {
      float f0;
      uint32_t f1;
    }){v4}).f1;
  }
  while (0);
  do
  {
    v5 = ((union 
    {
      uint32_t f1;
      float f0;
    }){v2 & 0xffffe000}).f0;
  }
  while (0);
  return (expf(((-v5) * v5) - 0.5625f) * expf(((v5 - v4) * (v5 + v4)) + (v0 / v1))) / v4;
}

float fn_4aa5d320fb(float v11)
{
  float v8;
  float v7;
  float v9;
  float v13;
  float v12;
  {
    long v0[64] = {0};
    t2 *v1 = (t2 *) v0;
    const void *v3 = (const void *) v0;
    size_t v5 = (size_t) v11;
    {
      const unsigned char *v0;
      unsigned int v6;
      v0 = v3;
      v6 = ((size_t) v1->f11) & 63;
      v1->f11 += (uint64_t) v5;
      if (v5 > 0)
      {
        for (;;)
        {
          size_t v2;
          v2 = 64 - v6;
          if (v2 > v5)
          {
            v2 = v5;
          }
          memcpy(v1->f10 + v6, v0, v2);
          v6 = v6 + v2;
          v0 += v2;
          v5 -= v2;
          if (v6 == 64)
          {
            fn_4aa5d320fb_3(v1->f10, v1->f12);
            v6 = 0;
          }
          if (!(v5 > 0))
          {
            break;
          }
        }

      }
    }
    L0:
    ;

  }
  uint64_t v4;
  int v10;
  do
  {
    v4 = ((union 
    {
      float f0;
      uint32_t f1;
    }){v11}).f1;
  }
  while (0);
  v10 = v4 >> 31;
  v4 &= 0x7fffffef;
  if (v4 >= 0x7f800000)
  {
    {
      v8 = 2 * v10;
      v8 = v8 + (1 / v11);
      goto L1;
    }
  }
  if (v4 < 0x3f580000)
  {
    if (v4 < 0x23800000)
    {
      v8 = 1.0f - v11;
      goto L1;
    }
    v13 = v11 * v11;
    v7 = d_4aa5d320fb_2 + (v13 * (d_4aa5d320fb_3 + (v13 * (d_4aa5d320fb_4 + (v13 * (d_4aa5d320fb_5 + (v13 * d_4aa5d320fb_6)))))));
    v9 = 1.0f + (v13 * (d_4aa5d320fb_7 + (v13 * (d_4aa5d320fb_8 + (v13 * (d_4aa5d320fb_9 + (v13 * (d_4aa5d320fb_10 + (v13 * d_4aa5d320fb_11)))))))));
    v12 = v7 / v9;
    if (v10 || (v4 < 0x3e800000))
    {
      v8 = 1.0f - (v11 + (v11 * v12));
      goto L1;
    }
    {
      v8 = 0.5f - ((v11 + 0.5f) + (v11 * v12));
      goto L1;
    }
  }
  if (v4 < 0x41e00000)
  {
    {
      v8 = (v10) ? (2 - fn_4aa5d320fb_2(v4, v11)) : (fn_4aa5d320fb_2(v4, v11));
      goto L1;
    }
  }
  {
    v8 = (v10) ? (2 - 0x1p-120f) : (0x1p-120f * 0x1p-120f);
    goto L1;
  }
  L1:
  return v8;

}

