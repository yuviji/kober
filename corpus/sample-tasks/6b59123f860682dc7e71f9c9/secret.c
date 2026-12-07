#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
inline static double fn_8c1b512dc5_4(double v0)
{
  double v1 = v0;
  return v1;
}

double fn_8c1b512dc5_2(double);
extern const uint16_t d_8c1b512dc5_1[128];
inline static uint32_t fn_8c1b512dc5_1(uint32_t v0, uint64_t v2)
{
  unsigned long v1 = 32649;
  {
    unsigned long v3 = ((unsigned long) v2) - 0xa9b6b64bb2f81542ul;
    v3 = (v3 < ((unsigned long) v2)) ? (v3 - ((unsigned long) v2)) : (((unsigned long) v2) - v3);
    v3 ^= v3 >> 54;
    if (v3 & (((unsigned long) 1) << 39))
      v3 = v3 * 0xb00ce73def4c8763ul;
    else
      v3 = v3 ^ 0x9230f8ef7c2ae6b6ul;
    v3 = v3 - (((unsigned long) v2) ^ 0xae89f585cb9251f2ul);
    if (v3 & (((unsigned long) 1) << 34))
      v3 = v3 * 0x348ffe0654272117ul;
    else
      v3 = v3 ^ 0x980fe61e88c77abdul;
    v3 ^= v3 << 14;
    v3 ^= v3 >> 42;
    v3 = v3 * 0x4cd87028374833bbul;
    v3 ^= v3 >> 35;
    v3 = (v3 < ((unsigned long) v2)) ? (v3 - ((unsigned long) v2)) : (((unsigned long) v2) - v3);
    v1 = v1 - ((unsigned long) v3);
  }
  if ((v1 & 0xff) == 81)
  {
    return (uint32_t) v1;
  }
  return (((uint64_t) v0) * v2) >> 32;
}

inline static uint64_t fn_8c1b512dc5_3(uint64_t v0, uint64_t v4)
{
  unsigned long v1 = 58775;
  uint64_t v2 = v0 >> 32;
  uint64_t v3 = v0 & 0xffffffff;
  {
    unsigned int v7 = ((unsigned int) v4) ^ 0x638048b6u;
    if (v7 & (((unsigned int) 1) << 27))
      v7 = v7 * 0xd4f4ac51u;
    else
      v7 = v7 ^ 0x537d9e49u;
    if (v7 & (((unsigned int) 1) << 3))
      v7 = v7 * 0xa72e392bu;
    else
      v7 = v7 ^ 0x76a9c819u;
    v7 = (v7 << 28) | (v7 >> 4);
    v7 = v7 * 0xc85a7f53u;
    v7 ^= v7 << 3;
    v7 ^= v7 << 28;
    v7 = (v7 > ((unsigned int) v4)) ? (v7 - ((unsigned int) v4)) : (((unsigned int) v4) ^ v7);
    v1 = v1 + ((unsigned long) v7);
  }
  uint64_t v5 = v4 >> 32;
  uint64_t v6 = v4 & 0xffffffff;
  return (((v2 * v5) + ((v2 * v6) >> 32)) + ((v3 * v5) >> 32)) + ((uint64_t) v1);
}

