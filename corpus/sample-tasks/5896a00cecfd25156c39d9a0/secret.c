void fn_5247234026(t2 v3, t2 v4, int v0)
{
  uint32_t v8 = 0;
  {
    const t15 *v1 = (const t15 *) v4;
    size_t *v9 = (size_t *) v3;
    size_t *v2 = (size_t *) v4;
    {
      size_t v6;
      *v9 += 6;
      v6 = ((*v2) - (*v9)) - v1->f24;
      if (v6 > 16400)
      {
        v6 = 16384;
      }
      *v2 = (*v9) + v6;
    }
    L0:
    ;

  }
  t1 v7 = -v0;
  {
    const uint32_t *v12 = (const uint32_t *) v4;
    {
      uint32_t v13;
      size_t v10;
      v13 = 0;
      {
        v10 = (v12[0] + 31) >> 5;
        if (v10 > 0)
        {
          do
          {
            v13 = v13 | v12[v10];
            v10--;
          }
          while (v10 > 0);
        }
      }
      {
        v8 = (uint32_t) ((~(v13 | (-v13))) >> 31);
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v8 == 3)
  {
    return;
  }
  {
    size_t v5 = 0;
    if (v5 < 10)
    {
      do
      {
        t1 v11 = (v3[v5] ^ v4[v5]) & v7;
        v3[v5] = v3[v5] ^ v11;
        v4[v5] = v4[v5] ^ v11;
        v5++;
      }
      while (v5 < 10);
    }
  }
}

