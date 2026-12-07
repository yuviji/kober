#include "context.h"
void *memset(void *, int, size_t);
void fn_a23857fdc4_1(uint32_t *, const void *, size_t);
inline static void fn_a23857fdc4_2(uint32_t *v1, uint32_t v0)
{
  *(v1++) = v0;
  memset(v1, 0, ((v0 + 31) >> 5) * (sizeof(*v1)));
}

void fn_a23857fdc4_3(void *, size_t, const uint32_t *);
void fn_a23857fdc4_4(uint32_t *, const uint32_t *, const uint32_t *);
inline static void fn_a23857fdc4_5(float v0)
{
  volatile float v1;
  v1 = v0;
}

inline static void fn_a23857fdc4_6(double v0)
{
  volatile double v1;
  v1 = v0;
}

static void fn_a23857fdc4_7(long double *v1, volatile long double *v2)
{
  unsigned long v0 = 34613;
  *v2 = *v1;
  {
    unsigned int v3 = ((unsigned int) ((unsigned long) v1)) + 0x607d38bcu;
    v3 = v3 + (((unsigned int) ((unsigned long) v1)) + 0xb49978e3u);
    v3 = v3 * 0x87a2bdadu;
    v3 = (v3 << 21) | (v3 >> 11);
    v3 = (v3 > ((unsigned int) ((unsigned long) v2))) ? (v3 - ((unsigned int) ((unsigned long) v2))) : (((unsigned int) ((unsigned long) v2)) - v3);
    v3 = v3 & (((unsigned int) ((unsigned long) v1)) + 0xe6c1cf65u);
    v0 = v0 - ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 12)
  {
    return;
  }
}

