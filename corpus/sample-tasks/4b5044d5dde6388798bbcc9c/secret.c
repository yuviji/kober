static uint32_t fn_ab3b653541_3(int v0)
{
  int v2 = (v0 < 0x80) ? (v0) : (-(0x100 - v0));
  int v1;
  v1 = v2 - '.';
  if (v2 >= 'A')
  {
    v1 = v2 - ('A' - 12);
    if (v2 >= 'a')
      v1 = v2 - ('a' - 38);
  }
  v1 &= 0x3f;
  return v1;
}

inline static int fn_ab3b653541_4(unsigned char v0)
{
  return ((!v0) || (v0 == '\n')) || (v0 == ':');
}

static uint32_t fn_ab3b653541_5(uint32_t v2)
{
  uint32_t v1;
  uint32_t v3;
  uint32_t v4;
  unsigned int v0;
  v4 = 0;
  v3 = 1;
  v1 = 0x800000;
  for (v0 = 0; v0 < 24; v0++)
  {
    if (v2 & v3)
      v4 |= v1;
    v3 <<= 1;
    v1 >>= 1;
  }

  return v4;
}

static void fn_ab3b653541_6(const unsigned char *v2, unsigned char *v4, uint32_t v0, uint32_t v8, const struct s1 *v1)
{
  uint32_t v3;
  uint32_t v5;
  uint32_t v6;
  uint32_t v7;
  v6 = ((((uint32_t) v2[3]) | (((uint32_t) v2[2]) << 8)) | (((uint32_t) v2[1]) << 16)) | (((uint32_t) v2[0]) << 24);
  v7 = ((((uint32_t) v2[7]) | (((uint32_t) v2[6]) << 8)) | (((uint32_t) v2[5]) << 16)) | (((uint32_t) v2[4]) << 24);
  fn_ab3b653541_2(v6, v7, &v3, &v5, v0, v8, v1);
  v4[0] = v3 >> 24;
  v4[1] = v3 >> 16;
  v4[2] = v3 >> 8;
  v4[3] = v3;
  v4[4] = v5 >> 24;
  v4[5] = v5 >> 16;
  v4[6] = v5 >> 8;
  v4[7] = v5;
}

static char *fn_ab3b653541_7(const char *v0, const char *v1, char *v8)
{
  const unsigned char *v5 = (const unsigned char *) v0;
  const unsigned char *v14 = (const unsigned char *) v1;
  struct s1 v3;
  unsigned char v6[8];
  unsigned char *v9;
  unsigned char *v10;
  uint32_t v2;
  uint32_t v13;
  uint32_t v7;
  uint32_t v11;
  uint32_t v12;
  unsigned int v4;
  v10 = v6;
  while (v10 <= (&v6[(sizeof(v6)) - 1]))
  {
    *(v10++) = (*v5) << 1;
    if (*v5)
      v5++;
  }

  fn_ab3b653541_1(v6, &v3);
  if ((*v14) == '_')
  {
    for (v4 = 1, v2 = 0; v4 < 5; v4++)
    {
      uint32_t v15 = fn_ab3b653541_3(v14[v4]);
      if (d_ab3b653541_1[v15] != v14[v4])
        return (void *) 0;
      v2 |= v15 << ((v4 - 1) * 6);
    }

    if (!v2)
      return (void *) 0;
    for (v4 = 5, v13 = 0; v4 < 9; v4++)
    {
      uint32_t v15 = fn_ab3b653541_3(v14[v4]);
      if (d_ab3b653541_1[v15] != v14[v4])
        return (void *) 0;
      v13 |= v15 << ((v4 - 5) * 6);
    }

    while (*v5)
    {
      fn_ab3b653541_6(v6, v6, 1, 0, &v3);
      v10 = v6;
      while ((v10 <= (&v6[(sizeof(v6)) - 1])) && (*v5))
        *(v10++) ^= (*(v5++)) << 1;

      fn_ab3b653541_1(v6, &v3);
    }

    memcpy(v8, v14, 9);
    v8[9] = '\0';
    v9 = ((unsigned char *) v8) + 9;
  }
  else
  {
    v2 = 25;
    if (fn_ab3b653541_4(v14[0]) || fn_ab3b653541_4(v14[1]))
      return (void *) 0;
    v13 = (fn_ab3b653541_3(v14[1]) << 6) | fn_ab3b653541_3(v14[0]);
    v8[0] = v14[0];
    v8[1] = v14[1];
    v9 = ((unsigned char *) v8) + 2;
  }
  fn_ab3b653541_2(0, 0, &v11, &v12, v2, fn_ab3b653541_5(v13), &v3);
  v7 = v11 >> 8;
  *(v9++) = d_ab3b653541_1[(v7 >> 18) & 0x3f];
  *(v9++) = d_ab3b653541_1[(v7 >> 12) & 0x3f];
  *(v9++) = d_ab3b653541_1[(v7 >> 6) & 0x3f];
  *(v9++) = d_ab3b653541_1[v7 & 0x3f];
  v7 = (v11 << 16) | ((v12 >> 16) & 0xffff);
  *(v9++) = d_ab3b653541_1[(v7 >> 18) & 0x3f];
  *(v9++) = d_ab3b653541_1[(v7 >> 12) & 0x3f];
  *(v9++) = d_ab3b653541_1[(v7 >> 6) & 0x3f];
  *(v9++) = d_ab3b653541_1[v7 & 0x3f];
  v7 = v12 << 2;
  *(v9++) = d_ab3b653541_1[(v7 >> 12) & 0x3f];
  *(v9++) = d_ab3b653541_1[(v7 >> 6) & 0x3f];
  *(v9++) = d_ab3b653541_1[v7 & 0x3f];
  *v9 = 0;
  return v8;
}

