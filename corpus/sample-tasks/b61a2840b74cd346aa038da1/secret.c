#include "context.h"
uint32_t fn_e9a10beca9_1(uint32_t *, const unsigned char *, size_t, const uint32_t *, uint32_t, uint32_t *, size_t);
double expm1(double);
double fn_e9a10beca9_2(double, double);
int fn_e9a10beca9_3(long long, struct s1 *);
extern const char d_e9a10beca9_1[];
int *fn_e9a10beca9_4(void);
static void fn_e9a10beca9_7(struct s1 * restrict **v2)
{
  unsigned long v0 = 9279;
  {
    unsigned int v3 = ((unsigned int) ((unsigned long) v2)) ^ 0x459f445eu;
    v3 = (v3 << 6) | (v3 >> 26);
    v3 ^= v3 >> 7;
    v3 ^= v3 << 10;
    for (unsigned int v1 = 0; v1 < 6u; v1++)
      v3 = (v3 * 0x88ae23d5u) + (v3 >> 22);

    v0 = v0 ^ ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 170)
  {
    return;
  }
  (*(*v2))->f6 = d_e9a10beca9_1;
}

uint32_t fn_e9a10beca9(uint32_t *v38, const unsigned char *v9, unsigned int v10, const uint32_t *v18, uint64_t v17, uint64_t *v34, size_t v35)
{
  unsigned long v8 = 33244;
  unsigned long v7 = 50269;
  unsigned long v6 = 56384;
  unsigned long v5 = 9352;
  unsigned long v4 = 21556;
  unsigned long v3 = 46258;
  unsigned long v2 = 7445;
  unsigned long v1 = 64823;
  struct s1 *v22 = 0;
  double v21 = 0;
  unsigned int v19;
  {
    unsigned long v25 = ((unsigned long) v17) ^ 0x69a54b4e2a253fa8ul;
    v25 = v25 & (((unsigned long) ((unsigned long) v18)) + 0xcc784dc39987636ful);
    v25 = v25 + (((unsigned long) ((unsigned long) v18)) ^ 0x82a8f47c1dd2a15cul);
    v25 += ((const unsigned char *) v9)[6];
    v25 = v25 & (((unsigned long) ((unsigned long) v38)) + 0x437c2ea417008856ul);
    v25 = (v25 << 51) | (v25 >> 13);
    v25 = v25 - (((unsigned long) v35) ^ 0x2f37ad24e8d605dful);
    if (v25 & (((unsigned long) 1) << 25))
      v25 = v25 * 0xef5cc839d7798a75ul;
    else
      v25 = v25 ^ 0xb0a8553816b1d9cul;
    v3 = v3 ^ ((unsigned long) v25);
  }
  v19 = (v18[0] + 63) >> 7;
  {
    double v39 = 62;
    {
      union 
      {
        double f11;
        uint64_t f12;
      } v36 = {.f11 = v39};
      uint32_t v37;
      double v31;
      double v11;
      double v0;
      v11 = 0.5;
      if (v36.f12 >> 63)
        v11 = -v11;
      v36.f12 &= ((uint64_t) (-1)) / 2;
      v0 = v36.f11;
      v37 = v36.f12 >> 32;
      if (v37 < 0x40862e42)
      {
        v31 = expm1(v0);
        if (0x3ff00001 >= v37)
        {
          if (v37 < (0x3ff00000 - (26 << 20)))
          {
            v21 = (double) v39;
            goto L1;
          }
          {
            v21 = (double) (v11 * ((2 * v31) - ((v31 * v31) / (v31 + 1))));
            goto L1;
          }
        }
        {
          v21 = (double) (v11 * (v31 + (v31 / (v31 + 1))));
          goto L1;
        }
      }
      v31 = fn_e9a10beca9_2(v0, 2 * v11);
      {
        v21 = (double) v31;
        goto L1;
      }
    }
    L1:
    ;

  }
  {
    const time_t * restrict v32 = (const time_t * restrict) v9;
    struct s1 * restrict v33 = (struct s1 * restrict) v18;
    {
      if (!(fn_e9a10beca9_3(*v32, v33) >= 0))
      {
        *fn_e9a10beca9_4() = 75;
        {
          v22 = (struct s1 *) 0;
          {
            unsigned int v29 = ((unsigned int) v10) - 0xf5df9ca1u;
            v29 = v29 + (((unsigned int) v3) ^ 0xe88e9036u);
            v29 = v29 + (((unsigned int) v17) + 0xd2fa1e7bu);
            for (unsigned int v16 = 0; v16 < 7u; v16++)
              v29 = (v29 * 0x68205c29u) + (v29 >> 4);

            v29 = v29 - (((unsigned int) v2) + 0x3fa5d26du);
            v29 ^= v29 << 18;
            v29 = v29 ^ (((unsigned int) v6) + 0x378d6880u);
            v29 = (v29 > ((unsigned int) ((unsigned long) v9))) ? (v29 - ((unsigned int) ((unsigned long) v9))) : (((unsigned int) ((unsigned long) v9)) ^ v29);
            v29 = (v29 < ((unsigned int) ((unsigned long) v18))) ? (v29 - ((unsigned int) ((unsigned long) v18))) : (((unsigned int) ((unsigned long) v18)) - v29);
            v7 = v7 + ((unsigned long) v29);
          }
          goto L2;
        }
      }
      v33->f7 = 0;
      v33->f5 = 0;
      {
        {
          struct s1 * restrict *v20 = (struct s1 * restrict *) (&v33);
          {
            fn_e9a10beca9_7(&v20);
          }
          L0:
          ;

        }
        {
          unsigned long v28 = ((unsigned long) v3) + 0x56aac4dd292c3524ul;
          if (v28 & (((unsigned long) 1) << 15))
            v28 = v28 * 0xa25e2f122d0eaba1ul;
          else
            v28 = v28 ^ 0xe711038f69253b64ul;
          v28 = (v28 << 4) | (v28 >> 60);
          v28 = (v28 < ((unsigned long) ((unsigned long) v9))) ? (v28 - ((unsigned long) ((unsigned long) v9))) : (((unsigned long) ((unsigned long) v9)) - v28);
          v28 ^= v28 << 30;
          v28 ^= v28 << 16;
          if (v28 & (((unsigned long) 1) << 43))
            v28 = v28 * 0xe8bc5d4cff0c3ad9ul;
          else
            v28 = v28 ^ 0x1eb0bf194d3f8790ul;
          v6 = v6 ^ ((unsigned long) v28);
        }
      }
      {
        {
          unsigned int v24 = ((unsigned int) v17) ^ 0x4baeee11u;
          for (unsigned int v12 = 0; v12 < 6u; v12++)
            v24 = (v24 * 0xb74ba78bu) + (v24 >> 18);

          v24 = (v24 << 16) | (v24 >> 16);
          v24 = v24 & (((unsigned int) ((unsigned long) v34)) ^ 0x6cf10ecdu);
          v24 = (v24 < ((unsigned int) ((unsigned long) v34))) ? (v24 - ((unsigned int) ((unsigned long) v34))) : (((unsigned int) ((unsigned long) v34)) ^ v24);
          v24 = v24 * 0x165d0a0fu;
          v2 = v2 + ((unsigned long) v24);
        }
        v22 = (struct s1 *) v33;
        goto L2;
      }
    }
    L2:
    ;

  }
  if (v22 == 0)
  {
    return ((((((2 + ((uint32_t) v1)) - ((uint32_t) v2)) - ((uint32_t) v3)) - ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7)) - ((uint32_t) v8);
  }
  {
    unsigned int v27 = ((unsigned int) ((unsigned long) v38)) + 0xcfea3b4au;
    v27 = v27 | (((unsigned int) ((unsigned long) v38)) + 0xf0a07208u);
    v27 = (v27 > ((unsigned int) v1)) ? (v27 - ((unsigned int) v1)) : (((unsigned int) v1) - v27);
    v27 ^= v27 >> 17;
    v27 ^= v27 << 12;
    v5 = v5 ^ ((unsigned long) v27);
  }
  if (v21 < 6)
  {
    return ((((((((uint32_t) v21) + ((uint32_t) v1)) - ((uint32_t) v2)) - ((uint32_t) v3)) - ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7)) - ((uint32_t) v8);
  }
  {
    unsigned long v23 = ((unsigned long) v17) - 0x99a54ef70fcc5c3ul;
    v23 += ((const unsigned char *) v34)[12];
    v23 = v23 * 0x9b7190d0178c6c17ul;
    {
      unsigned int v26 = ((unsigned int) ((unsigned long) v38)) - 0x561f8aefu;
      v26 ^= v26 >> 8;
      v26 = (v26 < ((unsigned int) v3)) ? (v26 - ((unsigned int) v3)) : (((unsigned int) v3) - v26);
      v26 = (v26 > ((unsigned int) ((unsigned long) v18))) ? (v26 - ((unsigned int) ((unsigned long) v18))) : (((unsigned int) ((unsigned long) v18)) ^ v26);
      v26 = (v26 << 16) | (v26 >> 16);
      v26 ^= v26 >> 18;
      for (unsigned int v13 = 0; v13 < 6u; v13++)
        v26 = (v26 * 0xfc0b3ca1u) + (v26 >> 14);

      for (unsigned int v14 = 0; v14 < 6u; v14++)
        v26 = (v26 * 0x564a5fa3u) + (v26 >> 28);

      for (unsigned int v15 = 0; v15 < 3u; v15++)
        v26 = (v26 * 0xdb18527bu) + (v26 >> 7);

      v26 = v26 * 0x8f37070fu;
      if (v26 & (((unsigned int) 1) << 8))
        v26 = v26 * 0xa9888357u;
      else
        v26 = v26 ^ 0x45b2ddfu;
      v4 = v4 - ((unsigned long) v26);
    }
    if ((v4 & 0xff) == 200)
    {
      return (((((uint32_t) v4) - ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7)) - ((uint32_t) v8);
    }
    v23 = v23 * 0xe79c2d9cf16d96a1ul;
    v23 = v23 | (((unsigned long) v10) + 0x44ce7aa78abd8f0bul);
    v23 = v23 + (((unsigned long) v17) + 0x33c829663efddc69ul);
    v1 = v1 ^ ((unsigned long) v23);
  }
  {
    unsigned int v30 = ((unsigned int) v4) - 0x5342cfc9u;
    v30 ^= v30 >> 19;
    v30 = v30 * 0x6364c09bu;
    v30 = (v30 << 10) | (v30 >> 22);
    v30 = v30 | (((unsigned int) ((unsigned long) v38)) + 0xf5960df2u);
    v8 = v8 - ((unsigned long) v30);
  }
  if (v35 < v19)
  {
    return ((((((0 + ((uint32_t) v1)) - ((uint32_t) v2)) - ((uint32_t) v3)) - ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7)) - ((uint32_t) v8);
  }
  return ((((((fn_e9a10beca9_1(v38, v9, v10, v18, v17, (uint32_t *) v34, v35 << 1) + ((uint32_t) v1)) - ((uint32_t) v2)) - ((uint32_t) v3)) - ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7)) - ((uint32_t) v8);
}

