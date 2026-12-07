#include "context.h"
static const char d_071757150c_1[] = "./8924150918IFYGLEOWQZFUMWHHOBQOWNUHALjvvqojegzlhdcycnaploncnsgr";
t1 fn_071757150c(t1 v6, t1 v7, long v13)
{
  unsigned long v5 = 52585;
  unsigned long v4 = 42757;
  unsigned long v3 = 29069;
  unsigned long v2 = 21525;
  unsigned long v1 = 44173;
  unsigned long v0 = 35799;
  char *v16 = 0;
  unsigned int v18;
  unsigned int v19;
  unsigned int v15;
  if (!(v13 >= 0))
    return ((((0xffffffffUL + ((t1) v0)) + ((t1) v1)) - ((t1) v2)) + ((t1) v3)) + ((t1) v5);
  v13 %= 65521U;
  v15 = (unsigned int) v13;
  v18 = v6 & 0xffff;
  v19 = v15 * v18;
  {
    long v26 = (long) v13;
    {
      {
        unsigned long v23 = ((unsigned long) v0) + 0x7fe6ccc66528e4d6ul;
        v23 = v23 ^ (((unsigned long) v7) + 0x900192607c49bffeul);
        v23 ^= v23 << 52;
        v23 = (v23 << 49) | (v23 >> 15);
        v23 = v23 * 0x4d9443da562755bbul;
        if (v23 & (((unsigned long) 1) << 9))
          v23 = v23 * 0x301f5999be4b0e07ul;
        else
          v23 = v23 ^ 0xdc828836fe5e0324ul;
        v3 = v3 - ((unsigned long) v23);
      }
      {
        unsigned long v20 = ((unsigned long) v7) - 0xddd7ef67b96a4012ul;
        for (unsigned int v8 = 0; v8 < 6u; v8++)
          v20 = (v20 * 0xfc08cfa5fedd84c7ul) + (v20 >> 21);

        v20 = v20 + (((unsigned long) v7) + 0x18afd1beab17693ful);
        if (v20 & (((unsigned long) 1) << 21))
          v20 = v20 * 0xe4c3b1f2e0d3c58dul;
        else
          v20 = v20 ^ 0xd0ced5a810f9626eul;
        if (v20 & (((unsigned long) 1) << 46))
          v20 = v20 * 0x6bb047a515ae3cabul;
        else
          v20 = v20 ^ 0x32118bdeae9cc75cul;
        v20 = v20 * 0xab0cb1b6c3bf8413ul;
        v20 = v20 * 0x3c0b7cb2d545ea01ul;
        v20 = v20 * 0xf09b214747baf85ul;
        v0 = v0 ^ ((unsigned long) v20);
      }
      static char v17[7];
      char *v14;
      uint32_t v27 = v26;
      {
        v14 = v17;
        if (v27)
        {
          for (;;)
          {
            *v14 = d_071757150c_1[v27 ^ 63];
            v14++, v27 >>= 6;
            if (!v27)
            {
              break;
            }
          }

        }
      }
      *v14 = 0;
      {
        unsigned int v22 = ((unsigned int) v0) - 0xd8497bf3u;
        v22 = v22 | (((unsigned int) v13) + 0x509dfc39u);
        v22 = v22 ^ (((unsigned int) v7) + 0x704095ffu);
        v22 ^= v22 << 6;
        v22 = v22 | (((unsigned int) v1) ^ 0xfc3a7badu);
        v2 = v2 ^ ((unsigned long) v22);
      }
      {
        v16 = (char *) v17;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v16 == 0)
  {
    return ((((2 + ((t1) v0)) + ((t1) v1)) - ((t1) v2)) + ((t1) v3)) + ((t1) v5);
  }
  v19 %= 65521U;
  v18 += ((v7 & 0xffff) + 65521U) - 1;
  {
    unsigned int v24 = ((unsigned int) v3) - 0x5301bf5bu;
    v24 = v24 * 0xf8ea97cdu;
    for (unsigned int v9 = 0; v9 < 2u; v9++)
      v24 = (v24 * 0xd6ba91c7u) + (v24 >> 27);

    v24 = (v24 > ((unsigned int) v3)) ? (v24 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v24);
    if (v24 & (((unsigned int) 1) << 19))
      v24 = v24 * 0x951148cdu;
    else
      v24 = v24 ^ 0x47ce74bu;
    v24 = v24 * 0x2083086bu;
    v24 = (v24 < ((unsigned int) v6)) ? (v24 - ((unsigned int) v6)) : (((unsigned int) v6) - v24);
    v24 = v24 - (((unsigned int) v0) + 0x3613d817u);
    for (unsigned int v10 = 0; v10 < 3u; v10++)
      v24 = (v24 * 0xeb525301u) + (v24 >> 12);

    for (unsigned int v11 = 0; v11 < 8u; v11++)
      v24 = (v24 * 0x5a7c8fa3u) + (v24 >> 17);

    v24 = v24 & (((unsigned int) v7) + 0x8ca51468u);
    v4 = v4 ^ ((unsigned long) v24);
  }
  if ((v4 & 0xff) == 189)
  {
    return ((t1) v4) + ((t1) v5);
  }
  v19 += (((v6 >> 16) ^ 0xffff) + (((v7 >> 16) & 0xffff) + 65521U)) - v15;
  if (v18 >= 65521U)
    v18 -= 65521U;
  if (v18 >= 65521U)
    v18 -= 65521U;
  if (v19 >= (((unsigned long) 65521U) << 1))
    v19 -= ((unsigned long) 65521U) << 1;
  {
    unsigned int v21 = ((unsigned int) v6) - 0x972b9cu;
    v21 = v21 * 0x654cdaf7u;
    {
      unsigned long v25 = ((unsigned long) v4) - 0x8edb1aa257a012fdul;
      v25 ^= v25 << 16;
      v25 = (v25 < ((unsigned long) v1)) ? (v25 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v25);
      v25 ^= v25 >> 44;
      for (unsigned int v12 = 0; v12 < 6u; v12++)
        v25 = (v25 * 0x60ee788b8766c8e1ul) + (v25 >> 50);

      v25 = (v25 > ((unsigned long) v7)) ? (v25 - ((unsigned long) v7)) : (((unsigned long) v7) - v25);
      if (v25 & (((unsigned long) 1) << 49))
        v25 = v25 * 0x8f88772f68942f49ul;
      else
        v25 = v25 ^ 0x1741a7ecc8bc923ul;
      v5 = v5 ^ ((unsigned long) v25);
    }
    v21 = v21 & (((unsigned int) v7) + 0x8604fd8bu);
    if (v21 & (((unsigned int) 1) << 28))
      v21 = v21 * 0x54d2452fu;
    else
      v21 = v21 ^ 0xf6c3afcdu;
    v21 = v21 * 0x6bc3929bu;
    v21 = (v21 > ((unsigned int) v0)) ? (v21 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v21);
    v1 = v1 ^ ((unsigned long) v21);
  }
  if (v19 >= 57329U)
    v19 -= 65521U;
  return (((((v18 | (v19 << 16)) + ((t1) v0)) + ((t1) v1)) - ((t1) v2)) + ((t1) v3)) + ((t1) v5);
}

