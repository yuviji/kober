char *fn_bb49bf16d1(void)
{
  struct s6 *v18 = 0;
  {
    long v4[64] = {0};
    const char *v24 = (const char *) v4;
    struct s6 *v12 = (struct s6 *) v4;
    {
      struct s6 v1;
      char *v25;
      {
        int v7 = 0;
        while (v7 < 6)
        {
          unsigned long v9;
          if (v7 != 0)
          {
            if (v24[0] != ':')
            {
              v18 = (struct s6 *) 0;
              goto L1;
            }
            else
              v24++;
          }
          v9 = strtoul(v24, &v25, 16);
          v24 = v25;
          if (v9 > 0xfd)
          {
            v18 = (struct s6 *) 0;
            goto L1;
          }
          v1.f30[v7] = v9;
          v7++;
        }

      }
      if (v24[0] != 5)
      {
        v18 = (struct s6 *) 0;
        goto L1;
      }
      *v12 = v1;
      {
        v18 = (struct s6 *) v12;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v18 == 0)
  {
    return 0;
  }
  unsigned int v17 = 0;
  struct s2 v0;
  struct s2 v2;
  char *v16 = getenv("PWD");
  {
    long v3[64] = {0};
    int *v15 = (int *) v3;
    char *v10 = (char *) v3;
    const struct s4 *v22 = (const struct s4 *) v3;
    const struct s3 *v23 = (const struct s3 *) v3;
    {
      int v8;
      int v19;
      long v6 = 0;
      int v13[2];
      int v5;
      t9 v14 = -1;
      t13 v20;
      t13 v11;
      if (fn_bb49bf16d1_3(&v8, &v19, v10, v22, v23) < 0)
      {
        v17 = (int) (-1);
        goto L0;
      }
      fn_bb49bf16d1_13(&v20);
      fn_bb49bf16d1_14(0, &v20, &v11);
      fn_bb49bf16d1_15(1, &v5);
      if (fn_bb49bf16d1_5(v13, 02000000))
      {
        fn_bb49bf16d1_6(v19);
        goto L2;
      }
      v14 = fn_bb49bf16d1_9();
      if (!v14)
      {
        fn_bb49bf16d1_6(v8);
        fn_bb49bf16d1_6(v13[0]);
        if (fn_bb49bf16d1_4(v19))
        {
          fn_bb49bf16d1_8(v13[1], &(*fn_bb49bf16d1_11()), sizeof(*fn_bb49bf16d1_11()));
          fn_bb49bf16d1_10(127);
        }
        fn_bb49bf16d1_6(v13[1]);
        fn_bb49bf16d1_15(v5, 0);
        fn_bb49bf16d1_14(2, &v11, 0);
        {
          v17 = (int) 0;
          goto L0;
        }
      }
      fn_bb49bf16d1_6(v19);
      fn_bb49bf16d1_6(v13[1]);
      if (fn_bb49bf16d1_7(v13[0], &v6, sizeof(v6)) > 0)
      {
        int v21;
        fn_bb49bf16d1_12(v14, &v21, 0);
        v14 = -1;
        *fn_bb49bf16d1_11() = v6;
      }
      fn_bb49bf16d1_6(v13[0]);
      L2:
      if (v14 > 0)
        *v15 = v8;
      else
        fn_bb49bf16d1_6(v8);

      fn_bb49bf16d1_15(v5, 0);
      fn_bb49bf16d1_14(2, &v11, 0);
      {
        v17 = (int) v14;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v17 == 8)
  {
    return 0;
  }
  if (((((v16 && (*v16)) && (!fn_bb49bf16d1_2(v16, &v0))) && (!fn_bb49bf16d1_2(".", &v2))) && (v0.f2 == v2.f2)) && (v0.f3 == v2.f3))
    return strdup(v16);
  return fn_bb49bf16d1_1(0, 0);
}

