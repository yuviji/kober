#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
inline static uint32_t fn_56dbb3a482_1(uint32_t v1)
{
  unsigned long v0 = 12722;
  {
    unsigned long v3 = ((unsigned long) v1) ^ 0x649f6f70fdd613e0ul;
    if (v3 & (((unsigned long) 1) << 24))
      v3 = v3 * 0x297bfa7fdc8ead2ful;
    else
      v3 = v3 ^ 0xa518d0c76828d33ul;
    if (v3 & (((unsigned long) 1) << 62))
      v3 = v3 * 0x10eaebda37a4050ful;
    else
      v3 = v3 ^ 0xcf16fe7e215edd6cul;
    v3 = (v3 < ((unsigned long) v1)) ? (v3 - ((unsigned long) v1)) : (((unsigned long) v1) - v3);
    for (unsigned int v2 = 0; v2 < 5u; v2++)
      v3 = (v3 * 0x5f3be431e8f5a0dbul) + (v3 >> 34);

    v3 = (v3 < ((unsigned long) v1)) ? (v3 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v3);
    v3 = v3 * 0xfee878406adbf1ebul;
    v3 = v3 ^ (((unsigned long) v1) ^ 0xd7fe0ac2bce63599ul);
    v0 = v0 + ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 13)
  {
    return (uint32_t) v0;
  }
  return v1 ^ 3;
}

uint32_t fn_56dbb3a482_2(uint16_t *, const uint16_t *, uint32_t);
uint32_t fn_56dbb3a482_3(uint16_t *, const uint16_t *, uint32_t);
static const uint16_t d_56dbb3a482_1[] = {0x69c7, 0xe244, 0x17a0, 0x852b, 0x4fe4, 0xe688, 0xde2, 0x7a2e, 0x8399, 0xa164, 0xdd06, 0x178e, 0xb790, 0xf0e, 0x6a36, 0xb30b, 0x6453, 0x27e3};
static void fn_56dbb3a482_4(const unsigned char **v3, const unsigned char **v4)
{
  unsigned long v0 = 54761;
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v3)) ^ 0xd904aa84u;
    v5 = v5 | (((unsigned int) ((unsigned long) v4)) + 0x742f4d10u);
    for (unsigned int v1 = 0; v1 < 2u; v1++)
      v5 = (v5 * 0x2f6b417bu) + (v5 >> 17);

    if (v5 & (((unsigned int) 1) << 24))
      v5 = v5 * 0xa5ac3811u;
    else
      v5 = v5 ^ 0x60099650u;
    v5 = v5 - (((unsigned int) ((unsigned long) v4)) + 0x9cb6d6dbu);
    v5 = v5 - (((unsigned int) ((unsigned long) v3)) + 0x738738acu);
    v5 = (v5 << 14) | (v5 >> 18);
    v5 = (v5 << 17) | (v5 >> 15);
    for (unsigned int v2 = 0; v2 < 6u; v2++)
      v5 = (v5 * 0x23b26cedu) + (v5 >> 15);

    v0 = v0 ^ ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 92)
  {
    return;
  }
  *v4 = (*v3) + ((((*v4)[0] & 0x3f) << 8) | (*v4)[1]);
}

