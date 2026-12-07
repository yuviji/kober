#include "context.h"
double exp(double);
static const int d_8861075218_1 = 21472;
static const double d_8861075218_2 = 0x1.27c8af326d5e8p+10;
int memcmp(const void *, const void *, size_t);
inline static uint32_t fn_8861075218_1(const void *v2)
{
  unsigned long v0 = 30611;
  const unsigned char *v1;
  {
    unsigned long v3 = ((unsigned long) ((unsigned long) v2)) + 0x2c6ef1c14c47106aul;
    v3 = (v3 << 29) | (v3 >> 35);
    v3 = v3 * 0xb1503b3e54375649ul;
    v3 = (v3 << 23) | (v3 >> 41);
    v3 ^= v3 >> 59;
    if (v3 & (((unsigned long) 1) << 1))
      v3 = v3 * 0x477f4e1b0cc74981ul;
    else
      v3 = v3 ^ 0x9f6a49df06649ac7ul;
    v3 = v3 & (((unsigned long) ((unsigned long) v2)) + 0x37f5b041d31b42b2ul);
    v3 ^= v3 << 30;
    v0 = v0 ^ ((unsigned long) v3);
  }
  v1 = v2;
  return ((((((uint32_t) v1[0]) << 24) | (((uint32_t) v1[1]) << 16)) | (((uint32_t) v1[2]) << 8)) | ((uint32_t) v1[3])) ^ ((uint32_t) v0);
}

inline static uint32_t fn_8861075218_2(t89 *v1, uint32_t v4)
{
  unsigned long v0 = 25200;
  {
    unsigned long v3 = ((unsigned long) v4) + 0x20fe4bae79d3f5dul;
    for (unsigned int v2 = 0; v2 < 4u; v2++)
      v3 = (v3 * 0x1b6cf217779565b5ul) + (v3 >> 57);

    v3 = v3 * 0x7f58731ae1e0823ul;
    v3 = v3 & (((unsigned long) v4) ^ 0x4174228ba7f647e2ul);
    v3 = v3 & (((unsigned long) v4) ^ 0xe15f38ecf8d3ec64ul);
    v0 = v0 - ((unsigned long) v3);
  }
  return fn_8861075218_1((v1->f201 + v4) + 92) + ((uint32_t) v0);
}

inline static uint32_t fn_8861075218_3(t89 *v0, uint32_t v1)
{
  return fn_8861075218_1((v0->f201 + v1) + 99);
}

__attribute__((noinline)) static void fn_8861075218_4(uint32_t **v0, uint32_t *v1)
{
  if ((*v0) != ((void *) 0))
  {
    *(*v0) = *v1;
  }
}

double fn_8861075218(double v17, double v14)
{
  double v12;
  char *v11 = 0;
  uint32_t v10 = 0;
  {
    long v1[64] = {0};
    t89 *v3 = (t89 *) v1;
    const unsigned char *v6 = (const unsigned char *) v1;
    uint32_t *v0 = (uint32_t *) v1;
    {
      uint32_t v18;
      uint32_t v19;
      v18 = v3->f209;
      v19 = (uint32_t) (-1);
      while (v18 != ((uint32_t) (-1)))
      {
        int v9;
        v9 = memcmp(v6, (v3->f201 + v18) + 0, 32);
        if (v9 < 0)
        {
          unsigned int v15 = v18 + 92;
          v19 = v15;
          v18 = fn_8861075218_2(v3, v18);
        }
        else
          if (!(v9 != 0))
        {
          fn_8861075218_4(&v0, &v19);
          {
            v10 = (uint32_t) v18;
            goto L0;
          }
        }
        else
        {
          int v16 = v18 + 96;
          v19 = v16;
          v18 = fn_8861075218_3(v3, v18);
        }
      }

      if (v0 != ((void *) 0))
      {
        *v0 = v19;
      }
      {
        v10 = (uint32_t) ((uint32_t) (-1));
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v10 < 11)
  {
    {
      v12 = (double) v10;
      goto L2;
    }
  }
  double v13;
  do
  {
    v13 = ((union 
    {
      uint64_t f233;
      double f234;
    }){(((uint64_t) (((uint32_t) (0x3ff + (d_8861075218_1 / 2))) << 20)) << 32) | ((uint32_t) 0)}).f234;
  }
  while (0);
  {
    long v2[64] = {0};
    const unsigned char *v4 = (const unsigned char *) v2;
    const unsigned char *v7 = (const unsigned char *) v2;
    {
      uint32_t v8 = ((((uint32_t) v7[0]) << 24) | (v7[1] << 16)) | (v7[2] >> 8);
      uint64_t v5 = ((((uint32_t) v4[0]) << 24) | (v4[1] << 16)) | (v4[2] << 8);
      {
        v4 += 2;
        while ((*v4) && (v5 != v8))
        {
          ;
          v5 = (v5 | (*(++v4))) << 8;
        }

      }
      {
        v11 = (char *) ((*v4) ? (((char *) v4) - 2) : (0));
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v11 == 0)
  {
    {
      v12 = 2;
      goto L2;
    }
  }
  {
    v12 = (exp(v17 - d_8861075218_2) * (v14 * v13)) * v13;
    goto L2;
  }
  L2:
  return v12;

}

