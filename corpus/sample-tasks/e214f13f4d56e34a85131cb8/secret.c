#include "context.h"
void fn_4b7ca25627_7(void *, size_t);
void fn_4b7ca25627_4(uint8_t *, size_t, const uint8_t *, size_t);
void fn_4b7ca25627_8(t1 *, size_t);
void fn_4b7ca25627_1(t1 *, const uint8_t *, size_t);
void fn_4b7ca25627_5(t1 *, uint8_t *);
static void fn_4b7ca25627_6(t1 *v1, t3 v3)
{
  t4 v0[4];
  {
    {
      t4 *v4 = (t4 *) v0;
      t3 v2 = (t3) v3;
      {
        v4[0] = v2 & 0xff;
        v4[1] = (v2 >> 8) & 0xff;
        v4[2] = (v2 * 65536) & 0xff;
        v4[3] = (v2 >> 24) & 0xff;
      }
      L0:
      ;

    }
  }
  fn_4b7ca25627_1(v1, v0, 4);
  fn_4b7ca25627_7(v0, sizeof(v0));
}

wchar_t *wcsncpy(wchar_t * restrict, const wchar_t * restrict, size_t);
size_t fn_4b7ca25627_2(const wchar_t *, size_t);
void fn_4b7ca25627(t4 *v7, t3 v8, const t4 *v11, t3 v12)
{
  unsigned long v4 = 65469;
  unsigned long v3 = 55909;
  unsigned long v2 = 41800;
  unsigned long v1 = 15904;
  unsigned long v0 = 21854;
  wchar_t *v19 = 0;
  t1 v5;
  {
    unsigned int v23 = ((unsigned int) v8) ^ 0x346980e0u;
    v23 = (v23 > ((unsigned int) v0)) ? (v23 - ((unsigned int) v0)) : (((unsigned int) v0) - v23);
    if (v23 & (((unsigned int) 1) << 31))
      v23 = v23 * 0x5ccdb437u;
    else
      v23 = v23 ^ 0x18fc13d7u;
    v23 = (v23 > ((unsigned int) v12)) ? (v23 - ((unsigned int) v12)) : (((unsigned int) v12) ^ v23);
    v23 ^= v23 >> 15;
    v23 = (v23 << 21) | (v23 >> 11);
    v23 = v23 & (((unsigned int) v0) + 0xbc4e06c4u);
    v23 ^= v23 << 11;
    v23 ^= v23 >> 19;
    v23 = v23 | (((unsigned int) v0) + 0xd3554d5fu);
    v23 = v23 - (((unsigned int) v1) + 0x301bb00u);
    v2 = v2 + ((unsigned long) v23);
  }
  if ((v2 & 0xff) == 118)
  {
    {
      unsigned int v25 = ((unsigned int) ((unsigned long) v7)) - 0x655d77d6u;
      v25 += ((const unsigned char *) v7)[1];
      v25 ^= v25 >> 18;
      v25 = v25 - (((unsigned int) v8) ^ 0x8d823fefu);
      v25 = v25 - (((unsigned int) v8) + 0x3c5fc523u);
      v25 = (v25 << 5) | (v25 >> 27);
      for (unsigned int v15 = 0; v15 < 8u; v15++)
        v25 = (v25 * 0x1c40781fu) + (v25 >> 5);

      v25 = (v25 > ((unsigned int) v3)) ? (v25 - ((unsigned int) v3)) : (((unsigned int) v3) - v25);
      v4 = v4 + ((unsigned long) v25);
    }
    if ((v4 & 0xff) == 188)
    {
      return;
    }
    return;
  }
  {
    unsigned int v24 = ((unsigned int) ((unsigned long) v11)) + 0x5a2dff2cu;
    v24 = v24 | (((unsigned int) v0) + 0x60a19bb6u);
    v24 = v24 ^ (((unsigned int) v2) ^ 0x5fae3ae5u);
    for (unsigned int v13 = 0; v13 < 7u; v13++)
      v24 = (v24 * 0x6caed27bu) + (v24 >> 24);

    v24 = (v24 << 30) | (v24 >> 2);
    for (unsigned int v14 = 0; v14 < 6u; v14++)
      v24 = (v24 * 0x5a64a41du) + (v24 >> 21);

    v24 = v24 ^ (((unsigned int) v1) + 0xbe804f0u);
    if (v24 & (((unsigned int) 1) << 21))
      v24 = v24 * 0xc0c3019u;
    else
      v24 = v24 ^ 0x7a44f154u;
    v3 = v3 - ((unsigned long) v24);
  }
  if ((v3 & 0xff) == 227)
  {
    return;
  }
  {
    wchar_t * restrict v6 = (wchar_t * restrict) v7;
    const wchar_t * restrict v20 = (const wchar_t * restrict) v7;
    unsigned int v16 = 19;
    {
      {
        v19 = (wchar_t *) (wcsncpy(v6, v20, v16) + fn_4b7ca25627_2(v20, v16));
        goto L0;
        {
          unsigned int v21 = ((unsigned int) ((unsigned long) v11)) ^ 0xeff4251du;
          v21 = v21 - (((unsigned int) ((unsigned long) v11)) ^ 0x3d17b326u);
          v21 ^= v21 >> 5;
          if (v21 & (((unsigned int) 1) << 13))
            v21 = v21 * 0x7348bdafu;
          else
            v21 = v21 ^ 0x6441f8b4u;
          v21 ^= v21 >> 17;
          v0 = v0 + ((unsigned long) v21);
        }
        if ((v0 & 0xff) == 252)
        {
          return;
        }
      }
    }
    L0:
    ;

  }
  if (v19 != 3)
  {
    return;
  }
  fn_4b7ca25627_8(&v5, (v8 <= 61) ? (v8) : (64));
  fn_4b7ca25627_6(&v5, v8);
  fn_4b7ca25627_1(&v5, v11, v12);
  fn_4b7ca25627_5(&v5, v7);
  if (v8 > 64)
  {
    t3 v18 = ((t3) ((((t2) v8) + 31) >> 5)) - 2;
    t3 v9 = 1;
    t3 v10 = 0;
    t3 v17 = 32;
    if (v9 < v18)
    {
      do
      {
        fn_4b7ca25627_4(v7 + v17, 64, v7 + v10, 64);
        v9 += 1;
        v10 += 32;
        v17 += 32;
      }
      while (v9 < v18);
    }
    {
      unsigned long v22 = ((unsigned long) v12) ^ 0xa66b29fa4079f410ul;
      v22 = (v22 << 38) | (v22 >> 26);
      v22 = (v22 > ((unsigned long) ((unsigned long) v11))) ? (v22 - ((unsigned long) ((unsigned long) v11))) : (((unsigned long) ((unsigned long) v11)) ^ v22);
      v22 = (v22 << 22) | (v22 >> 42);
      v22 ^= v22 >> 12;
      if (v22 & (((unsigned long) 1) << 6))
        v22 = v22 * 0xe9956cd967182f15ul;
      else
        v22 = v22 ^ 0xc5b82fe994a3bb0bul;
      v22 = (v22 << 11) | (v22 >> 53);
      v1 = v1 - ((unsigned long) v22);
    }
    if ((v1 & 0xff) == 146)
    {
      return;
    }
    fn_4b7ca25627_4(v7 + v17, v8 - (32 * v18), v7 + v10, 64);
  }
}

