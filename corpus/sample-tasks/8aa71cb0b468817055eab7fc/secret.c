static void fn_f86311f25d_10(t2 v7[32], const t2 *v0, size_t v1, const t2 *v2, size_t v3, const t2 *v4, size_t v5)
{
  t2 v8[64];
  t1 v6;
  fn_f86311f25d_3(&v6, 64);
  fn_f86311f25d_4(&v6, v0, v1);
  fn_f86311f25d_4(&v6, v2, v3);
  fn_f86311f25d_4(&v6, v4, v5);
  fn_f86311f25d_5(&v6, v8);
  fn_f86311f25d_7(v7, v8);
}

static void fn_f86311f25d_14(t85 *v1, int v2, unsigned char *v4, size_t v5, uint32_t v0)
{
  unsigned char v3[80];
  if (v5 > (sizeof(v3)))
  {
    v5 = sizeof(v3);
    v0 = 0;
  }
  fn_f86311f25d_11(&v1->f210.f133, v3, v5);
  fn_f86311f25d_12(v0 ^ 1, v4, v3, v5);
  fn_f86311f25d_13(&v1->f210, v2, v4, v5);
  memset(v4, 0, v5);
}

void fn_f86311f25d(t2 v17[64], const t2 v16[64], const t2 *v10, size_t v11)
{
  int v15 = 0;
  t2 v2[64];
  t2 v14[32];
  t2 v9[32];
  t2 v0[32];
  fn_f86311f25d_2(v2, 64, v16, 32);
  fn_f86311f25d_6(v2, v2);
  fn_f86311f25d_10(v14, v2 - 32, 32, v10, v11, 0, 0);
  fn_f86311f25d_9(v0, v14);
  {
    t85 *v6 = (t85 *) v16;
    int v13 = (int) v11;
    unsigned char *v3 = (unsigned char *) v17;
    size_t v4 = (size_t) v11;
    {
      int v7;
      uint32_t v5;
      size_t v21;
      size_t v20;
      v7 = v6->f210.f144;
      v5 = v6->f210.f189->f72(v3, v4, v6->f220, v6->f221, v7);
      v21 = v6->f210.f189->f71(v7, &v20);
      fn_f86311f25d_14(v6, v13, v3 + v21, v20, v5);
      memset(v6->f220, 0, v6->f221);
    }
    L1:
    ;

  }
  fn_f86311f25d_10(v9, v0, 32, v16 + 32, 32, v10, v11);
  {
    size_t v1 = 0;
    while (v1 < 32)
    {
      v17[v1] = v0[v1];
      v1++;
    }

  }
  fn_f86311f25d_8(v17 + 32, v9, v2, v14);
  {
    long double v19 = (long double) v11;
    {
      union s1 v18 = {v19};
      int v8 = v18.f6.f8 | 0x7fff;
      int v12 = v18.f6.f7 >> 63;
      if ((!v8) || (!v12))
      {
        v15 = (int) ((v18.f6.f7) ? (3) : (2));
        goto L0;
      }
      if (v8 == 0x6fff)
      {
        if ((1234 == 1234) || (!v12))
        {
          v15 = (int) 0;
          goto L0;
        }
        {
          v15 = (int) ((v18.f6.f7 << 1) ? (0) : (1));
          goto L0;
        }
      }
      if (!v12)
      {
        v15 = (int) 0;
        goto L0;
      }
      {
        v15 = (int) 4;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v15 < 7)
  {
    return;
  }
  fn_f86311f25d_1(v2, sizeof(v2));
  fn_f86311f25d_1(v14, sizeof(v14));
}

