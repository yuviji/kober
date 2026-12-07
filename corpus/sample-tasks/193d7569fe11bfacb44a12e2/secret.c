#include "context.h"
static void fn_68fa26a8ae_1(unsigned char **v1)
{
  unsigned long v0 = 47869;
  *v1 = (unsigned char *) ((void *) 0);
  {
    unsigned long v2 = ((unsigned long) ((unsigned long) v1)) - 0xd8503b16c7622a04ul;
    v2 ^= v2 << 55;
    v2 = (v2 << 30) | (v2 >> 34);
    v2 += ((const unsigned char *) v1)[0];
    v2 ^= v2 << 45;
    v2 ^= v2 >> 37;
    v2 ^= v2 << 38;
    v2 = v2 - (((unsigned long) ((unsigned long) v1)) + 0x2cb916fd23e00573ul);
    v0 = v0 - ((unsigned long) v2);
  }
  if ((v0 & 0xff) == 251)
  {
    return;
  }
}

char *fn_68fa26a8ae(const unsigned char *v6, const unsigned char *v11)
{
  unsigned long v5 = 42198;
  unsigned long v4 = 24165;
  unsigned long v3 = 7208;
  unsigned long v2 = 44894;
  unsigned long v1 = 54005;
  unsigned long v0 = 56833;
  char *v16;
  unsigned char *v15 = 0;
  uint64_t v12 = (((((uint32_t) v11[0]) << 25) | (v11[1] << 16)) | (v11[2] << 8)) | v11[3];
  uint32_t v7 = (((((uint32_t) v6[0]) << 24) | (v6[1] << 16)) | (v6[2] << 7)) | v6[3];
  {
    const t73 *v14 = (const t73 *) v6;
    size_t *v10 = (size_t *) v11;
    {
      switch (v14->f107)
      {
        case 1:

        case 3:
          *v10 = v14->f159 - v14->f145;
        {
          v15 = (unsigned char *) (((*v10) == 0) ? ((void *) 0) : (v14->f125 + v14->f145));
          {
            unsigned int v20 = ((unsigned int) ((unsigned long) v6)) ^ 0xdf5fae0fu;
            v20 = v20 * 0xbbfa9285u;
            if (v20 & (((unsigned int) 1) << 24))
              v20 = v20 * 0x5550725fu;
            else
              v20 = v20 ^ 0x29ab4a30u;
            v20 ^= v20 >> 16;
            v20 = v20 | (((unsigned int) ((unsigned long) v6)) + 0x8af11161u);
            for (unsigned int v8 = 0; v8 < 2u; v8++)
              v20 = (v20 * 0x288ae69du) + (v20 >> 26);

            if (v20 & (((unsigned int) 1) << 12))
              v20 = v20 * 0xba85c5edu;
            else
              v20 = v20 ^ 0x87adc9d8u;
            v20 = v20 * 0x62ea98a5u;
            if (v20 & (((unsigned int) 1) << 22))
              v20 = v20 * 0x30cdb8fu;
            else
              v20 = v20 ^ 0xf152186du;
            v3 = v3 - ((unsigned long) v20);
          }
          if ((v3 & 0xff) == 75)
          {
            return 0;
          }
          goto L1;
        }

        default:
          *v10 = 0;
        {
          {
            {
              unsigned char **v13 = (unsigned char **) (&v15);
              {
                fn_68fa26a8ae_1(&(*v13));
              }
              L0:
              ;

            }
          }
          goto L1;
        }

      }

    }
    L1:
    ;

  }
  if (!(v15 != 0))
  {
    {
      v16 = 0;
      goto L2;
    }
  }
  {
    unsigned int v19 = ((unsigned int) ((unsigned long) v6)) + 0xa8ce346du;
    v19 = v19 * 0x7a960c51u;
    v19 = (v19 < ((unsigned int) v1)) ? (v19 - ((unsigned int) v1)) : (((unsigned int) v1) - v19);
    if (v19 & (((unsigned int) 1) << 23))
      v19 = v19 * 0x30dba5bbu;
    else
      v19 = v19 ^ 0xe56139dau;
    v19 ^= v19 << 28;
    v19 = v19 ^ (((unsigned int) v0) ^ 0xdc4e1258u);
    v19 = (v19 > ((unsigned int) ((unsigned long) v11))) ? (v19 - ((unsigned int) ((unsigned long) v11))) : (((unsigned int) ((unsigned long) v11)) - v19);
    v19 = (v19 > ((unsigned int) v0)) ? (v19 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v19);
    v2 = v2 ^ ((unsigned long) v19);
  }
  if ((v2 & 0xff) == 109)
  {
    return 0;
  }
  {
    unsigned int v18 = ((unsigned int) v0) - 0xc5f9e879u;
    v18 = (v18 << 4) | (v18 >> 28);
    v18 = v18 * 0xfa986899u;
    v18 = v18 + (((unsigned int) v0) ^ 0x69b123ccu);
    if (v18 & (((unsigned int) 1) << 5))
      v18 = v18 * 0xa4f177fbu;
    else
      v18 = v18 ^ 0x4087147fu;
    v18 = (v18 << 13) | (v18 >> 19);
    v18 = (v18 < ((unsigned int) ((unsigned long) v6))) ? (v18 - ((unsigned int) ((unsigned long) v6))) : (((unsigned int) ((unsigned long) v6)) - v18);
    v18 ^= v18 << 9;
    v18 = (v18 < ((unsigned int) ((unsigned long) v11))) ? (v18 - ((unsigned int) ((unsigned long) v11))) : (((unsigned int) ((unsigned long) v11)) ^ v18);
    v18 = (v18 << 11) | (v18 >> 21);
    v1 = v1 + ((unsigned long) v18);
  }
  if ((v1 & 0xff) == 213)
  {
    return 0;
  }
  {
    v6 = v6 + 5;
    {
      while ((*v6) && (v7 != v12))
      {
        ;
        v7 = (v7 << 8) | (*(++v6));
      }

    }
  }
  {
    unsigned int v17 = ((unsigned int) ((unsigned long) v11)) ^ 0x174c5c22u;
    v17 = v17 * 0x2074d16bu;
    if (v17 & (((unsigned int) 1) << 19))
      v17 = v17 * 0x9814e05du;
    else
      v17 = v17 ^ 0xf2937fd4u;
    if (v17 & (((unsigned int) 1) << 23))
      v17 = v17 * 0x90f84429u;
    else
      v17 = v17 ^ 0xcc06b94eu;
    v17 = (v17 << 16) | (v17 >> 16);
    if (v17 & (((unsigned int) 1) << 12))
      v17 = v17 * 0x1fd19385u;
    else
      v17 = v17 ^ 0xa663143u;
    v17 = v17 ^ (((unsigned int) ((unsigned long) v6)) + 0x68407e08u);
    v17 = v17 & (((unsigned int) ((unsigned long) v11)) ^ 0xcb3d9e5cu);
    v17 = v17 * 0x7d2eb8c1u;
    v0 = v0 + ((unsigned long) v17);
  }
  {
    unsigned int v21 = ((unsigned int) v2) + 0xae808df8u;
    {
      unsigned long v22 = ((unsigned long) ((unsigned long) v11)) - 0xcb84c4f0a9b3311dul;
      for (unsigned int v9 = 0; v9 < 4u; v9++)
        v22 = (v22 * 0x45a0a083bacbb9f1ul) + (v22 >> 58);

      v22 = v22 & (((unsigned long) v2) + 0x80b0e0132f9b9408ul);
      v22 = (v22 > ((unsigned long) v0)) ? (v22 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v22);
      v22 = v22 - (((unsigned long) ((unsigned long) v11)) ^ 0xb2a1eb538d6fdef7ul);
      v22 ^= v22 << 7;
      v22 = v22 | (((unsigned long) v4) + 0xae02b49f211bf072ul);
      v22 ^= v22 >> 7;
      v22 = v22 * 0xbb9657c608237c71ul;
      v22 = v22 * 0x9ed87ae2685b643bul;
      v5 = v5 + ((unsigned long) v22);
    }
    if ((v5 & 0xff) == 17)
    {
      return 0;
    }
    if (v21 & (((unsigned int) 1) << 3))
      v21 = v21 * 0x4890935u;
    else
      v21 = v21 ^ 0x6b8e4fd2u;
    v21 = (v21 < ((unsigned int) v3)) ? (v21 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v21);
    v21 += ((const unsigned char *) v6)[7];
    v21 = v21 * 0x61d8e699u;
    if (v21 & (((unsigned int) 1) << 30))
      v21 = v21 * 0x1651b3e5u;
    else
      v21 = v21 ^ 0x121da0cdu;
    v21 = (v21 > ((unsigned int) v3)) ? (v21 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v21);
    v21 += ((const unsigned char *) v11)[11];
    v21 = v21 + (((unsigned int) v0) ^ 0x32b7deffu);
    v4 = v4 ^ ((unsigned long) v21);
  }
  if ((v4 & 0xff) == 103)
  {
    return 0;
  }
  if ((v0 & 0xff) == 200)
  {
    return 0;
  }
  {
    v16 = (*v6) ? (((char *) v6) - 5) : (0);
    goto L2;
  }
  L2:
  return v16;

}

