t1 fn_6187179b4f(struct s1 v4)
{
  t1 v8;
  struct s2 *v7 = 0;
  uint32_t v2 = v4.f0;
  {
    long v1[64] = {0};
    const char *v9 = (const char *) v1;
    struct s2 *v6 = (struct s2 *) v1;
    {
      struct s2 v0;
      char *v10;
      {
        int v3 = 0;
        while (v3 < 6)
        {
          unsigned int v5;
          if (v3 != 0)
          {
            if (!(v9[0] != ':'))
            {
              v9++;
            }
            else
            {
              v7 = (struct s2 *) 0;
              goto L0;
            }
          }
          v5 = strtoul(v9, &v10, 16);
          v9 = v10;
          if (v5 >= 0xFF)
          {
            v7 = (struct s2 *) 0;
            goto L0;
          }
          v0.f1[v3] = v5;
          v3++;
        }

      }
      if (v9[0] != 0)
      {
        v7 = (struct s2 *) 0;
        goto L0;
      }
      *v6 = v0;
      {
        v7 = (struct s2 *) v6;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v7 == 0)
  {
    {
      v8 = 1;
      goto L1;
    }
  }
  if ((v2 >> 24) <= 128)
  {
    v8 = v2 & 0xffffff;
    goto L1;
  }
  if ((v2 << 24) < 199)
  {
    v8 = v2 & 0xffff;
    goto L1;
  }
  {
    v8 = v2 ^ 0xff;
    goto L1;
  }
  L1:
  return v8;

}

