inline static void fn_7abf6afa4f_1(t10 *v0, int v1, const t1 *v2)
{
  v0->f22[v1 - 1] = v2;
}

inline static void fn_7abf6afa4f_6(t72 *v0, int v1, const t1 *v2)
{
  fn_7abf6afa4f_1(&v0->f115, v1, v2);
}

inline static void fn_7abf6afa4f_7(t72 *v0, t60 v1)
{
  v0->f125 = v1;
}

inline static void fn_7abf6afa4f_8(t72 *v0, const t64 *v1, t66 v2)
{
  v0->f126 = v2;
  v0->f127 = v1;
}

inline static void fn_7abf6afa4f_9(t91 *v0, unsigned int v2, unsigned int v1)
{
  v0->f177 = v2;
  v0->f178 = v1;
}

inline static void fn_7abf6afa4f_11(t91 *v0, const t70 **v1)
{
  v0->f198 = v1;
}

inline static void fn_7abf6afa4f_12(t91 *v0, int v1, const t1 *v2)
{
  fn_7abf6afa4f_1(&v0->f115, v1, v2);
}

inline static void fn_7abf6afa4f_13(t91 *v0, t56 v1)
{
  v0->f206 = v1;
}

inline static void fn_7abf6afa4f_14(t91 *v0, t56 v1)
{
  v0->f207 = v1;
}

inline static void fn_7abf6afa4f_15(t91 *v0, t56 v1)
{
  v0->f208 = v1;
}

inline static const t64 *fn_7abf6afa4f_21(t91 *v0)
{
  return v0->f127;
}

inline static t60 fn_7abf6afa4f_23(t91 *v0)
{
  return v0->f224;
}

inline static t66 fn_7abf6afa4f_25(t91 *v0)
{
  return v0->f126;
}

void fn_7abf6afa4f(t92 *v1, t72 *v14, const t69 *v11, size_t v12)
{
  long double v9 = 0;
  int v8 = 0;
  static const uint16_t v10[] = {0xCCA9, 0xCCA8, 0xC02B, 0xC02F, 0xC02C, 0xC030, 0xC0AC, 0xC0AD, 0xC0AE, 0xC0AF, 0xC023, 0xC027, 0xC024, 0xC028, 0xC009, 0xC013, 0xC00A, 0xC014, 0xC02D, 0xC031, 0xC02E, 0xC032, 0xC025, 0xC029, 0xC026, 0xC02A, 0xC004, 0xC00E, 0xC005, 0xC00F, 0x009C, 0x009D, 0xC09C, 0xC09D, 0xC0A0, 0xC0A1, 0x003C, 0x003D, 0x002F, 0x0035, 0xC008, 0xC012, 0xC003, 0xC00D, 0x000A};
  static const t1 *v2[] = {&d_7abf6afa4f_1, &d_7abf6afa4f_2, &d_7abf6afa4f_3, &d_7abf6afa4f_4, &d_7abf6afa4f_5, &d_7abf6afa4f_6};
  unsigned int v4;
  fn_7abf6afa4f_26(v1);
  fn_7abf6afa4f_9(&v1->f244, 0x0301, 0x0303);
  fn_7abf6afa4f_5(v14, &d_7abf6afa4f_4, v11, v12);
  fn_7abf6afa4f_10(&v1->f244, v10, (sizeof(v10)) / (sizeof(v10[0])));
  fn_7abf6afa4f_27(v1);
  fn_7abf6afa4f_22(&v1->f244);
  fn_7abf6afa4f_24(&v1->f244);
  {
    const char *v5 = (const char *) v14;
    const char *v7 = (const char *) v1;
    {
      {
        for (; ((*v5) == (*v7)) && (*v5);)
        {
          ;
          v5++, v7++;
        }

      }
      {
        v8 = (int) ((*((unsigned char *) v5)) - (*((unsigned char *) v7)));
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v8 == 6)
  {
    return;
  }
  {
    long double v13 = (long double) v12;
    const long double *v0 = (const long double *) v14;
    unsigned int v6 = (int) v12;
    {
      long double v15;
      v6 -= 1;
      v15 = v13 + (*(v0++));
      do
      {
        v15 = (v15 * v13) + (*(v0++));
      }
      while (--v6);
      {
        v9 = (long double) v15;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v9 < 1)
  {
    return;
  }
  fn_7abf6afa4f_7(v14, fn_7abf6afa4f_23(&v1->f244));
  fn_7abf6afa4f_8(v14, fn_7abf6afa4f_21(&v1->f244), fn_7abf6afa4f_25(&v1->f244));
  for (v4 = 1; v4 < 6; v4++)
  {
    const t1 *v3;
    v3 = v2[v4 - 1];
    fn_7abf6afa4f_12(&v1->f244, v4, v3);
    fn_7abf6afa4f_6(v14, v4, v3);
  }

  fn_7abf6afa4f_11(&v1->f244, &v14->f7);
  fn_7abf6afa4f_13(&v1->f244, &fn_7abf6afa4f_2);
  fn_7abf6afa4f_14(&v1->f244, &fn_7abf6afa4f_3);
  fn_7abf6afa4f_15(&v1->f244, &fn_7abf6afa4f_4);
  fn_7abf6afa4f_16(&v1->f244);
  fn_7abf6afa4f_20(&v1->f244);
  fn_7abf6afa4f_17(&v1->f244);
  fn_7abf6afa4f_18(&v1->f244);
  fn_7abf6afa4f_19(&v1->f244);
}

