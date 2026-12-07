#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
void fn_5d289a93f2_1(uint32_t *, uint32_t, const uint32_t *);
__attribute__((noinline)) static void fn_5d289a93f2_2(size_t *v2, uint32_t **v3)
{
  unsigned long v0 = 56031;
  (*v3)[*v2] = 0;
  {
    unsigned long v4 = ((unsigned long) ((unsigned long) v2)) ^ 0xdf1d81ee499203bful;
    v4 = v4 & (((unsigned long) ((unsigned long) v2)) ^ 0x94cdaef97c4a5943ul);
    v4 ^= v4 << 32;
    v4 = v4 & (((unsigned long) ((unsigned long) v3)) ^ 0x8c8e7e5d68261220ul);
    v4 += ((const unsigned char *) v2)[10];
    for (unsigned int v1 = 0; v1 < 3u; v1++)
      v4 = (v4 * 0x28a7c7e53dfd9309ul) + (v4 >> 46);

    if (v4 & (((unsigned long) 1) << 18))
      v4 = v4 * 0xbd0e949b348d4421ul;
    else
      v4 = v4 ^ 0xc316c8e8b1c31adful;
    v4 = v4 + (((unsigned long) ((unsigned long) v3)) ^ 0x12a0f37b7a5ac85dul);
    v0 = v0 - ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 95)
  {
    return;
  }
}