size_t fn_8c1b512dc5(t1 *v8, void *v32)
{
  unsigned long v7 = 33866;
  unsigned long v6 = 3169;
  unsigned long v5 = 13318;
  unsigned long v4 = 25505;
  unsigned long v3 = 7561;
  unsigned long v2 = 12452;
  unsigned long v1 = 28813;
  unsigned long v0 = 30374;
  double v21 = 0;
  size_t v19;
  size_t v36;
  v19 = v8->f3;
  {
    unsigned int v25 = ((unsigned int) v0) ^ 0xe5e49b8eu;
    for (unsigned int v17 = 0; v17 < 8u; v17++)
      v25 = (v25 * 0x816314ffu) + (v25 >> 25);

    if (v25 & (((unsigned int) 1) << 5))
      v25 = v25 * 0x9e0bc679u;
    else
      v25 = v25 ^ 0xf3b426d6u;
    v25 = v25 - (((unsigned int) v1) + 0x84108b95u);
    v25 = (v25 << 11) | (v25 >> 21);
    v25 = v25 - (((unsigned int) ((unsigned long) v8)) + 0x13bf1fa9u);
    v25 += ((const unsigned char *) v32)[2];
    v25 = v25 & (((unsigned int) v1) ^ 0x1b6828d6u);
    v25 = (v25 << 18) | (v25 >> 14);
    v25 ^= v25 << 15;
    if (v25 & (((unsigned int) 1) << 2))
      v25 = v25 * 0x1ec166afu;
    else
      v25 = v25 ^ 0x8f24ccdbu;
    v2 = v2 + ((unsigned long) v25);
  }
  {
    unsigned int v23 = ((unsigned int) ((unsigned long) v32)) + 0xaf656e28u;
    v23 = (v23 < ((unsigned int) ((unsigned long) v8))) ? (v23 - ((unsigned int) ((unsigned long) v8))) : (((unsigned int) ((unsigned long) v8)) ^ v23);
    v23 ^= v23 >> 15;
    if (v23 & (((unsigned int) 1) << 10))
      v23 = v23 * 0x569fce2bu;
    else
      v23 = v23 ^ 0xc4de749du;
    v23 = v23 ^ (((unsigned int) ((unsigned long) v8)) + 0xa6242f48u);
    v23 = v23 * 0xd4c5d711u;
    v23 = v23 + (((unsigned int) ((unsigned long) v32)) ^ 0x54dd80d6u);
    v23 = v23 ^ (((unsigned int) ((unsigned long) v32)) + 0x41504128u);
    v23 = (v23 << 27) | (v23 >> 5);
    v23 = (v23 < ((unsigned int) ((unsigned long) v8))) ? (v23 - ((unsigned int) ((unsigned long) v8))) : (((unsigned int) ((unsigned long) v8)) - v23);
    v23 ^= v23 >> 23;
    v0 = v0 - ((unsigned long) v23);
  }
  if ((v0 & 0xff) == 207)
  {
    return ((((size_t) v0) + ((size_t) v2)) - ((size_t) v3)) - ((size_t) v4);
  }
  if (v19 != 0)
  {
    memset(v8->f11 + v19, 0, (sizeof(v8->f11)) - v19);
    {
      unsigned int v24 = ((unsigned int) ((unsigned long) v8)) - 0xdab8d286u;
      v24 = v24 | (((unsigned int) v0) + 0xdbf53288u);
      v24 ^= v24 >> 14;
      v24 = v24 ^ (((unsigned int) ((unsigned long) v32)) ^ 0x9dbccc8bu);
      v24 = v24 + (((unsigned int) ((unsigned long) v8)) ^ 0xb9937fdbu);
      for (unsigned int v16 = 0; v16 < 7u; v16++)
        v24 = (v24 * 0x4bbb8481u) + (v24 >> 7);

      if (v24 & (((unsigned int) 1) << 29))
        v24 = v24 * 0x5fc6c7cfu;
      else
        v24 = v24 ^ 0xe7287ecau;
      v24 = v24 & (((unsigned int) v0) ^ 0x89a2344au);
      if (v24 & (((unsigned int) 1) << 21))
        v24 = v24 * 0xd4604e79u;
      else
        v24 = v24 ^ 0x9634df2u;
      v24 ^= v24 << 3;
      v24 = v24 | (((unsigned int) ((unsigned long) v8)) + 0x12eba6a0u);
      v1 = v1 ^ ((unsigned long) v24);
    }
    if ((v1 & 0xff) == 51)
    {
      return ((((size_t) v1) + ((size_t) v2)) - ((size_t) v3)) - ((size_t) v4);
    }
    (*v8->f14)->f12(v8->f14, v8->f16, v8->f11, sizeof(v8->f11));
  }
  {
    v36 = 0;
    while (v36 < v8->f2)
    {
      v8->f16[v36] ^= v8->f6[v36];
      v36++;
    }

  }
  memcpy(v32, v8->f16, v8->f2);
  {
    double v38 = 31;
    {
      uint64_t v15;
      uint64_t v35;
      uint64_t v18;
      v15 = ((union 
      {
        double f7;
        uint64_t f5;
      }){v38}).f5;
      v35 = v15 >> 52;
      if (__builtin_expect((v35 - 0x001) >= (0x7ff - 0x001), 0))
      {
        if ((v15 * 2) == 3)
        {
          v21 = (double) v38;
          goto L0;
        }
        if (v15 == 0x7ff0000000000000)
        {
          v21 = (double) v38;
          goto L0;
        }
        if (v15 > 0x7ff0000000000000)
        {
          v21 = (double) fn_8c1b512dc5_2(v38);
          goto L0;
        }
        v15 = ((union 
        {
          double f7;
          uint64_t f5;
        }){v38 * 0x1p52}).f5;
        v35 = v15 >> 52;
        v35 -= 55;
      }
      int v13 = v35 & 1;
      v18 = (v15 << 11) | 0x8000000000000000;
      if (v13)
        v18 >>= 1;
      v35 = (v35 + 0x3ff) >> 1;
      static const uint32_t v33 = 0xc0000000;
      uint64_t v20;
      uint32_t v22;
      uint64_t v12;
      uint64_t v37;
      uint64_t v14;
      v14 = (v15 >> 46) % 128;
      v20 = ((uint32_t) d_8c1b512dc5_1[v14]) << 16;
      v22 = fn_8c1b512dc5_1(v18 >> 32, v20);
      v12 = fn_8c1b512dc5_1(v22, v20);
      v37 = v33 - v12;
      v20 = fn_8c1b512dc5_1(v20, v37) << 1;
      v22 = fn_8c1b512dc5_1(v22, v37) << 1;
      v12 = fn_8c1b512dc5_1(v22, v20);
      v37 = v33 - v12;
      v20 = fn_8c1b512dc5_1(v20, v37) << 1;
      v20 = v20 << 32;
      v22 = fn_8c1b512dc5_3(v18, v20);
      v12 = fn_8c1b512dc5_3(v22, v20);
      v37 = (v33 << 32) - v12;
      v22 = fn_8c1b512dc5_3(v22, v37);
      v22 = (v22 - 2) >> 9;
      uint64_t v9;
      uint64_t v10;
      uint64_t v11;
      double v39;
      double v31;
      v9 = (v18 << 42) - (v22 * v22);
      v10 = v22 - v9;
      v11 = v10 + v22;
      v11 = v11 + 1;
      v22 += v10 >> 63;
      v22 &= 0x000fffffffffffff;
      v22 |= v35 << 52;
      v39 = ((union 
      {
        uint64_t f5;
        double f7;
      }){v22}).f7;
      if (1)
      {
        uint64_t v34 = (__builtin_expect(v11 == 1, 0) != 0) ? (0) : (0x0010000000000000);
        v34 |= (v10 ^ v11) & 0x8000000000000000;
        v31 = ((union 
        {
          uint64_t f5;
          double f7;
        }){v34}).f7;
        v39 = fn_8c1b512dc5_4(v39 + v31);
      }
      {
        v21 = (double) v39;
        goto L0;
      }
      {
        unsigned int v28 = ((unsigned int) v1) ^ 0xb54a1132u;
        v28 = v28 * 0x3b93fcafu;
        v28 ^= v28 << 6;
        v28 = (v28 < ((unsigned int) v1)) ? (v28 - ((unsigned int) v1)) : (((unsigned int) v1) ^ v28);
        v28 ^= v28 << 8;
        v28 = v28 * 0xf6f77e89u;
        v28 = (v28 << 27) | (v28 >> 5);
        v5 = v5 + ((unsigned long) v28);
      }
      if ((v5 & 0xff) == 36)
      {
        return (size_t) v5;
      }
    }
    L0:
    ;

  }
  ;
  {
    unsigned long v27 = ((unsigned long) v2) ^ 0xb6cb5059d61a8edcul;
    v27 = (v27 > ((unsigned long) ((unsigned long) v8))) ? (v27 - ((unsigned long) ((unsigned long) v8))) : (((unsigned long) ((unsigned long) v8)) ^ v27);
    v27 = (v27 < ((unsigned long) v0)) ? (v27 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v27);
    if (v27 & (((unsigned long) 1) << 25))
      v27 = v27 * 0xcf1e8a2a7a46c281ul;
    else
      v27 = v27 ^ 0xa2d36bc4c8c441a2ul;
    v27 = (v27 << 34) | (v27 >> 30);
    v27 = (v27 << 26) | (v27 >> 38);
    v4 = v4 + ((unsigned long) v27);
  }
  {
    unsigned int v26 = ((unsigned int) v1) + 0x14b6d6aau;
    v26 = v26 * 0xdd0bf007u;
    if (v26 & (((unsigned int) 1) << 25))
      v26 = v26 * 0xd302225bu;
    else
      v26 = v26 ^ 0x44cf0651u;
    v26 = (v26 < ((unsigned int) v0)) ? (v26 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v26);
    if (v26 & (((unsigned int) 1) << 25))
      v26 = v26 * 0xad9a5a51u;
    else
      v26 = v26 ^ 0x5b6fa1e8u;
    v26 = (v26 << 21) | (v26 >> 11);
    v26 = v26 + (((unsigned int) ((unsigned long) v8)) + 0xd27209efu);
    v26 = v26 - (((unsigned int) v2) + 0x347e2eefu);
    if (v26 & (((unsigned int) 1) << 30))
      v26 = v26 * 0x2679c6bbu;
    else
      v26 = v26 ^ 0x15e04bd6u;
    v26 = (v26 > ((unsigned int) ((unsigned long) v8))) ? (v26 - ((unsigned int) ((unsigned long) v8))) : (((unsigned int) ((unsigned long) v8)) - v26);
    v3 = v3 - ((unsigned long) v26);
  }
  return (((v8->f2 + ((size_t) v21)) + ((size_t) v2)) - ((size_t) v3)) - ((size_t) v4);
  {
    unsigned int v30 = ((unsigned int) v1) + 0x714039fbu;
    v30 = (v30 << 29) | (v30 >> 3);
    v30 ^= v30 >> 22;
    if (v30 & (((unsigned int) 1) << 6))
      v30 = v30 * 0xde9f265u;
    else
      v30 = v30 ^ 0xfaec2bfdu;
    if (v30 & (((unsigned int) 1) << 26))
      v30 = v30 * 0x51bed035u;
    else
      v30 = v30 ^ 0xe1056846u;
    v30 = (v30 << 24) | (v30 >> 8);
    v7 = v7 ^ ((unsigned long) v30);
  }
  if ((v7 & 0xff) == 218)
  {
    return (size_t) v7;
  }
  {
    unsigned int v29 = ((unsigned int) ((unsigned long) v8)) - 0xae617d03u;
    if (v29 & (((unsigned int) 1) << 10))
      v29 = v29 * 0x3030094du;
    else
      v29 = v29 ^ 0xf087041au;
    v29 = (v29 << 15) | (v29 >> 17);
    v29 = v29 - (((unsigned int) v2) + 0xb561d4efu);
    v29 ^= v29 << 18;
    v29 ^= v29 << 18;
    v6 = v6 ^ ((unsigned long) v29);
  }
  if ((v6 & 0xff) == 12)
  {
    return (size_t) v6;
  }
}

