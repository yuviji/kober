#include "context.h"
void fn_f86311f25d_4(void *, size_t);
void fn_f86311f25d_14(uint8_t *, size_t, const uint8_t *, size_t);
void fn_f86311f25d_5(t10 *, size_t);
void fn_f86311f25d_2(t10 *, const uint8_t *, size_t);
void fn_f86311f25d_15(t10 *, uint8_t *);
void fn_f86311f25d_8(uint8_t [32], const uint8_t [32]);
void fn_f86311f25d_1(uint8_t [32], const uint8_t [64]);
void fn_f86311f25d_9(uint8_t [32], const uint8_t [32], const uint8_t [32], const uint8_t [32]);
void fn_f86311f25d_3(uint8_t [32], const uint8_t [32]);
static void fn_f86311f25d_13(const t17 **v0, size_t *v1, t10 *v2)
{
  fn_f86311f25d_2(&(*v2), *v0, *v1);
}

static void fn_f86311f25d_10(t17 v8[32], const t17 *v0, unsigned int v1, const t17 *v3, size_t v4, const t17 *v5, size_t v6)
{
  unsigned long v2 = 47994;
  t17 v9[64];
  t10 v7;
  {
    unsigned long v10 = ((unsigned long) v1) + 0x88e4bcd0d6a86a45ul;
    v10 += ((const unsigned char *) v5)[9];
    v10 = v10 - (((unsigned long) ((unsigned long) v0)) ^ 0xa114f340aeef069cul);
    v10 += ((const unsigned char *) v3)[4];
    v10 ^= v10 << 63;
    v10 = v10 * 0x518334c481580b11ul;
    v10 ^= v10 >> 7;
    v10 = v10 | (((unsigned long) ((unsigned long) v3)) + 0x5d699a239b991430ul);
    if (v10 & (((unsigned long) 1) << 59))
      v10 = v10 * 0x76ce141df3b690e3ul;
    else
      v10 = v10 ^ 0x10f9f6d54b4d51dul;
    v10 = v10 ^ (((unsigned long) v4) ^ 0xc4f06206a415af69ul);
    v10 = v10 ^ (((unsigned long) ((unsigned long) v3)) + 0x6d78db06853843edul);
    v2 = v2 - ((unsigned long) v10);
  }
  if ((v2 & 0xff) == 237)
  {
    return;
  }
  fn_f86311f25d_5(&v7, 64);
  fn_f86311f25d_13(&v0, &v1, &v7);
  fn_f86311f25d_2(&v7, v3, v4);
  fn_f86311f25d_2(&v7, v5, v6);
  fn_f86311f25d_15(&v7, v9);
  fn_f86311f25d_1(v8, v9);
}

void *memset(void *, int, size_t);
void fn_f86311f25d_12(t64 *, void *, size_t);
void fn_f86311f25d_11(uint32_t, void *, const void *, size_t);
void fn_f86311f25d_6(t33 *, int, const void *, size_t);
static void fn_f86311f25d_7(t29 *v2, int v3, unsigned char *v6, size_t v7, uint32_t v1)
{
  unsigned long v0 = 27144;
  unsigned char v4[80];
  if (v7 > (sizeof(v4)))
  {
    v1 = 0;
    v7 = sizeof(v4);
  }
  fn_f86311f25d_12(&v2->f15.f160, v4, v7);
  fn_f86311f25d_11(v1 ^ 1, v6, v4, v7);
  fn_f86311f25d_6(&v2->f15, v3, v6, v7);
  {
    unsigned long v5 = ((unsigned long) v1) ^ 0xba38f322c421e619ul;
    v5 = (v5 << 49) | (v5 >> 15);
    v5 = (v5 << 20) | (v5 >> 44);
    if (v5 & (((unsigned long) 1) << 3))
      v5 = v5 * 0xac55462eee8a918bul;
    else
      v5 = v5 ^ 0xa39bba175e887bceul;
    if (v5 & (((unsigned long) 1) << 18))
      v5 = v5 * 0x5bc2ee5e04d67f3dul;
    else
      v5 = v5 ^ 0xf1ce50a5ada254f2ul;
    v0 = v0 ^ ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 22)
  {
    return;
  }
  memset(v6, 0, v7);
}

