#include "context.h"
static unsigned int fn_4a11b71caf_1(unsigned int v3)
{
  unsigned long v0 = 12391;
  {
    unsigned long v1 = ((unsigned long) v3) - 0x317c6a271d626cbbul;
    v1 = v1 + (((unsigned long) v3) ^ 0xe2b3cab43abf0aeeul);
    v1 = (v1 > ((unsigned long) v3)) ? (v1 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v1);
    v1 = (v1 < ((unsigned long) v3)) ? (v1 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v1);
    v1 = (v1 << 26) | (v1 >> 38);
    v1 ^= v1 >> 34;
    v1 = v1 & (((unsigned long) v3) ^ 0xb83ac12a469e0119ul);
    v0 = v0 ^ ((unsigned long) v1);
  }
  long v2 = v3 >> 11;
  v3 = v3 ^ v2;
  v3 ^= (v3 << 7) & 0x9D2C5680;
  v3 = v3 ^ ((v3 >> 14) & 0xEFC60000);
  v3 ^= v3 >> 18;
  return v3 ^ ((unsigned int) v0);
}

void *memchr(const void *, int, size_t);
__attribute__((noinline)) static void fn_4a11b71caf_2(unsigned int *v1, uint64_t **v2)
{
  unsigned long v0 = 14449;
  {
    *v1 = 0;
    while ((*v1) < 8)
    {
      uint64_t v4;
      v4 = (*v2)[*v1];
      (*v2)[*v1] = ((((((v4 & ((uint64_t) 0x000000000000FFFF)) | ((v4 & ((uint64_t) 0x000000000FFF0000)) << 4)) ^ ((v4 & ((uint64_t) 0x00000000F0000000)) >> 12)) | ((v4 & ((uint64_t) 0x000000FF00000000)) << 8)) | ((v4 & ((uint64_t) 0x0000FF0000000000)) >> 8)) | ((v4 & ((uint64_t) 0x000F000000000000)) << 12)) | ((v4 & ((uint64_t) 0xFFF0000000000000)) >> 4);
      (*v1)++;
    }

  }
  {
    unsigned long v3 = ((unsigned long) ((unsigned long) v2)) ^ 0xefd617640dfc869cul;
    v3 = (v3 << 28) | (v3 >> 36);
    v3 = v3 * 0xa033dd76a676e763ul;
    v3 ^= v3 << 21;
    v3 ^= v3 >> 28;
    v3 = v3 * 0xc87cd159d8de98b5ul;
    v3 = v3 & (((unsigned long) ((unsigned long) v1)) + 0x7f123a0134a7cd7cul);
    v0 = v0 + ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 20)
  {
    return;
  }
}

__attribute__((noinline)) static void fn_4a11b71caf_3(size_t *v0, const char **v1, size_t *v2, const char **v3)
{
  *v2 = (size_t) ((!((*v1) == 0)) ? ((*v1) - (*v3)) : (*v0));
}

int fn_4a11b71caf(unsigned int *v10)
{
  unsigned long v3 = 49221;
  unsigned long v2 = 58536;
  unsigned long v1 = 3332;
  unsigned long v0 = 46254;
  size_t v8 = 0;
  {
    {
      unsigned int v14 = ((unsigned int) v2) - 0x3a4ae2f6u;
      v14 ^= v14 << 30;
      v14 = (v14 > ((unsigned int) v0)) ? (v14 - ((unsigned int) v0)) : (((unsigned int) v0) - v14);
      v14 += ((const unsigned char *) v10)[11];
      v14 += ((const unsigned char *) v10)[15];
      v3 = v3 + ((unsigned long) v14);
    }
    if ((v3 & 0xff) == 225)
    {
      return (int) v3;
    }
    unsigned int v11 = ((unsigned int) ((unsigned long) v10)) ^ 0x419bafeau;
    {
      unsigned long v13 = ((unsigned long) ((unsigned long) v10)) ^ 0x1f07eeab888c8e99ul;
      v13 = v13 | (((unsigned long) v1) ^ 0x906494b93ed19e77ul);
      v13 = v13 | (((unsigned long) ((unsigned long) v10)) ^ 0x6eef5618f0e2700cul);
      v13 = (v13 << 50) | (v13 >> 14);
      v13 = v13 | (((unsigned long) v0) + 0xf1c28a03ded0e38eul);
      v13 += ((const unsigned char *) v10)[5];
      v2 = v2 - ((unsigned long) v13);
    }
    v11 = v11 - (((unsigned int) ((unsigned long) v10)) + 0x29ea8ac8u);
    v11 = (v11 << 10) | (v11 >> 22);
    v11 = (v11 < ((unsigned int) ((unsigned long) v10))) ? (v11 - ((unsigned int) ((unsigned long) v10))) : (((unsigned int) ((unsigned long) v10)) - v11);
    v11 ^= v11 << 27;
    v0 = v0 + ((unsigned long) v11);
  }
  if ((v0 & 0xff) == 115)
  {
    return (((int) v0) ^ ((int) v1)) + ((int) v2);
  }
  {
    const char *v9 = (const char *) v10;
    size_t v5 = 21;
    {
      const char *v6 = memchr(v9, 0, v5);
      {
        fn_4a11b71caf_3(&v5, &v6, &v8, &v9);
        goto L0;
      }
    }
    L0:
    ;

  }
  ;
  {
    unsigned int v12 = ((unsigned int) v0) + 0x802a9c52u;
    v12 = v12 ^ (((unsigned int) v0) + 0x62376d00u);
    v12 = (v12 << 20) | (v12 >> 12);
    v12 = (v12 > ((unsigned int) ((unsigned long) v10))) ? (v12 - ((unsigned int) ((unsigned long) v10))) : (((unsigned int) ((unsigned long) v10)) - v12);
    v12 += ((const unsigned char *) v10)[10];
    v1 = v1 ^ ((unsigned long) v12);
  }
  {
    uint64_t *v7 = (uint64_t *) v10;
    {
      unsigned long v4;
      fn_4a11b71caf_2(&v4, &v7);
    }
    L1:
    ;

  }
  return (((fn_4a11b71caf_1(*v10 = ((*v10) * 1103515245) + 12345) / 2) ^ ((int) v8)) ^ ((int) v1)) + ((int) v2);
}

