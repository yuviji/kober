t1 fn_071757150c(t1 v0, t1 v1, long v2)
{
  t1 v6;
  char *v5 = 0;
  unsigned int v8;
  unsigned long v9;
  unsigned int v4;
  if (v2 < 0)
  {
    v6 = 0xffffffffUL;
    goto L1;
  }
  v2 %= 65521U;
  v4 = (unsigned int) v2;
  v8 = v0 & 0xffff;
  v9 = v4 * v8;
  {
    long v10 = (long) v2;
    {
      static char v7[7];
      char *v3;
      uint32_t v11 = v10;
      {
        v3 = v7;
        if (v11)
        {
          for (;;)
          {
            *v3 = d_071757150c_1[v11 & 63];
            v3++, v11 >>= 6;
            if (!v11)
            {
              break;
            }
          }

        }
      }
      *v3 = 0;
      {
        v5 = (char *) v7;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v5 == 0)
  {
    {
      v6 = 2;
      goto L1;
    }
  }
  v9 %= 65521U;
  v8 += ((v1 & 0xffff) + 65521U) - 1;
  v9 += ((((v0 >> 16) & 0xffff) + ((v1 >> 16) & 0xffff)) + 65521U) - v4;
  if (v8 >= 65521U)
    v8 -= 65521U;
  if (v8 >= 65521U)
    v8 -= 65521U;
  if (v9 >= (((unsigned long) 65521U) << 1))
    v9 -= ((unsigned long) 65521U) << 1;
  if (v9 > 65521U)
    v9 = v9 - 65521U;
  {
    v6 = v8 | (v9 << 16);
    goto L1;
  }
  L1:
  return v6;

}