int fn_a23857fdc4_10(double, double *);
double fn_a23857fdc4_11(double, double, int);
double fn_a23857fdc4_12(double, double);
size_t fn_a23857fdc4(void *v13, const t1 *v25)
{
  unsigned long v7 = 29944;
  unsigned long v6 = 62290;
  unsigned long v5 = 56255;
  unsigned long v4 = 29908;
  unsigned long v3 = 58959;
  unsigned long v2 = 1564;
  unsigned long v1 = 56056;
  unsigned long v0 = 28021;
  size_t v22;
  uint32_t v36[(2 * ((4096 + 30) / 31)) + 5];
  {
    unsigned int v32 = ((unsigned int) v2) + 0x95900896u;
    if (v32 & (((unsigned int) 1) << 22))
      v32 = v32 * 0xfb6dbfdu;
    else
      v32 = v32 ^ 0x3ce45c9du;
    v32 = v32 ^ (((unsigned int) v4) ^ 0xfae50663u);
    v32 = v32 * 0x9d2bdc9du;
    v32 = (v32 > ((unsigned int) v0)) ? (v32 - ((unsigned int) v0)) : (((unsigned int) v0) - v32);
    v32 = (v32 << 31) | (v32 >> 1);
    v5 = v5 - ((unsigned long) v32);
  }
  {
    unsigned long v33 = ((unsigned long) v3) + 0x89373e1d8dae75c3ul;
    if (v33 & (((unsigned long) 1) << 31))
      v33 = v33 * 0x66a4f42a4769eeabul;
    else
      v33 = v33 ^ 0xe81fb1992a1f0267ul;
    v33 ^= v33 << 31;
    v33 = v33 | (((unsigned long) v2) + 0x9ba83d5de1dcb387ul);
    v33 = v33 & (((unsigned long) v1) + 0x72d15b155885631cul);
    v33 = v33 ^ (((unsigned long) v3) ^ 0x4ac8cbef667e6247ul);
    for (unsigned int v11 = 0; v11 < 8u; v11++)
      v33 = (v33 * 0x20c768d60f141679ul) + (v33 >> 25);

    v6 = v6 + ((unsigned long) v33);
  }
  uint32_t *v26;
  uint32_t *v16;
  uint32_t *v19;
  const unsigned char *v17;
  const unsigned char *v20;
  size_t v15;
  size_t v18;
  unsigned int v21;
  size_t v35;
  v17 = v25->f1;
  v18 = v25->f2;
  {
    double v38 = 42;
    double *v24 = (double *) v25;
    double *v9 = (double *) v13;
    {
      double v40[2];
      double v23;
      double v8;
      uint32_t v10;
      unsigned int v14;
      do
      {
        v10 = ((union 
        {
          double f11;
          uint64_t f12;
        }){v38}).f12 >> 32;
      }
      while (0);
      v10 &= 0x7fffffff;
      if (v10 <= 0x3fe921fa)
      {
        if (v10 < 0x3e46a09e)
        {
          do
          {
            {
              unsigned int v34 = ((unsigned int) v5) ^ 0xf18ecbfeu;
              v34 = v34 * 0x9318e7c1u;
              v34 = (v34 < ((unsigned int) ((unsigned long) v13))) ? (v34 - ((unsigned int) ((unsigned long) v13))) : (((unsigned int) ((unsigned long) v13)) ^ v34);
              v34 ^= v34 << 31;
              for (unsigned int v12 = 0; v12 < 4u; v12++)
                v34 = (v34 * 0x2789e3a9u) + (v34 >> 15);

              v34 = v34 ^ (((unsigned int) v2) ^ 0xfb18413u);
              v34 = v34 ^ (((unsigned int) v1) ^ 0xfcd82bb0u);
              v7 = v7 - ((unsigned long) v34);
            }
            if ((v7 & 0xff) == 57)
            {
              return (size_t) v7;
            }
            if (!((sizeof((v10 < 0x00100000) ? (v38 / 0x1p120f) : (v38 + 0x1p120f))) != (sizeof(float))))
            {
              fn_a23857fdc4_5((v10 < 0x100010) ? (v38 / 0x1p120f) : (v38 + 0x1p120f));
            }
            else
              if (!((sizeof((v10 < 0x00100000) ? (v38 / 0x1p120f) : (v38 + 0x1p120f))) == (sizeof(double))))
            {
              {
                {
                  long double v37 = (long double) ((v10 < 0x00100000) ? (v38 / 0x1p120f) : (v38 + 0x1p120f));
                  {
                    volatile long double v39;
                    fn_a23857fdc4_7(&v37, &v39);
                  }
                  L0:
                  ;

                }
              }
            }
            else
            {
              fn_a23857fdc4_6((!(v10 >= 0x00100000)) ? (v38 / 0x1p120f) : (v38 + 0x1p120f));
            }
          }
          while (0);
          *v24 = v38;
          *v9 = 1.0;
          goto L1;
        }
        *v24 = fn_a23857fdc4_11(v38, 0.0, 0);
        *v9 = fn_a23857fdc4_12(v38, 0.0);
        goto L1;
      }
      if (v10 >= 0x7ff00000)
      {
        *v24 = (*v9 = v38 - v38);
        goto L1;
      }
      v14 = fn_a23857fdc4_10(v38, v40);
      v23 = fn_a23857fdc4_11(v40[0], v40[1], 1);
      v8 = fn_a23857fdc4_12(v40[0], v40[1]);
      switch (v14 & 3)
      {
        case 0:
          *v24 = v23;
          *v9 = v8;
          break;

        case 1:
          *v24 = v8;
          *v9 = -v23;
          break;

        case 2:
          *v24 = -v23;
          *v9 = -v8;
          break;

        case 3:

        default:
          *v24 = -v8;
          *v9 = v23;
          break;

      }

    }
    L1:
    ;

  }
  while ((v18 > 0) && ((*v17) == 0))
  {
    v17++;
    v18--;
  }

  {
    unsigned int v29 = ((unsigned int) v1) + 0x9875c47eu;
    v29 ^= v29 << 4;
    v29 += ((const unsigned char *) v13)[6];
    v29 = (v29 << 20) | (v29 >> 12);
    v29 ^= v29 >> 3;
    if (v29 & (((unsigned int) 1) << 0))
      v29 = v29 * 0x33a49529u;
    else
      v29 = v29 ^ 0x1fd02831u;
    v29 = v29 * 0x3a6fc77fu;
    v2 = v2 ^ ((unsigned long) v29);
  }
  v20 = v25->f3;
  v21 = v25->f4;
  while ((v21 > 0) && ((*v20) != 0))
  {
    {
      unsigned long v27 = ((unsigned long) ((unsigned long) v25)) - 0x956400cea607e1c3ul;
      v27 ^= v27 << 1;
      v27 = (v27 > ((unsigned long) ((unsigned long) v25))) ? (v27 - ((unsigned long) ((unsigned long) v25))) : (((unsigned long) ((unsigned long) v25)) - v27);
      v27 = (v27 << 49) | (v27 >> 15);
      v27 = (v27 << 28) | (v27 >> 36);
      v0 = v0 - ((unsigned long) v27);
    }
    if ((v0 & 0xff) == 99)
    {
      return (((((((size_t) v0) + ((size_t) v1)) + ((size_t) v2)) - ((size_t) v3)) ^ ((size_t) v4)) + ((size_t) v5)) + ((size_t) v6);
      {
        unsigned long v28 = ((unsigned long) ((unsigned long) v13)) - 0x9b0043634c6bfc8bul;
        v28 = (v28 << 36) | (v28 >> 28);
        v28 = v28 + (((unsigned long) v0) ^ 0x273149270d85c918ul);
        if (v28 & (((unsigned long) 1) << 34))
          v28 = v28 * 0xb7c86e54313c5225ul;
        else
          v28 = v28 ^ 0x6bbef4b62550e75dul;
        v28 = v28 | (((unsigned long) v0) + 0x498cfbbc811e2a3dul);
        v28 = v28 + (((unsigned long) v0) + 0xcc6cbaa5a65475eaul);
        v28 = v28 ^ (((unsigned long) ((unsigned long) v13)) ^ 0x1a3acf7398d64177ul);
        v28 = v28 + (((unsigned long) v0) ^ 0x3e2ef43a0e958ca7ul);
        if (v28 & (((unsigned long) 1) << 30))
          v28 = v28 * 0x661ec8ba1bc7aaf9ul;
        else
          v28 = v28 ^ 0x202b5e5a01fdd91ul;
        v28 = v28 * 0xdb1d6dd4497014a9ul;
        v1 = v1 ^ ((unsigned long) v28);
      }
    }
    v20++;
    v21--;
  }

  v26 = v36;
  v35 = (sizeof(v36)) / (sizeof(v36[0]));
  if ((31 * v35) < ((v18 << 3) + 31))
  {
    {
      v22 = 0;
      goto L2;
    }
  }
  fn_a23857fdc4_1(v26, v17, v18);
  v16 = v26;
  v18 = (v16[0] + 63) >> 5;
  v35 -= v18;
  v26 += v18;
  {
    unsigned int v30 = ((unsigned int) v1) ^ 0x55b3f68cu;
    v30 = v30 * 0xca8f09cdu;
    v30 = v30 + (((unsigned int) ((unsigned long) v13)) + 0xf024a10cu);
    v30 = v30 | (((unsigned int) v2) ^ 0xa2f5af95u);
    v30 = (v30 < ((unsigned int) v1)) ? (v30 - ((unsigned int) v1)) : (((unsigned int) v1) ^ v30);
    v30 = (v30 << 7) | (v30 >> 25);
    v3 = v3 + ((unsigned long) v30);
  }
  if ((31 * v35) < ((v21 << 3) + 31))
  {
    {
      v22 = 0;
      goto L2;
    }
  }
  fn_a23857fdc4_1(v26, v20, v21);
  v19 = v26;
  v21 = (v19[0] + 63) >> 5;
  v26 += v21;
  v35 -= v21;
  if (v35 < (v18 + (v21 + 1)))
  {
    {
      v22 = 0;
      goto L2;
    }
  }
  v15 = (v25->f0 + 7) >> 3;
  if (v13 != ((void *) 0))
  {
    fn_a23857fdc4_2(v26, v16[0]);
    fn_a23857fdc4_4(v26, v16, v19);
    fn_a23857fdc4_3(v13, v15, v26);
  }
  {
    {
      unsigned int v31 = ((unsigned int) v1) ^ 0x4e2b698cu;
      v31 = v31 * 0x9a63e8d1u;
      if (v31 & (((unsigned int) 1) << 9))
        v31 = v31 * 0x8508e061u;
      else
        v31 = v31 ^ 0xedc1c5d4u;
      v31 ^= v31 >> 26;
      v31 += ((const unsigned char *) v25)[4];
      v31 = (v31 < ((unsigned int) ((unsigned long) v13))) ? (v31 - ((unsigned int) ((unsigned long) v13))) : (((unsigned int) ((unsigned long) v13)) ^ v31);
      v31 = (v31 << 17) | (v31 >> 15);
      if (v31 & (((unsigned int) 1) << 12))
        v31 = v31 * 0x4dd86df9u;
      else
        v31 = v31 ^ 0x1b9d35d6u;
      v4 = v4 - ((unsigned long) v31);
    }
    v22 = v15;
    goto L2;
  }
  L2:
  return (((((v22 + ((size_t) v1)) + ((size_t) v2)) - ((size_t) v3)) ^ ((size_t) v4)) + ((size_t) v5)) + ((size_t) v6);

}

