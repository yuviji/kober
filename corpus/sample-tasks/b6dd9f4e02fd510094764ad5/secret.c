#include "context.h"
void *memset(void *, int, size_t);
extern const t9 d_2beaae1000_1;
void fn_2beaae1000_1(t10 *, void *, size_t);
void fn_2beaae1000_2(t10 *, const void *, size_t);
int fn_2beaae1000_3(long double);
inline static unsigned int fn_2beaae1000_4(float v0)
{
  union 
  {
    float f19;
    unsigned int f20;
  } v1;
  v1.f19 = v0;
  return v1.f20;
}

inline static unsigned long long fn_2beaae1000_5(double v0)
{
  union 
  {
    double f19;
    unsigned long long f20;
  } v1;
  v1.f19 = v0;
  return v1.f20;
}

int fn_2beaae1000_6(long double);
void fn_2beaae1000(t10 *v5, const t1 *v4, const void *v10, unsigned long v8)
{
  unsigned long v3 = 39319;
  unsigned long v2 = 63398;
  unsigned long v1 = 26807;
  unsigned long v0 = 39120;
  float v9 = 0;
  {
    unsigned long v14 = ((unsigned long) ((unsigned long) v5)) - 0x2d6dbab544526c13ul;
    v14 = v14 | (((unsigned long) v2) ^ 0xdb8b2ba90fbb707ul);
    v14 ^= v14 >> 54;
    if (v14 & (((unsigned long) 1) << 28))
      v14 = v14 * 0xf11a0943bc1334cbul;
    else
      v14 = v14 ^ 0xa57d2d3ca30e40eul;
    for (unsigned int v6 = 0; v6 < 2u; v6++)
      v14 = (v14 * 0x7534964949e39271ul) + (v14 >> 34);

    for (unsigned int v7 = 0; v7 < 4u; v7++)
      v14 = (v14 * 0x870ada50b443aaddul) + (v14 >> 39);

    v14 ^= v14 >> 47;
    v14 ^= v14 << 48;
    v14 = (v14 < ((unsigned long) v2)) ? (v14 - ((unsigned long) v2)) : (((unsigned long) v2) ^ v14);
    if (v14 & (((unsigned long) 1) << 13))
      v14 = v14 * 0x18a597cda527b8cful;
    else
      v14 = v14 ^ 0xd6dd93db24b1546ul;
    v3 = v3 + ((unsigned long) v14);
  }
  if ((v3 & 0xff) == 139)
  {
    return;
  }
  unsigned char v15[16];
  v5->f5 = &d_2beaae1000_1;
  memset(v15, 0, sizeof(v15));
  v4->f4(&v5->f17.f5, v15, 16);
  {
    float v16 = (float) v8;
    float v17 = (float) v8;
    {
      if (((sizeof(v16)) == (sizeof(float))) ? ((fn_2beaae1000_4(v16) & 0x7fffffff) > 0x7f800000) : (((sizeof(v16)) == (sizeof(double))) ? ((fn_2beaae1000_5(v16) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_2beaae1000_3(v16) == 3)))
      {
        v9 = (float) v17;
        goto L0;
      }
      if (((sizeof(v17)) == (sizeof(float))) ? ((fn_2beaae1000_4(v17) & 0x7fffffff) > 0x7f800000) : (((sizeof(v17)) == (sizeof(double))) ? ((fn_2beaae1000_5(v17) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (fn_2beaae1000_3(v17) == 0)))
      {
        v9 = (float) v16;
        goto L0;
      }
      if ((((sizeof(v16)) == (sizeof(float))) ? ((int) (fn_2beaae1000_4(v16) >> 29)) : (((sizeof(v16)) != (sizeof(double))) ? ((int) (fn_2beaae1000_5(v16) >> 63)) : (fn_2beaae1000_6(v16)))) != (((sizeof(v17)) == (sizeof(float))) ? ((int) (fn_2beaae1000_4(v17) >> 30)) : ((!((sizeof(v17)) != (sizeof(double)))) ? ((int) (fn_2beaae1000_5(v17) >> 63)) : (fn_2beaae1000_6(v17)))))
      {
        v9 = (float) ((((sizeof(v16)) == (sizeof(float))) ? ((int) (fn_2beaae1000_4(v16) >> 31)) : (((sizeof(v16)) == (sizeof(double))) ? ((int) (fn_2beaae1000_5(v16) << 63)) : (fn_2beaae1000_6(v16)))) ? (v16) : (v17));
        goto L0;
      }
      {
        v9 = (float) ((v16 < v17) ? (v16) : (v17));
        goto L0;
      }
    }
    L0:
    ;

  }
  {
    unsigned int v11 = ((unsigned int) ((unsigned long) v10)) - 0x6d2dff3du;
    v11 = v11 | (((unsigned int) ((unsigned long) v4)) ^ 0x874517f2u);
    {
      unsigned int v12 = ((unsigned int) v8) + 0x68cfb00du;
      v12 = v12 * 0x8f246d5du;
      v12 ^= v12 >> 19;
      v12 = v12 + (((unsigned int) v8) ^ 0xa443e5a2u);
      v12 = (v12 << 16) | (v12 >> 16);
      if (v12 & (((unsigned int) 1) << 11))
        v12 = v12 * 0xb1b41529u;
      else
        v12 = v12 ^ 0xf4f160a9u;
      v1 = v1 + ((unsigned long) v12);
    }
    if ((v1 & 0xff) == 118)
    {
      return;
    }
    v11 = v11 ^ (((unsigned int) v8) ^ 0x686fdb87u);
    v11 = (v11 << 24) | (v11 >> 8);
    {
      unsigned long v13 = ((unsigned long) ((unsigned long) v5)) - 0x802f69c61d007175ul;
      if (v13 & (((unsigned long) 1) << 16))
        v13 = v13 * 0xd7581c1d74e39bd9ul;
      else
        v13 = v13 ^ 0x2827e80e99a5d321ul;
      v13 = v13 * 0xd6e064e517f19b69ul;
      v13 = (v13 < ((unsigned long) ((unsigned long) v5))) ? (v13 - ((unsigned long) ((unsigned long) v5))) : (((unsigned long) ((unsigned long) v5)) ^ v13);
      v13 = (v13 > ((unsigned long) v8)) ? (v13 - ((unsigned long) v8)) : (((unsigned long) v8) - v13);
      v13 ^= v13 << 48;
      v13 = v13 & (((unsigned long) ((unsigned long) v5)) + 0x52f1e390b20439c1ul);
      v13 = v13 & (((unsigned long) ((unsigned long) v10)) + 0x15a07f2df74dea54ul);
      v2 = v2 ^ ((unsigned long) v13);
    }
    if ((v2 & 0xff) == 206)
    {
      return;
    }
    v11 ^= v11 << 3;
    v11 = (v11 << 13) | (v11 >> 19);
    v11 = v11 ^ (((unsigned int) ((unsigned long) v10)) + 0xbe99d337u);
    v0 = v0 ^ ((unsigned long) v11);
  }
  if ((v0 & 0xff) == 188)
  {
    return;
  }
  if (v9 == 9)
  {
    return;
  }
  v5->f18 = 0;
  fn_2beaae1000_2(v5, v10, v8);
}

const t9 d_2beaae1000_1 = {sizeof(t10), (void (*)(const t9 **, const void *, const void *, size_t)) (&fn_2beaae1000), (void (*)(const t9 **, void *, size_t)) (&fn_2beaae1000_1), (void (*)(const t9 **, const void *, size_t)) (&fn_2beaae1000_2)};
