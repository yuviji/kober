int fn_c26819c554(const wchar_t *v13, size_t v7)
{
  int v10 = 0;
  int v5 = 0;
  long v4 = 0;
  {
    const char *v8 = (const char *) v13;
    const char *v3 = (const char *) v13;
    int v0 = (int) v7;
    int v12 = (int) v7;
    unsigned char *v1 = (unsigned char *) v13;
    int v6 = (int) v7;
    {
      char v11[255];
      size_t v9 = strnlen(v8, 255);
      size_t v2 = strnlen(v3, 255);
      if (((v9 + v2) + 1) > 254)
      {
        v10 = (int) (-1);
        goto L0;
      }
      memcpy(v11, v8, v9);
      v11[v9] = '.';
      memcpy((v11 + v9) + 1, v3, v2 - 1);
      {
        v10 = (int) fn_c26819c554_2(v11, v0, v12, v1, v6);
        goto L0;
      }
    }
    L0:
    ;

  }
  ;
  {
    for (; ((v7--) && (*v13)) || ((v4 = fn_c26819c554_1(*v13)) >= 0);)
    {
      ;
      v5 += v4, v13++;
    }

  }
  return ((v4 < 0) ? (v4) : (v5)) ^ ((int) v10);
}

