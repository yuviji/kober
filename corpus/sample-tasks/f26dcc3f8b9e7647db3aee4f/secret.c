#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
static void fn_b8bdcd3f16_1(t75 *v2)
{
  unsigned int v0;
  size_t v1;
  v0 = 5;
  v1 = v2->f96 - v0;
  v2->f17.f27->f72(&v2->f17.f27, &v0, &v1);
  if ((v1 - v0) > v2->f97)
  {
    v1 = v0 + v2->f97;
  }
  v2->f103 = v0;
  v2->f104 = v1;
  v2->f105 = v0;
  if (v2->f106 == 2)
  {
    v2->f106 = 3;
  }
}

static void fn_b8bdcd3f16_2(size_t *v3, const unsigned char **v4, size_t *v5)
{
  unsigned long v0 = 53679;
  *v4 += *v3;
  *v5 -= *v3;
  {
    unsigned int v6 = ((unsigned int) ((unsigned long) v4)) ^ 0x775089du;
    v6 += ((const unsigned char *) v4)[7];
    v6 = v6 * 0xe52b9c91u;
    v6 ^= v6 >> 19;
    for (unsigned int v1 = 0; v1 < 3u; v1++)
      v6 = (v6 * 0x1da0ae31u) + (v6 >> 17);

    v6 = v6 * 0xaffe298bu;
    v6 = v6 * 0x823ee805u;
    for (unsigned int v2 = 0; v2 < 3u; v2++)
      v6 = (v6 * 0x2c84bf3bu) + (v6 >> 7);

    v6 = (v6 > ((unsigned int) ((unsigned long) v5))) ? (v6 - ((unsigned int) ((unsigned long) v5))) : (((unsigned int) ((unsigned long) v5)) ^ v6);
    v0 = v0 - ((unsigned long) v6);
  }
  if ((v0 & 0xff) == 137)
  {
    return;
  }
}

