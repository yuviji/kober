static t2 fn_0ac690ecfb_1(const t1 v0[4])
{
  return (((((t2) v0[0]) << 0) | (((t2) v0[1]) << 8)) | (((t2) v0[2]) << 16)) | (((t2) v0[3]) << 24);
}

static t3 fn_0ac690ecfb_2(const t1 v0[8])
{
  return fn_0ac690ecfb_1(v0) | (((t3) fn_0ac690ecfb_1(v0 + 4)) << 32);
}

static int fn_0ac690ecfb_3(t3 v0)
{
  t3 v1 = (v0 >> 32) | ((t2) v0);
  return (1 & ((v1 - 1) >> 32)) - 1;
}

static t3 fn_0ac690ecfb_4(const t1 v0[16], const t1 v1[16])
{
  return (fn_0ac690ecfb_2(v0 + 0) ^ fn_0ac690ecfb_2(v1 + 0)) | (fn_0ac690ecfb_2(v0 + 8) ^ fn_0ac690ecfb_2(v1 + 8));
}

static t3 fn_0ac690ecfb_5(const t1 v0[32], const t1 v1[32])
{
  return fn_0ac690ecfb_4(v0, v1) | fn_0ac690ecfb_4(v0 + 16, v1 + 16);
}

int fn_0ac690ecfb(const char **v2)
{
  unsigned int v3 = 0;
  {
    const t1 *v0 = (const t1 *) v2;
    const t1 *v1 = (const t1 *) v2;
    {
      {
        v3 = (int) fn_0ac690ecfb_3(fn_0ac690ecfb_5(v0, v1));
        goto L0;
      }
    }
    L0:
    ;

  }
  ;
  unsigned int v4;
  {
    v4 = 3;
    while (((*(*v2)) - '0') < 13U)
    {
      v4 = ((*(*v2)) - '0') + (10 * v4);
      (*v2)++;
    }

  }
  return v4 & ((int) v3);
}