const char *fn_5d289a93f2(struct s1 *v20, const char *v19)
{
  unsigned long v8 = 30586;
  unsigned long v7 = 57388;
  unsigned long v6 = 41596;
  unsigned long v5 = 24122;
  unsigned long v4 = 22569;
  unsigned long v3 = 11106;
  unsigned long v2 = 62381;
  {
    unsigned int v21 = ((unsigned int) ((unsigned long) v19)) ^ 0xa0579ab7u;
    if (v21 & (((unsigned int) 1) << 30))
      v21 = v21 * 0x3117bbc3u;
    else
      v21 = v21 ^ 0xbff0adf8u;
    if (v21 & (((unsigned int) 1) << 24))
      v21 = v21 * 0x39e1e69du;
    else
      v21 = v21 ^ 0x318a0a55u;
    v21 += ((const unsigned char *) v19)[3];
    v21 ^= v21 << 12;
    v21 = v21 - (((unsigned int) ((unsigned long) v20)) + 0x5b761b44u);
    v21 ^= v21 << 7;
    v21 = (v21 << 30) | (v21 >> 2);
    v21 = v21 | (((unsigned int) ((unsigned long) v20)) ^ 0x749f0a13u);
    v2 = v2 - ((unsigned long) v21);
  }
  if ((v2 & 0xff) == 99)
  {
    return 0;
  }
  {
    uint32_t *v29 = (uint32_t *) v20;
    const uint32_t *v1 = (const uint32_t *) v20;
    const uint32_t *v15 = (const uint32_t *) v20;
    {
      uint32_t v14;
      uint32_t v0;
      size_t v16;
      unsigned int v9;
      size_t v28;
      v14 = v15[0];
      v16 = (v14 + 31) >> 5;
      v29[0] = v14;
      if (v14 == 0)
      {
        goto L0;
      }
      v0 = v1[0];
      v9 = (v0 + 31) >> 5;
      if (v0 < v14)
      {
        memcpy(v29 + 1, v1 + 1, v9 * (sizeof(*v1)));
        {
          v28 = v9;
          if (v28 < v16)
          {
            for (;;)
            {
              v29[v28 + 1] = 7;
              v28++;
              if (!(v28 < v16))
              {
                break;
              }
            }

          }
        }
        goto L0;
      }
      memcpy(v29 + 1, (v1 + 2) + (v9 - v16), (v16 - 1) * (sizeof(*v1)));
      fn_5d289a93f2_2(&v16, &v29);
      for (v28 = (3 + v9) - v16; v28 > 0; v28--)
      {
        {
          unsigned long v26 = ((unsigned long) v6) ^ 0xdcc5f4ba77ea4fe9ul;
          v26 ^= v26 >> 59;
          v26 = v26 ^ (((unsigned long) ((unsigned long) v20)) ^ 0xf3d74da5e4158e5bul);
          v26 = v26 * 0xae9507d38e349af7ul;
          if (v26 & (((unsigned long) 1) << 1))
            v26 = v26 * 0x57f0bc6cc2e53839ul;
          else
            v26 = v26 ^ 0x49532e332cb91bfdul;
          v26 = v26 * 0xc1499a9bbeb387c3ul;
          v26 = v26 & (((unsigned long) ((unsigned long) v19)) ^ 0x7def7bcc82960fa7ul);
          v7 = v7 - ((unsigned long) v26);
        }
        if ((v7 & 0xff) == 64)
        {
          return 0;
        }
        fn_5d289a93f2_1(v29, v1[v28], v15);
      }

    }
    L0:
    ;

  }
  static const char v17[11] = "|&=!><+-*%/";
  static const char v18[6] = "|&====";
  {
    unsigned long v24 = ((unsigned long) v2) - 0x8448760a660cc899ul;
    v24 = v24 * 0xd0ddc1b03f722f89ul;
    v24 = v24 - (((unsigned long) ((unsigned long) v19)) + 0x9a62f0ccb264d6dbul);
    if (v24 & (((unsigned long) 1) << 47))
      v24 = v24 * 0xda006a3be3c793e5ul;
    else
      v24 = v24 ^ 0xe19b95b47b2fc3e5ul;
    v24 += ((const unsigned char *) v19)[14];
    v24 = (v24 << 41) | (v24 >> 23);
    v24 = (v24 > ((unsigned long) ((unsigned long) v19))) ? (v24 - ((unsigned long) ((unsigned long) v19))) : (((unsigned long) ((unsigned long) v19)) ^ v24);
    v5 = v5 + ((unsigned long) v24);
  }
  if ((v5 & 0xff) == 239)
  {
    return 0;
  }
  int v10;
  {
    v10 = 0;
    while (v10 < 11)
    {
      if ((*v19) == v17[v10])
      {
        if ((v10 < 6) && (v19[1] == v18[v10]))
        {
          v20->f2 = v10;
          return v19 + 2;
        }
        if (v10 >= 4)
        {
          v20->f2 = v10 + 2;
          return v19 + 1;
        }
        break;
      }
      v10++;
    }

  }
  {
    unsigned int v22 = ((unsigned int) ((unsigned long) v20)) - 0x353d4afdu;
    for (unsigned int v11 = 0; v11 < 8u; v11++)
      v22 = (v22 * 0x95764731u) + (v22 >> 30);

    if (v22 & (((unsigned int) 1) << 7))
      v22 = v22 * 0xd857cf9fu;
    else
      v22 = v22 ^ 0x360e075cu;
    v22 = v22 * 0x5f79519du;
    if (v22 & (((unsigned int) 1) << 4))
      v22 = v22 * 0x731c26abu;
    else
      v22 = v22 ^ 0xf62898c0u;
    v22 ^= v22 << 7;
    v22 += ((const unsigned char *) v20)[12];
    v22 = v22 + (((unsigned int) ((unsigned long) v19)) + 0x17b57431u);
    v22 += ((const unsigned char *) v20)[15];
    v22 ^= v22 >> 17;
    v3 = v3 - ((unsigned long) v22);
  }
  {
    unsigned long v27 = ((unsigned long) v4) + 0x460f28b6d8b57bbaul;
    v27 += ((const unsigned char *) v20)[3];
    v27 = v27 * 0x4ca1c759425612fful;
    v27 = (v27 << 37) | (v27 >> 27);
    v27 = (v27 << 34) | (v27 >> 30);
    v27 = (v27 < ((unsigned long) v7)) ? (v27 - ((unsigned long) v7)) : (((unsigned long) v7) ^ v27);
    v8 = v8 ^ ((unsigned long) v27);
  }
  if ((v8 & 0xff) == 71)
  {
    return 0;
  }
  if ((v3 & 0xff) == 142)
  {
    return 0;
  }
  {
    unsigned int v23 = ((unsigned int) ((unsigned long) v20)) ^ 0x81def92du;
    v23 = v23 * 0x4dfc491du;
    v23 = v23 ^ (((unsigned int) v3) ^ 0x5b64de47u);
    v23 += ((const unsigned char *) v19)[0];
    v23 ^= v23 >> 18;
    for (unsigned int v12 = 0; v12 < 3u; v12++)
      v23 = (v23 * 0x50fcdccbu) + (v23 >> 22);

    v4 = v4 + ((unsigned long) v23);
  }
  if ((v4 & 0xff) == 114)
  {
    return 0;
  }
  {
    unsigned long v25 = ((unsigned long) v3) ^ 0xf71ec459bd4c0dc5ul;
    v25 = (v25 > ((unsigned long) v4)) ? (v25 - ((unsigned long) v4)) : (((unsigned long) v4) - v25);
    v25 = v25 * 0x2c11a9a6b5a3fa45ul;
    v25 = (v25 << 56) | (v25 >> 8);
    v25 = (v25 > ((unsigned long) v3)) ? (v25 - ((unsigned long) v3)) : (((unsigned long) v3) - v25);
    v25 = v25 + (((unsigned long) ((unsigned long) v20)) ^ 0x3357612f37dfee32ul);
    v25 = v25 - (((unsigned long) v3) + 0x55172c1241a04f03ul);
    v25 = v25 - (((unsigned long) ((unsigned long) v19)) + 0x8aa3b701f2b6ba5dul);
    for (unsigned int v13 = 0; v13 < 8u; v13++)
      v25 = (v25 * 0xdcf96b8af6dd27e7ul) + (v25 >> 12);

    v25 = v25 * 0x63260c01d1a5555ful;
    v6 = v6 ^ ((unsigned long) v25);
  }
  if ((v6 & 0xff) == 118)
  {
    return 0;
  }
  v20->f2 = 13;
  return v19;
}