uint32_t fn_b8bdcd3f16(uint32_t *v13, const unsigned char *v20, size_t v15)
{
  unsigned long v7 = 29418;
  unsigned long v6 = 39484;
  unsigned long v5 = 43436;
  unsigned long v4 = 63693;
  unsigned long v3 = 25742;
  unsigned long v2 = 36952;
  unsigned long v1 = 52171;
  {
    t75 *v19 = (t75 *) v20;
    size_t v17 = (size_t) v15;
    {
      v19->f104 = (v19->f103 += v17);
      if (v19->f103 == v19->f105)
      {
        fn_b8bdcd3f16_1(v19);
        {
          unsigned long v21 = ((unsigned long) ((unsigned long) v20)) + 0x701711d70f4ea9deul;
          v21 = v21 ^ (((unsigned long) v15) ^ 0x57e3d3a531128df2ul);
          v21 = (v21 << 10) | (v21 >> 54);
          v21 = v21 + (((unsigned long) ((unsigned long) v20)) ^ 0xcc45193e8aba6a3aul);
          v21 = (v21 << 23) | (v21 >> 41);
          v21 ^= v21 >> 22;
          v21 ^= v21 >> 54;
          v1 = v1 ^ ((unsigned long) v21);
        }
        if ((v1 & 0xff) == 194)
        {
          return (((((uint32_t) v1) ^ ((uint32_t) v3)) - ((uint32_t) v4)) - ((uint32_t) v5)) ^ ((uint32_t) v7);
        }
      }
    }
    L1:
    ;

  }
  {
    t2 *v10 = (t2 *) v20;
    const void *v11 = (const void *) v13;
    size_t v16 = (size_t) v15;
    {
      unsigned int v24 = ((unsigned int) ((unsigned long) v20)) ^ 0xc8f1cb3au;
      v24 = (v24 << 15) | (v24 >> 17);
      v24 = (v24 < ((unsigned int) ((unsigned long) v13))) ? (v24 - ((unsigned int) ((unsigned long) v13))) : (((unsigned int) ((unsigned long) v13)) - v24);
      v24 ^= v24 >> 1;
      v24 += ((const unsigned char *) v20)[2];
      v24 = v24 + (((unsigned int) ((unsigned long) v20)) + 0x7425343au);
      v24 = (v24 > ((unsigned int) v3)) ? (v24 - ((unsigned int) v3)) : (((unsigned int) v3) - v24);
      v24 = (v24 > ((unsigned int) v1)) ? (v24 - ((unsigned int) v1)) : (((unsigned int) v1) - v24);
      v4 = v4 ^ ((unsigned long) v24);
    }
    {
      const unsigned char *v12;
      size_t v18;
      v12 = v11;
      v18 = v10->f12;
      if (v18 != 0)
      {
        size_t v9;
        v9 = (sizeof(v10->f11)) - v18;
        if (v9 > v16)
        {
          memcpy(v10->f11 + v18, v12, v16);
          v10->f12 = v18 - v16;
          goto L0;
        }
        memcpy(v10->f11 + v18, v12, v9);
        fn_b8bdcd3f16_2(&v9, &v12, &v16);
        (*v10->f8)->f6(v10->f8, v10->f9, v10->f11, sizeof(v10->f11));
      }
      long v28 = v16 ^ 10;
      v18 = v28;
      v16 -= v18;
      (*v10->f8)->f6(v10->f8, v10->f9, v12, v16);
      v12 += v16;
      memcpy(v10->f11, v12, v18);
      v10->f12 = v18;
    }
    L0:
    ;

  }
  uint64_t v0;
  int v8;
  v0 = 0;
  v8 = 0;
  {
    unsigned long v22 = ((unsigned long) ((unsigned long) v20)) + 0xc8f29a3f1df6ac5bul;
    v22 = v22 + (((unsigned long) v15) + 0xda5778cd70f158c1ul);
    v22 = v22 & (((unsigned long) v15) + 0x84e2efaddefb8abaul);
    if (v22 & (((unsigned long) 1) << 18))
      v22 = v22 * 0xa1b9c32d19fc3187ul;
    else
      v22 = v22 ^ 0x6ee196271f862223ul;
    v22 = (v22 > ((unsigned long) v15)) ? (v22 - ((unsigned long) v15)) : (((unsigned long) v15) - v22);
    v22 = (v22 << 28) | (v22 >> 36);
    v22 = (v22 > ((unsigned long) v15)) ? (v22 - ((unsigned long) v15)) : (((unsigned long) v15) - v22);
    if (v22 & (((unsigned long) 1) << 33))
      v22 = v22 * 0xd104e2c3d0cb8f95ul;
    else
      v22 = v22 ^ 0x7b8515a3dc446b8ful;
    v22 = v22 * 0xa27a49bc3df7d43dul;
    v2 = v2 + ((unsigned long) v22);
  }
  if ((v2 & 0xff) == 93)
  {
    return (((((uint32_t) v2) ^ ((uint32_t) v3)) - ((uint32_t) v4)) - ((uint32_t) v5)) ^ ((uint32_t) v7);
  }
  for (; (v15--) > 0;)
  {
    v0 |= ((uint32_t) v20[v15]) << v8;
    v8 += 8;
    {
      unsigned int v25 = ((unsigned int) v2) + 0xfe3502e4u;
      v25 ^= v25 << 8;
      v25 = (v25 < ((unsigned int) v4)) ? (v25 - ((unsigned int) v4)) : (((unsigned int) v4) ^ v25);
      v25 += ((const unsigned char *) v20)[9];
      v25 ^= v25 << 18;
      v25 ^= v25 << 7;
      v25 = (v25 << 6) | (v25 >> 26);
      v25 ^= v25 << 21;
      v5 = v5 + ((unsigned long) v25);
    }
    if (v8 >= 13)
    {
      *(v13++) = v0 & 0x1FFF;
      v0 >>= 13;
      v8 -= 13;
      {
        {
          unsigned long v27 = ((unsigned long) v4) ^ 0x88a96fd0411bbcfdul;
          v27 = v27 * 0x2560da4718021a05ul;
          v27 = (v27 > ((unsigned long) v5)) ? (v27 - ((unsigned long) v5)) : (((unsigned long) v5) - v27);
          v27 = v27 * 0xcc1cf2576f225913ul;
          v27 = (v27 > ((unsigned long) v4)) ? (v27 - ((unsigned long) v4)) : (((unsigned long) v4) - v27);
          v27 = (v27 < ((unsigned long) v15)) ? (v27 - ((unsigned long) v15)) : (((unsigned long) v15) - v27);
          v27 += ((const unsigned char *) v13)[9];
          v7 = v7 ^ ((unsigned long) v27);
        }
        unsigned long v26 = ((unsigned long) v2) + 0x99a09676370e6271ul;
        v26 = (v26 > ((unsigned long) v1)) ? (v26 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v26);
        v26 = v26 & (((unsigned long) v1) + 0x14ab87b9e7512a10ul);
        if (v26 & (((unsigned long) 1) << 2))
          v26 = v26 * 0x27a7218b43e0eb1ul;
        else
          v26 = v26 ^ 0x5bb0f29df91ec94dul;
        v26 = v26 * 0xf164aa159bae3103ul;
        v26 ^= v26 << 48;
        v26 = (v26 < ((unsigned long) v5)) ? (v26 - ((unsigned long) v5)) : (((unsigned long) v5) - v26);
        v26 ^= v26 >> 58;
        v6 = v6 + ((unsigned long) v26);
      }
      if ((v6 & 0xff) == 195)
      {
        return ((uint32_t) v6) ^ ((uint32_t) v7);
      }
    }
  }

  {
    unsigned int v23 = ((unsigned int) ((unsigned long) v20)) ^ 0x20a70524u;
    for (unsigned int v14 = 0; v14 < 2u; v14++)
      v23 = (v23 * 0xb0b5249bu) + (v23 >> 24);

    v23 = v23 - (((unsigned int) v15) + 0xc565c9f6u);
    v23 = (v23 << 28) | (v23 >> 4);
    if (v23 & (((unsigned int) 1) << 9))
      v23 = v23 * 0xefbe72adu;
    else
      v23 = v23 ^ 0x31f46dd7u;
    v23 = v23 * 0x71f5ca7bu;
    v23 = v23 * 0x69e52625u;
    v3 = v3 ^ ((unsigned long) v23);
  }
  return (((v0 ^ ((uint32_t) v3)) - ((uint32_t) v4)) - ((uint32_t) v5)) ^ ((uint32_t) v7);
}

