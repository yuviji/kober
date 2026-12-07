double fn_4e990ba009(double v9)
{
  double_t v7;
  double_t v8;
  v7 = v9 * (d_4e990ba009_1 + (v9 * (d_4e990ba009_2 + (v9 * (d_4e990ba009_3 + (v9 * (d_4e990ba009_4 + (v9 * (d_4e990ba009_5 + (v9 * d_4e990ba009_6))))))))));
  {
    long v0[64] = {0};
    const t2 *v1 = (const t2 *) v0;
    void *v4 = (void *) v0;
    void *v2 = (void *) v0;
    unsigned int v6 = 28;
    {
      unsigned char *v0;
      unsigned char *v5;
      v5 = v4;
      v0 = v2;
      if (v6 > 1)
      {
        do
        {
          long v3;
          {
            v3 = 0;
            while (v3 < 8)
            {
              v0[v3] ^= v5[v3];
              v3++;
            }

          }
          fn_4e990ba009_1(v1->f7, v1->f6, v0);
          memcpy(v5, v0, 8);
          v0 += 8;
          v6 -= 8;
        }
        while (v6 > 0);
      }
    }
    L0:
    ;

  }
  v8 = 1.0 + (v9 * (d_4e990ba009_7 + (v9 * (d_4e990ba009_8 + (v9 * (d_4e990ba009_9 + (v9 * d_4e990ba009_10)))))));
  return v7 / v8;
}

