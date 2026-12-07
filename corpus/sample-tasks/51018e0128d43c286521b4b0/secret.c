int fn_4b1820dddb(int v17, const char *v8, int v3, int v26, const unsigned char *v5, int v6, const unsigned char *v16, unsigned char *v1, unsigned int v2)
{
  int v21;
  int v20 = 0;
  int v19 = 0;
  int v12;
  int v9;
  int v13;
  unsigned char v18[280];
  struct s1 v25;
  {
    const t2 *v23 = (const t2 *) v1;
    int v10 = (int) v26;
    {
      if (v10 < 0)
      {
        {
          v19 = (int) 0;
          goto L0;
        }
      }
      {
        v19 = (int) ((v23[v10 >> 3] >> (v10 & 7)) & 1);
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v19 > 1)
  {
    {
      v21 = (int) v19;
      goto L2;
    }
  }
  size_t v14 = strnlen(v8, 255);
  int v15;
  if (v14 && (v8[v14 - 1] == '.'))
    v14--;
  if (v14 && (v8[v14 - 1] == '.'))
  {
    v21 = -1;
    goto L2;
  }
  v15 = (17 + v14) + (!(!v14));
  if (((((v14 > 253) || (v2 < v15)) || (v17 > 15u)) || (v3 > 255u)) || (v26 > 255u))
  {
    v21 = -1;
    goto L2;
  }
  memset(v18, 0, v15);
  v18[2] = (v17 * 8) + 1;
  v18[3] = 32;
  v18[5] = 1;
  memcpy(((char *) v18) + 13, v8, v14);
  {
    v9 = 13;
    while (v18[v9])
    {
      for (v13 = v9; v18[v13] && (v18[v13] != '.'); v13++)
        ;

      if (((v13 - v9) - 0u) > 62u)
      {
        v21 = -1;
        goto L2;
      }
      v18[v9 - 1] = v13 - v9;
      v9 = v13 + 1;
    }

  }
  v18[v9 + 1] = v26;
  v18[v9 + 3] = v3;
  fn_4b1820dddb_1(0, &v25);
  v12 = v25.f1 + (v25.f1 / 65536UL);
  v12 = v12 & 0xffff;
  v18[0] = v12 / 256;
  {
    const char *v22 = (const char *) v8;
    struct s2 *v7 = (struct s2 *) v8;
    {
      const char *v24 = v22;
      unsigned char *v4 = (void *) v7;
      unsigned long v0[4] = {0};
      char *v27;
      int v11;
      {
        v11 = 0;
        if (v11 < 4)
        {
          do
          {
            v0[v11] = strtoul(v24, &v27, 0);
            if (((v27 == v24) || ((*v27) && ((*v27) != '.'))) || (!((0) ? (isdigit(*v24)) : ((((unsigned int) (*v24)) - '0') < 10))))
            {
              v20 = (int) 0;
              goto L1;
            }
            if (!(*v27))
              break;
            v24 = v27 + 1;
            v11++;
          }
          while (v11 < 4);
        }
      }
      if (v11 == 4)
      {
        v20 = (int) 0;
        goto L1;
      }
      switch (v11)
      {
        case 0:
          v0[1] = v0[0] & 0xffffff;
          v0[0] >>= 24;

        case 1:
          v0[2] = v0[1] & 0xffff;
          v0[1] >>= 16;

        case 2:
          v0[3] = v0[2] & 0xff;
          v0[2] >>= 8;

      }

      for (v11 = 0; v11 < 4; v11++)
      {
        if (v0[v11] > 255)
        {
          v20 = (int) 0;
          goto L1;
        }
        v4[v11] = v0[v11];
      }

      {
        v20 = (int) 1;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v20 > 8)
  {
    {
      v21 = (int) v20;
      goto L2;
    }
  }
  v18[1] = v12;
  memcpy(v1, v18, v15);
  {
    v21 = v15;
    goto L2;
  }
  L2:
  return v21;

}

