#include "context.h"
uint32_t fn_f87dce72b4_1(uint32_t *, size_t);
static void fn_f87dce72b4_3(uint32_t **v0)
{
  *(*v0) = 0;
}

static void fn_f87dce72b4_2(uint32_t *v3, int *v4, const unsigned char **v5, size_t *v6, size_t *v7, uint32_t **v8)
{
  unsigned long v0 = 58664;
  fn_f87dce72b4_3(&v3);
  for (; ((*v6)--) > 0;)
  {
    uint32_t v1;
    v1 = (*v5)[*v6];
    *v3 |= v1 << (*v4);
    *v4 += 8;
    if (31 <= (*v4))
    {
      (*v8)[(*v7)++] = (*v3) & ((uint32_t) 0x7FFFFFFF);
      *v4 -= 31;
      long v10 = 8 - (*v4);
      *v3 = v1 >> v10;
    }
    {
      unsigned long v9 = ((unsigned long) ((unsigned long) v7)) ^ 0x2a5b5a1db13b81a5ul;
      if (v9 & (((unsigned long) 1) << 56))
        v9 = v9 * 0xa4202b7414696113ul;
      else
        v9 = v9 ^ 0x935ecbe07cf3ea6eul;
      if (v9 & (((unsigned long) 1) << 2))
        v9 = v9 * 0xb5997175ec0e49f1ul;
      else
        v9 = v9 ^ 0x820f5a629e2285ddul;
      v9 = (v9 << 20) | (v9 >> 44);
      v9 = (v9 << 19) | (v9 >> 45);
      if (v9 & (((unsigned long) 1) << 30))
        v9 = v9 * 0x994dbc2195faebebul;
      else
        v9 = v9 ^ 0x75776316cc22ce51ul;
      v9 ^= v9 << 39;
      for (unsigned int v2 = 0; v2 < 5u; v2++)
        v9 = (v9 * 0x5e963348f085c811ul) + (v9 >> 23);

      v9 = v9 & (((unsigned long) ((unsigned long) v8)) ^ 0xaea41dcf6e041995ul);
      v9 = v9 | (((unsigned long) ((unsigned long) v7)) ^ 0xaf59f4802019db88ul);
      v9 = (v9 > ((unsigned long) ((unsigned long) v8))) ? (v9 - ((unsigned long) ((unsigned long) v8))) : (((unsigned long) ((unsigned long) v8)) ^ v9);
      v0 = v0 + ((unsigned long) v9);
    }
    if ((v0 & 0xff) == 213)
    {
      return;
    }
  }

}

void fn_f87dce72b4(unsigned char *v0)
{
  unsigned long v5 = 7187;
  unsigned long v4 = 22009;
  unsigned long v3 = 28008;
  unsigned long v2 = 4256;
  unsigned long v1 = 49174;
  {
    uint32_t *v21 = (uint32_t *) v0;
    const void *v12 = (const void *) v0;
    size_t v11 = 4;
    {
      const unsigned char *v8;
      unsigned int v19;
      size_t v20;
      uint32_t v6;
      {
        unsigned long v18 = ((unsigned long) v2) - 0xacd652781a8d3c56ul;
        v18 = v18 & (((unsigned long) v2) + 0x995423083bc3d2f6ul);
        v18 ^= v18 >> 26;
        v18 = v18 * 0x70697d1ae127d2abul;
        v18 ^= v18 >> 19;
        v5 = v5 + ((unsigned long) v18);
      }
      if ((v5 & 0xff) == 9)
      {
        return;
      }
      int v7;
      v8 = v12;
      v19 = v11;
      v20 = 1;
      v7 = 0;
      fn_f87dce72b4_2(&v6, &v7, &v8, &v19, &v20, &v21);
      if (v7)
      {
        v21[v20++] = v6;
      }
      v21[0] = fn_f87dce72b4_1(v21 + 1, v20 + 1);
    }
    L0:
    ;

  }
  {
    unsigned long v14 = ((unsigned long) ((unsigned long) v0)) ^ 0x7571e494ffa4bd16ul;
    v14 ^= v14 << 3;
    v14 ^= v14 >> 4;
    v14 ^= v14 << 17;
    if (v14 & (((unsigned long) 1) << 42))
      v14 = v14 * 0x859ea7d31d8afb1ful;
    else
      v14 = v14 ^ 0x11c2d5edee6e856eul;
    v14 = v14 * 0x66b6c474dba69f03ul;
    if (v14 & (((unsigned long) 1) << 9))
      v14 = v14 * 0xeb1c6d745074b075ul;
    else
      v14 = v14 ^ 0x952f96bdbd2f47d7ul;
    v14 = v14 * 0x1e551c397d59ada3ul;
    v1 = v1 + ((unsigned long) v14);
  }
  {
    unsigned int v17 = ((unsigned int) v2) + 0xb0489c42u;
    v17 += ((const unsigned char *) v0)[0];
    v17 = v17 - (((unsigned int) v3) ^ 0xac244fd0u);
    v17 = (v17 > ((unsigned int) v3)) ? (v17 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v17);
    v17 = v17 | (((unsigned int) v3) + 0xcc5b48ebu);
    v17 = (v17 < ((unsigned int) ((unsigned long) v0))) ? (v17 - ((unsigned int) ((unsigned long) v0))) : (((unsigned int) ((unsigned long) v0)) ^ v17);
    v4 = v4 ^ ((unsigned long) v17);
  }
  if ((v4 & 0xff) == 148)
  {
    return;
  }
  if ((v1 & 0xff) == 213)
  {
    return;
    {
      unsigned int v16 = ((unsigned int) v1) + 0xe0c45b09u;
      for (unsigned int v10 = 0; v10 < 6u; v10++)
        v16 = (v16 * 0x1d1974a3u) + (v16 >> 20);

      v16 = v16 * 0x1bb7b20fu;
      v16 ^= v16 >> 13;
      v16 ^= v16 >> 22;
      v3 = v3 + ((unsigned long) v16);
    }
    if ((v3 & 0xff) == 172)
    {
      return;
    }
  }
  unsigned int v9;
  {
    v9 = 1;
    if (!(v9 >= 16))
    {
      do
      {
        unsigned char v13;
        v13 = v0[v9];
        v0[v9] = v0[31 - v9];
        v0[31 - v9] = v13;
        v9++;
      }
      while (v9 < 16);
    }
  }
  {
    unsigned long v15 = ((unsigned long) ((unsigned long) v0)) - 0xc481e9b1628fa7c5ul;
    v15 = (v15 << 21) | (v15 >> 43);
    v15 = v15 | (((unsigned long) ((unsigned long) v0)) + 0x4edd5cee61fd026ul);
    v15 = v15 * 0x53462dd9bd27dbeful;
    if (v15 & (((unsigned long) 1) << 37))
      v15 = v15 * 0x6c5a24cedf4ac6cful;
    else
      v15 = v15 ^ 0x88f357c7644cfb03ul;
    v15 += ((const unsigned char *) v0)[11];
    v15 = (v15 << 63) | (v15 >> 1);
    v15 = v15 ^ (((unsigned long) ((unsigned long) v0)) ^ 0x9313cbc5a3a493c9ul);
    v15 ^= v15 << 52;
    v2 = v2 - ((unsigned long) v15);
  }
  if ((v2 & 0xff) == 51)
  {
    return;
  }
}