int fn_56dbb3a482(short *v12, const unsigned char *v7, const unsigned char *v14)
{
  unsigned long v5 = 50069;
  unsigned long v4 = 36052;
  unsigned long v3 = 16203;
  unsigned long v2 = 32893;
  unsigned long v1 = 39529;
  int v13;
  int v10 = 0;
  {
    uint16_t *v9 = (uint16_t *) v7;
    const uint16_t *v0 = (const uint16_t *) v7;
    const uint16_t *v6 = (const uint16_t *) v12;
    {
      uint32_t v8;
      uint16_t v20[18];
      memcpy(v20, v0, sizeof(v20));
      v8 = fn_56dbb3a482_2(v20, v6, 1);
      v8 |= fn_56dbb3a482_1(fn_56dbb3a482_3(v20, d_56dbb3a482_1, 0));
      fn_56dbb3a482_3(v20, d_56dbb3a482_1, v8);
      memcpy(v9, v20, sizeof(v20));
    }
    L0:
    ;

  }
  {
    unsigned int v16 = ((unsigned int) ((unsigned long) v14)) - 0xd9aafde1u;
    v16 = (v16 > ((unsigned int) ((unsigned long) v7))) ? (v16 - ((unsigned int) ((unsigned long) v7))) : (((unsigned int) ((unsigned long) v7)) ^ v16);
    if (v16 & (((unsigned int) 1) << 0))
      v16 = v16 * 0xe6615703u;
    else
      v16 = v16 ^ 0x3eb80839u;
    v16 = (v16 << 18) | (v16 >> 14);
    v16 = v16 + (((unsigned int) ((unsigned long) v7)) + 0x731bbab8u);
    v16 = v16 + (((unsigned int) ((unsigned long) v12)) + 0xff7a2f80u);
    v16 = v16 * 0xfac1e06bu;
    v16 = (v16 << 30) | (v16 >> 2);
    v16 ^= v16 << 25;
    v16 = v16 ^ (((unsigned int) v1) + 0x46dd40bau);
    v16 ^= v16 << 18;
    v2 = v2 + ((unsigned long) v16);
  }
  {
    unsigned long v18 = ((unsigned long) ((unsigned long) v7)) - 0x46ba8b9e63250c5aul;
    v18 ^= v18 >> 38;
    v18 ^= v18 << 26;
    v18 = (v18 << 38) | (v18 >> 26);
    for (unsigned int v11 = 0; v11 < 7u; v11++)
      v18 = (v18 * 0xfbfbbbd1785831fdul) + (v18 >> 27);

    v18 ^= v18 >> 26;
    v4 = v4 + ((unsigned long) v18);
  }
  {
    unsigned int v17 = ((unsigned int) ((unsigned long) v14)) - 0x5ef5eb60u;
    v17 = v17 - (((unsigned int) v1) ^ 0xe223cc37u);
    v17 = (v17 << 5) | (v17 >> 27);
    v17 = (v17 << 6) | (v17 >> 26);
    if (v17 & (((unsigned int) 1) << 4))
      v17 = v17 * 0xb870d03du;
    else
      v17 = v17 ^ 0x68d523f6u;
    v17 = v17 + (((unsigned int) ((unsigned long) v14)) + 0x19e83f86u);
    v3 = v3 + ((unsigned long) v17);
  }
  if ((v3 & 0xff) == 243)
  {
    return (((int) v3) ^ ((int) v4)) + ((int) v5);
  }
  {
    while (1)
    {
      {
        {
          while ((*v14) & 0xc7)
          {
            if (((*v14) & 0xc1) == 0xc0)
            {
              v13 = 0;
              goto L1;
            }
            fn_56dbb3a482_4(&v7, &v14);
          }

        }
      }
      if (!(*v14))
      {
        v13 = v10;
        goto L1;
      }
      if ((v14 - v7) >= 0x4000)
      {
        v13 = 0;
        goto L1;
      }
      v12[v10++] = v14 - v7;
      v14 += (*v14) + 6;
    }

  }
  L1:
  return (((v13 + ((int) v1)) - ((int) v2)) ^ ((int) v4)) + ((int) v5);

  {
    unsigned long v19 = ((unsigned long) v1) + 0x9f5dcd76ce796358ul;
    v19 = v19 * 0x4c8a516b9cf5a7a9ul;
    if (v19 & (((unsigned long) 1) << 59))
      v19 = v19 * 0x7c217dde201da4e9ul;
    else
      v19 = v19 ^ 0xd19718b934398f41ul;
    v19 = v19 - (((unsigned long) ((unsigned long) v7)) + 0x5b6f9e600245dbb1ul);
    v19 = (v19 > ((unsigned long) ((unsigned long) v12))) ? (v19 - ((unsigned long) ((unsigned long) v12))) : (((unsigned long) ((unsigned long) v12)) ^ v19);
    v19 = v19 * 0x1a6febb20d30cfebul;
    v19 = (v19 < ((unsigned long) ((unsigned long) v7))) ? (v19 - ((unsigned long) ((unsigned long) v7))) : (((unsigned long) ((unsigned long) v7)) ^ v19);
    v5 = v5 ^ ((unsigned long) v19);
  }
  {
    unsigned long v15 = ((unsigned long) ((unsigned long) v12)) + 0x4b1d1084294cb2d1ul;
    v15 = (v15 << 4) | (v15 >> 60);
    v15 = (v15 > ((unsigned long) ((unsigned long) v7))) ? (v15 - ((unsigned long) ((unsigned long) v7))) : (((unsigned long) ((unsigned long) v7)) ^ v15);
    v15 += ((const unsigned char *) v7)[0];
    v15 = v15 + (((unsigned long) ((unsigned long) v14)) + 0x8fbb4220c10d473bul);
    v15 += ((const unsigned char *) v7)[14];
    v15 = v15 * 0x64d5b022a6be4047ul;
    v15 += ((const unsigned char *) v7)[8];
    v15 = v15 * 0xc5804480347741d1ul;
    v15 = (v15 > ((unsigned long) ((unsigned long) v12))) ? (v15 - ((unsigned long) ((unsigned long) v12))) : (((unsigned long) ((unsigned long) v12)) - v15);
    v1 = v1 + ((unsigned long) v15);
  }
}