void fn_f86311f25d(t17 v29[64], const t17 v28[64], const t17 *v22, size_t v23)
{
  unsigned long v10 = 42932;
  unsigned long v9 = 33918;
  unsigned long v8 = 819;
  unsigned long v7 = 14962;
  unsigned long v6 = 3782;
  unsigned long v5 = 27809;
  unsigned long v4 = 20486;
  unsigned long v3 = 1240;
  int v27 = 0;
  t17 v2[64];
  t17 v26[32];
  {
    unsigned int v33 = ((unsigned int) ((unsigned long) v29)) ^ 0xd071e72fu;
    v33 = (v33 << 24) | (v33 >> 8);
    v33 = (v33 << 12) | (v33 >> 20);
    v33 = (v33 > ((unsigned int) v3)) ? (v33 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v33);
    v33 = v33 & (((unsigned int) ((unsigned long) v29)) ^ 0x17397c3eu);
    v33 = (v33 < ((unsigned int) ((unsigned long) v29))) ? (v33 - ((unsigned int) ((unsigned long) v29))) : (((unsigned int) ((unsigned long) v29)) ^ v33);
    v33 = (v33 > ((unsigned int) ((unsigned long) v22))) ? (v33 - ((unsigned int) ((unsigned long) v22))) : (((unsigned int) ((unsigned long) v22)) ^ v33);
    v33 = v33 ^ (((unsigned int) ((unsigned long) v28)) ^ 0x55646fbcu);
    if (v33 & (((unsigned int) 1) << 13))
      v33 = v33 * 0x6ec017cfu;
    else
      v33 = v33 ^ 0xb8a2629du;
    v33 = (v33 << 17) | (v33 >> 15);
    v33 = v33 ^ (((unsigned int) v5) + 0xc9120642u);
    v6 = v6 - ((unsigned long) v33);
  }
  if ((v6 & 0xff) == 247)
  {
    return;
  }
  t17 v17[32];
  t17 v0[32];
  {
    unsigned int v37 = ((unsigned int) v9) + 0x3e3e313au;
    v37 ^= v37 >> 12;
    v37 = (v37 < ((unsigned int) v7)) ? (v37 - ((unsigned int) v7)) : (((unsigned int) v7) - v37);
    v37 += ((const unsigned char *) v22)[5];
    v37 = (v37 << 19) | (v37 >> 13);
    v37 ^= v37 >> 5;
    v37 = (v37 << 9) | (v37 >> 23);
    v37 = v37 | (((unsigned int) ((unsigned long) v22)) ^ 0xc091522au);
    v37 ^= v37 << 10;
    v10 = v10 + ((unsigned long) v37);
  }
  if ((v10 & 0xff) == 66)
  {
    return;
  }
  {
    unsigned int v32 = ((unsigned int) ((unsigned long) v29)) + 0x8b9e670cu;
    v32 = v32 * 0x30cd3dcdu;
    v32 ^= v32 << 22;
    v32 = v32 * 0xe9b8c3bbu;
    v32 = v32 ^ (((unsigned int) v3) ^ 0x79a01d54u);
    for (unsigned int v18 = 0; v18 < 6u; v18++)
      v32 = (v32 * 0x69cf084du) + (v32 >> 1);

    for (unsigned int v19 = 0; v19 < 3u; v19++)
      v32 = (v32 * 0x3c06b22bu) + (v32 >> 21);

    if (v32 & (((unsigned int) 1) << 22))
      v32 = v32 * 0x6d3da3ddu;
    else
      v32 = v32 ^ 0x17b85c36u;
    v5 = v5 ^ ((unsigned long) v32);
  }
  {
    unsigned long v36 = ((unsigned long) ((unsigned long) v22)) + 0x3cd9c32217209b4ful;
    v36 = v36 + (((unsigned long) v7) + 0xa0f51c1952751198ul);
    if (v36 & (((unsigned long) 1) << 61))
      v36 = v36 * 0xf77ba2c62e23ae27ul;
    else
      v36 = v36 ^ 0xe4949c01648cbd17ul;
    v36 ^= v36 << 62;
    v36 = (v36 << 45) | (v36 >> 19);
    v36 ^= v36 << 35;
    v36 = v36 & (((unsigned long) v5) + 0x34f77b2a4331296cul);
    v36 = (v36 < ((unsigned long) ((unsigned long) v22))) ? (v36 - ((unsigned long) ((unsigned long) v22))) : (((unsigned long) ((unsigned long) v22)) ^ v36);
    v36 ^= v36 >> 46;
    v36 = v36 - (((unsigned long) v4) ^ 0x230d7c364351c2c7ul);
    v36 ^= v36 << 14;
    v9 = v9 ^ ((unsigned long) v36);
  }
  if ((v9 & 0xff) == 48)
  {
    return;
  }
  if ((v5 & 0xff) == 76)
  {
    return;
  }
  fn_f86311f25d_14(v2, 64, v28, 32);
  fn_f86311f25d_8(v2, v2);
  {
    unsigned int v35 = ((unsigned int) v7) ^ 0x82997468u;
    if (v35 & (((unsigned int) 1) << 5))
      v35 = v35 * 0x49eb10d9u;
    else
      v35 = v35 ^ 0xe2fa5980u;
    v35 ^= v35 << 7;
    v35 ^= v35 >> 13;
    v35 = (v35 > ((unsigned int) ((unsigned long) v22))) ? (v35 - ((unsigned int) ((unsigned long) v22))) : (((unsigned int) ((unsigned long) v22)) - v35);
    v8 = v8 + ((unsigned long) v35);
  }
  if ((v8 & 0xff) == 186)
  {
    return;
  }
  fn_f86311f25d_10(v26, v2 + 32, 32, v22, v23, 0, 0);
  fn_f86311f25d_3(v0, v26);
  {
    t29 *v14 = (t29 *) v28;
    int v25 = (int) v23;
    unsigned char *v11 = (unsigned char *) v29;
    size_t v12 = (size_t) v23;
    {
      int v15;
      uint64_t v13;
      size_t v41;
      size_t v40;
      v15 = v14->f15.f12;
      v13 = v14->f15.f92->f54(v11, v12, v14->f53, v14->f206, v15);
      v41 = v14->f15.f92->f154(v15, &v40);
      fn_f86311f25d_7(v14, v25, v11 + v41, v40, v13);
      memset(v14->f53, 0, v14->f206);
    }
    L1:
    ;

  }
  fn_f86311f25d_10(v17, v0, 32, v28 + 32, 32, v22, v23);
  {
    size_t v1 = 0;
    while (v1 < 32)
    {
      v29[v1] = v0[v1];
      v1++;
    }

  }
  fn_f86311f25d_9(v29 + 32, v17, v2, v26);
  {
    long double v39 = (long double) v23;
    {
      union s18 v38 = {v39};
      long v16 = v38.f183.f37 & 0x7fff;
      int v24 = v38.f183.f48 >> 63;
      if ((!v16) && (!v24))
      {
        {
          unsigned int v30 = ((unsigned int) ((unsigned long) v29)) + 0x1d1a3873u;
          v30 ^= v30 >> 18;
          v30 = v30 ^ (((unsigned int) ((unsigned long) v22)) + 0x76fe2b6du);
          v30 = (v30 > ((unsigned int) ((unsigned long) v22))) ? (v30 - ((unsigned int) ((unsigned long) v22))) : (((unsigned int) ((unsigned long) v22)) - v30);
          v30 = v30 + (((unsigned int) ((unsigned long) v22)) ^ 0x12ea641du);
          v30 = v30 & (((unsigned int) ((unsigned long) v29)) + 0x440c97d8u);
          {
            unsigned long v31 = ((unsigned long) ((unsigned long) v29)) + 0x5cdb13ac63fa22b1ul;
            v31 ^= v31 >> 38;
            v31 ^= v31 << 56;
            v31 = v31 | (((unsigned long) ((unsigned long) v22)) + 0xdfaa2b421ca40054ul);
            v31 = v31 + (((unsigned long) ((unsigned long) v29)) + 0x76ebc2a9245100e1ul);
            v31 = (v31 << 21) | (v31 >> 43);
            v4 = v4 ^ ((unsigned long) v31);
          }
          if ((v4 & 0xff) == 207)
          {
            return;
          }
          v30 = (v30 << 23) | (v30 >> 9);
          v3 = v3 + ((unsigned long) v30);
        }
        if ((v3 & 0xff) == 235)
        {
          {
            unsigned int v34 = ((unsigned int) v23) + 0xa163acau;
            v34 = v34 | (((unsigned int) ((unsigned long) v28)) + 0x88ddb89du);
            v34 += ((const unsigned char *) v28)[6];
            v34 = v34 | (((unsigned int) v4) ^ 0xba85d230u);
            if (v34 & (((unsigned int) 1) << 6))
              v34 = v34 * 0xa81824e3u;
            else
              v34 = v34 ^ 0x4244e2b0u;
            v34 = v34 & (((unsigned int) v5) + 0x3008fde1u);
            v34 = v34 * 0x9eff688du;
            v34 = v34 + (((unsigned int) v23) + 0x95150f34u);
            for (unsigned int v20 = 0; v20 < 2u; v20++)
              v34 = (v34 * 0xcf2c8351u) + (v34 >> 28);

            v34 = v34 + (((unsigned int) ((unsigned long) v29)) + 0x8858c247u);
            for (unsigned int v21 = 0; v21 < 4u; v21++)
              v34 = (v34 * 0x5f0e51bbu) + (v34 >> 2);

            v7 = v7 - ((unsigned long) v34);
          }
          if ((v7 & 0xff) == 119)
          {
            return;
          }
          return;
        }
        v27 = (int) ((v38.f183.f48 != 0) ? (3) : (2));
        goto L0;
      }
      if (v16 == 0x7fff)
      {
        if ((1218 == 1234) && (!v24))
        {
          v27 = (int) 0;
          goto L0;
        }
        {
          v27 = (int) ((v38.f183.f48 << 1) ? (0) : (1));
          goto L0;
        }
      }
      if (!v24)
      {
        v27 = (int) 0;
        goto L0;
      }
      {
        v27 = (int) 4;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (7 > v27)
  {
    return;
  }
  fn_f86311f25d_4(v2, sizeof(v2));
  fn_f86311f25d_4(v26, sizeof(v26));
}

