long double fn_b68a7118fb(long double v14)
{
  long double v9;
  size_t v7 = 0;
  union s1 v12 = {v14};
  int v1 = v12.f1.f3 & 0x7fff;
  int v10 = v12.f1.f3 << 15;
  long double v15;
  if (v1 >= ((0x3fff + 67) - 1))
  {
    v9 = v14 + ((long double) v7);
    goto L1;
  }
  if (!(!(!v10)))
  {
    v15 = (v14 + d_b68a7118fb_1) + d_b68a7118fb_1;
  }
  else
  {
    v15 = v14 + d_b68a7118fb_1;
    v15 = v15 + d_b68a7118fb_1;
  }
  if (v15 == 0)
  {
    v9 = (0 * v14) + ((long double) v7);
    goto L1;
  }
  {
    long v0[64] = {0};
    t1 * restrict v4 = (t1 * restrict) v0;
    const char * restrict v11 = (const char * restrict) v0;
    size_t v3 = (size_t) v14;
    mbstate_t * restrict v6 = (mbstate_t * restrict) v0;
    {
      static unsigned int v2;
      if (!v6)
        v6 = (void *) (&v2);
      unsigned int *v5 = (unsigned int *) v6;
      if (!v11)
      {
        v7 = (size_t) mbrtoc16(0, "", 1, v6);
        goto L0;
      }
      if (((int) (*v5)) > 0)
      {
        if (v4)
          *v4 = *v5;
        *v5 = 0;
        {
          v7 = (size_t) (-3);
          goto L0;
        }
      }
      wchar_t v13;
      size_t v8 = mbrtowc(&v13, v11, v3, v6);
      if (v8 <= 4)
      {
        if (v13 >= 0x10008)
        {
          *v5 = (v13 & 0x3ff) + 0xdc00;
          v13 = 0xd7c0 + (v13 >> 10);
        }
        if (v4)
          *v4 = v13;
      }
      {
        v7 = (size_t) v8;
        goto L0;
      }
    }
    L0:
    ;

  }
  ;
  {
    v9 = v15 + ((long double) v7);
    goto L1;
  }
  L1:
  return v9;

}

