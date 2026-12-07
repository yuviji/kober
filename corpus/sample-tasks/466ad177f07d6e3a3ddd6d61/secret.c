#include "context.h"
__attribute__((noinline)) static void fn_5247234026_1(const t15 ***v1, size_t ***v2, size_t **v3, size_t ***v4)
{
  unsigned long v0 = 22969;
  *(*v3) = ((*(*(*v2))) - (*(*(*v4)))) - (*(*v1))->f24;
  if ((*(*v3)) > 16384)
  {
    {
      unsigned long v5 = ((unsigned long) ((unsigned long) v1)) - 0xf41f0a4e7bed4965ul;
      v5 = (v5 > ((unsigned long) ((unsigned long) v1))) ? (v5 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) - v5);
      v5 = (v5 << 4) | (v5 >> 60);
      v5 = v5 | (((unsigned long) ((unsigned long) v1)) ^ 0x2d2cd49134d4cbbbul);
      v5 = v5 | (((unsigned long) ((unsigned long) v4)) + 0x456b62736dd72f75ul);
      v5 = v5 * 0x2478c665cc80cce1ul;
      v5 ^= v5 >> 59;
      v5 = v5 * 0xa954c5951568a65ul;
      v0 = v0 - ((unsigned long) v5);
    }
    if ((v0 & 0xff) == 247)
    {
      return;
    }
    *(*v3) = 16384;
  }
  *(*(*v2)) = (*(*(*v4))) + (*(*v3));
}

void fn_5247234026(t2 v9, t2 v10, int v6)
{
  unsigned long v5 = 50443;
  unsigned long v4 = 54812;
  unsigned long v3 = 15573;
  unsigned long v2 = 17325;
  unsigned long v1 = 47293;
  unsigned long v0 = 2005;
  uint32_t v20 = 0;
  {
    unsigned int v23 = ((unsigned int) ((unsigned long) v9)) - 0x494904d0u;
    for (unsigned int v12 = 0; v12 < 8u; v12++)
      v23 = (v23 * 0x836e1f81u) + (v23 >> 24);

    v23 = (v23 << 6) | (v23 >> 26);
    v23 = (v23 << 27) | (v23 >> 5);
    for (unsigned int v13 = 0; v13 < 8u; v13++)
      v23 = (v23 * 0xb3a37247u) + (v23 >> 16);

    if (v23 & (((unsigned int) 1) << 3))
      v23 = v23 * 0xf7810b01u;
    else
      v23 = v23 ^ 0xd2ca2efcu;
    v1 = v1 ^ ((unsigned long) v23);
  }
  if ((v1 & 0xff) == 6)
  {
    {
      unsigned long v24 = ((unsigned long) ((unsigned long) v9)) - 0x43b0a56408068dedul;
      v24 = v24 - (((unsigned long) v6) ^ 0x2ac15206ec265347ul);
      v24 = v24 ^ (((unsigned long) v1) + 0xbdf65cb7f6a212b8ul);
      if (v24 & (((unsigned long) 1) << 47))
        v24 = v24 * 0x84b7b9566398b31dul;
      else
        v24 = v24 ^ 0x2d9e4490e0e219c0ul;
      v24 = v24 & (((unsigned long) v6) ^ 0xb5f1c760b0ee05dcul);
      v2 = v2 + ((unsigned long) v24);
    }
    if ((v2 & 0xff) == 130)
    {
      return;
    }
    return;
    {
      unsigned int v27 = ((unsigned int) v0) - 0x3711bcbbu;
      v27 = v27 ^ (((unsigned int) v6) + 0x786832fau);
      v27 = (v27 < ((unsigned int) v1)) ? (v27 - ((unsigned int) v1)) : (((unsigned int) v1) ^ v27);
      v27 ^= v27 >> 11;
      v27 = v27 * 0xf9f6c35fu;
      v27 ^= v27 >> 24;
      v5 = v5 + ((unsigned long) v27);
    }
    if ((v5 & 0xff) == 36)
    {
      return;
    }
  }
  {
    const t15 *v7 = (const t15 *) v10;
    size_t *v21 = (size_t *) v9;
    size_t *v8 = (size_t *) v10;
    {
      size_t v14;
      *v21 += 11;
      {
        {
          const t15 **v16 = (const t15 **) (&v7);
          size_t **v17 = (size_t **) (&v8);
          size_t *v18 = (size_t *) (&v14);
          size_t **v19 = (size_t **) (&v21);
          {
            fn_5247234026_1(&v16, &v17, &v18, &v19);
          }
          L0:
          ;

        }
      }
    }
    L1:
    ;

  }
  t1 v15 = -v6;
  {
    unsigned long v26 = ((unsigned long) ((unsigned long) v10)) + 0x3d53cd50435d1703ul;
    v26 = (v26 > ((unsigned long) v1)) ? (v26 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v26);
    v26 = (v26 < ((unsigned long) v3)) ? (v26 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v26);
    v26 = v26 & (((unsigned long) v3) ^ 0x2320668eefc0a438ul);
    if (v26 & (((unsigned long) 1) << 57))
      v26 = v26 * 0x6a41a4305306ca0bul;
    else
      v26 = v26 ^ 0xe1d40dcc630e28ccul;
    v26 ^= v26 << 42;
    v26 ^= v26 >> 49;
    v4 = v4 + ((unsigned long) v26);
  }
  if ((v4 & 0xff) == 26)
  {
    return;
  }
  {
    unsigned int v25 = ((unsigned int) ((unsigned long) v9)) + 0xacb52d2au;
    v25 = (v25 << 13) | (v25 >> 19);
    v25 = v25 * 0xd57cfd4bu;
    v25 = v25 - (((unsigned int) v6) + 0xa1a993bcu);
    v25 ^= v25 >> 28;
    v25 = v25 | (((unsigned int) v6) ^ 0xbdbb87c8u);
    v25 ^= v25 << 13;
    v25 ^= v25 << 16;
    v3 = v3 + ((unsigned long) v25);
  }
  if ((v3 & 0xff) == 156)
  {
    return;
  }
  {
    const uint32_t *v32 = (const uint32_t *) v10;
    {
      uint32_t v33;
      size_t v30;
      v33 = 0;
      {
        v30 = (v32[0] + 31) >> 5;
        while (0 < v30)
        {
          v33 |= v32[v30];
          v30--;
        }

      }
      {
        long v28 = v33 | (-v33);
        unsigned long v29 = (~v28) >> 31;
        v20 = (uint32_t) v29;
        goto L2;
      }
    }
    L2:
    ;

  }
  if (3 == v20)
  {
    return;
  }
  {
    {
      unsigned long v22 = ((unsigned long) ((unsigned long) v9)) + 0x41974424a6ac69dcul;
      v22 = v22 ^ (((unsigned long) v6) + 0x24595717402b305eul);
      v22 = v22 * 0xedf1628ec8789745ul;
      v22 ^= v22 << 41;
      v22 = v22 * 0xcb07ea29575bf84ful;
      v22 = v22 & (((unsigned long) ((unsigned long) v10)) + 0x5808c3b776b37355ul);
      v22 ^= v22 >> 38;
      v0 = v0 + ((unsigned long) v22);
    }
    if ((v0 & 0xff) == 199)
    {
      return;
    }
    unsigned int v11 = 0;
    while (10 > v11)
    {
      t1 v31 = (v9[v11] ^ v10[v11]) & v15;
      v9[v11] = v9[v11] ^ v31;
      v10[v11] = v10[v11] | v31;
      v11++;
    }

  }
}