inline static void fn_ab3b653541_9(float v0)
{
  volatile float v1;
  v1 = v0;
}

inline static void fn_ab3b653541_10(double v0)
{
  volatile double v1;
  v1 = v0;
}

inline static void fn_ab3b653541_11(long double v0)
{
  volatile long double v1;
  v1 = v0;
}

char *fn_ab3b653541(const char *v3, const char *v11, char *v4)
{
  long double v7 = 0;
  int v6 = 0;
  const char *v14 = "\x80\xff\x80\x01 \x7f\x81\x80\x80\x0d\x0a\xff\x7f \x81 test";
  const char *v15 = "_0.../9Zz";
  const char *v13 = "_0.../9ZzX7iSJNd21sU";
  char v12[21];
  char *v8;
  const char *v5;
  if ((*v11) != '_')
  {
    v15 = "\x80x";
    v13 = "\x80x22/wK52ZKGA";
  }
  {
    const char *v9 = (const char *) v3;
    {
      long v1;
      uint32_t v17 = 0;
      {
        v1 = 0;
        while ((v1 < 36) && (*v9))
        {
          const char *v0 = strchr(d_ab3b653541_2, *v9);
          if (!v0)
            break;
          v17 |= ((uint32_t) (v0 - d_ab3b653541_2)) << v1;
          v1 = v1 + 6, v9++;
        }

      }
      {
        v6 = (long) ((int32_t) v17);
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v6 == 0)
  {
    return 0;
  }
  v8 = fn_ab3b653541_7(v3, v11, v4);
  {
    long double v18 = 35;
    {
      union s2 v16 = {v18};
      unsigned int v2 = v16.f3.f5 & 0x7fff;
      int v10 = v16.f3.f5 >> 15;
      v16.f3.f5 = v2;
      v18 = v16.f2;
      if (v2 < (0x3ff - 1))
      {
        if (v2 < (0x3ff - (64 / 2)))
        {
          if (v2 == 0)
            do
          {
            if ((sizeof((float) v18)) == (sizeof(float)))
            {
              fn_ab3b653541_9((float) v18);
            }
            else
              if ((sizeof((float) v18)) == (sizeof(double)))
            {
              fn_ab3b653541_10((float) v18);
            }
            else
            {
              fn_ab3b653541_11((float) v18);
            }
          }
          while (0);
        }
        else
        {
          v18 = 0.5 * fn_ab3b653541_8((2 * v18) + (((2 * v18) * v18) / (1 - v18)));
        }
      }
      else
      {
        v18 = 0.5 * fn_ab3b653541_8(2 * (v18 / (1 - v18)));
      }
      {
        v7 = (long double) ((v10) ? (-v18) : (v18));
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v7 > 9)
  {
    return 0;
  }
  v5 = fn_ab3b653541_7(v14, v15, v12);
  if ((v5 && (!strcmp(v5, v13))) && v8)
    return v8;
  return (v11[0] == '*') ? ("x") : ("*");
}

