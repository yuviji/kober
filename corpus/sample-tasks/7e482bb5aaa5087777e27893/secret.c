void fn_1336342768(long double *v0, long double *v1, long double v4)
{
  uint32_t v2 = 0;
  long double v8;
  long double v9;
  long double v7;
  {
    const uint16_t *v6 = (const uint16_t *) v1;
    uint16_t *v3 = (uint16_t *) v1;
    {
      uint16_t *v10;
      uint32_t v5;
      v10 = v3;
      v3 += 1 + ((v6[0] + 13) >> 4);
      v5 = fn_1336342768_1(v6[1]);
      fn_1336342768_2(v10, d_1336342768_1, sizeof(d_1336342768_1), v6);
      {
        v2 = (uint32_t) fn_1336342768_3(v10, v10, v6, v5, v3);
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v2 > 14)
  {
    return;
  }
  v7 = v4 * (0x1p32L + 1);
  v8 = (v4 - v7) + v7;
  v9 = v4 - v8;
  *v0 = v4 * v4;
  *v1 = (((v8 * v8) + (*v0)) + ((2 * v8) * v9)) + (v9 * v9);
}

