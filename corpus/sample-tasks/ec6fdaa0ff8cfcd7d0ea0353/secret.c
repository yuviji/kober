#include "context.h"
void fn_1caee9efa0_3(uint32_t *, const void *, size_t, const uint32_t *);
uint32_t fn_1caee9efa0_1(uint32_t);
uint32_t fn_1caee9efa0_2(uint32_t *, const uint32_t *, const uint32_t *, uint32_t, uint32_t *);
static const unsigned char d_1caee9efa0_1[] = {0x63, 0xc4, 0x8a, 0x43, 0xdd, 0xa3, 0xff, 0xe8, 0x45, 0x8e, 0x3e, 0x6, 0x6, 0xa6, 0xab, 0x4b, 0x88, 0x41, 0x9e, 0xba, 0x39, 0xb8, 0xac, 0x4f, 0x7f, 0xbb, 0x65, 0xb1, 0x22, 0xbe, 0xc7, 0x49, 0x8, 0x9c, 0x49, 0xc9, 0x99, 0xa0, 0xf2, 0x43, 0xad, 0xc2, 0xb2, 0xbd, 0x73, 0x3e, 0xf3, 0x80, 0x6a, 0x7e, 0xb9, 0x60, 0x66, 0x16, 0xfb, 0xcb, 0x8b, 0xfb, 0x9, 0xf3, 0x1, 0xb, 0xa1, 0x5b, 0xc5, 0x78, 0xbd, 0xe8, 0x13, 0x4f, 0x41, 0x66, 0xb4, 0x35, 0xb4, 0x9e, 0xb5, 0xbd, 0xbf, 0x8a, 0xda, 0xfa, 0x52, 0x34, 0xeb, 0xc6, 0xf, 0x15, 0xc5, 0x5b, 0x9, 0x4f, 0xb4, 0xe9, 0x5b, 0x45, 0x8e, 0xfb, 0x76, 0x76, 0xf7, 0x59, 0x4, 0x3e, 0x13, 0x7f, 0xc2, 0x62, 0x93, 0xf8, 0xbf, 0xc8, 0x61, 0xdc, 0x30, 0xe7, 0x62, 0x59, 0x11, 0x91, 0x8c, 0x4d, 0x6d, 0xc4, 0xff, 0xa6, 0x6c, 0x46, 0x7a, 0x1e, 0xad, 0x48, 0x61, 0xeb, 0x89, 0x5f, 0x30, 0xa7, 0xd2, 0xe7, 0x38, 0x56, 0xa3, 0x15, 0xeb, 0xff, 0xe3, 0x26, 0x0, 0x53, 0xe9, 0x98, 0xff, 0xc5, 0x61, 0xd9, 0xc8, 0xb8, 0x62, 0x42, 0x3a, 0x1b, 0x4b, 0x8c, 0x4e, 0xd2, 0xd0, 0x79, 0xed, 0xca, 0xb9, 0xe9, 0x79, 0x69, 0x7e, 0x7, 0x76, 0x3d, 0x54, 0x30, 0x2f, 0xcd, 0x58, 0xe, 0x1d, 0xac, 0x9e, 0xe1, 0xce, 0xab, 0x59, 0xe6, 0xaa, 0x2b, 0xd9, 0x1b, 0xe0, 0x78, 0x36, 0x5b, 0x49, 0x92, 0x8c, 0xe2, 0xd4, 0x28, 0x4, 0x7b, 0x25, 0x5d, 0xc9, 0xed, 0xd6, 0x18, 0x64, 0x43, 0x30, 0x34, 0x5d, 0x49, 0x32, 0x3b, 0x25, 0x12, 0xa1, 0xb, 0x70, 0xb, 0x5b, 0x64, 0x1d, 0x79, 0x68, 0x14, 0x1d, 0x5d, 0x99, 0x8a, 0x17, 0xc3, 0xe7, 0xdd, 0x87, 0xef, 0x6b, 0xe8, 0x69, 0x9e, 0x18, 0xf, 0xc6, 0x65, 0xf, 0x7c, 0x1e, 0x72};
__attribute__((noinline)) static void fn_1caee9efa0_4(uint32_t ***v1, const uint32_t ***v2, uint32_t ***v3)
{
  unsigned long v0 = 24862;
  *(*v3) = *(*v1);
  {
    unsigned int v4 = ((unsigned int) ((unsigned long) v1)) + 0x753c673au;
    v4 += ((const unsigned char *) v3)[13];
    v4 ^= v4 >> 26;
    v4 += ((const unsigned char *) v2)[6];
    if (v4 & (((unsigned int) 1) << 28))
      v4 = v4 * 0xf7d76387u;
    else
      v4 = v4 ^ 0x63c8a675u;
    v0 = v0 ^ ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 80)
  {
    return;
  }
  *(*v1) += 1 + (((*(*v2))[0] + 31) >> 5);
}

__attribute__((noinline)) static void fn_1caee9efa0_6(uint32_t **v0, const uint32_t **v1, uint32_t **v2)
{
  fn_1caee9efa0_4(&v0, &v1, &v2);
}

static void fn_1caee9efa0_5(uint32_t *v0, uint32_t **v1, uint32_t *v2, const uint32_t **v3, uint32_t **v4)
{
  *v0 = (uint32_t) fn_1caee9efa0_2(*v4, *v4, *v3, *v2, *v1);
}

unsigned int fn_1caee9efa0(int v12)
{
  unsigned long v3 = 42357;
  unsigned long v2 = 4624;
  unsigned long v1 = 32233;
  unsigned long v0 = 46433;
  uint32_t v5 = 0;
  unsigned int v15;
  unsigned int v11 = v12 >> 6;
  v15 = v11;
  {
    {
      unsigned long v7 = ((unsigned long) v12) - 0xf987819034b0fbd8ul;
      v7 = v7 - (((unsigned long) v0) ^ 0xd1f8084a37224821ul);
      v7 = (v7 < ((unsigned long) v0)) ? (v7 - ((unsigned long) v0)) : (((unsigned long) v0) - v7);
      v7 = (v7 < ((unsigned long) v12)) ? (v7 - ((unsigned long) v12)) : (((unsigned long) v12) - v7);
      v7 = (v7 > ((unsigned long) v0)) ? (v7 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v7);
      v7 ^= v7 << 28;
      v7 = v7 * 0xfa36f23972d1a07ul;
      v1 = v1 - ((unsigned long) v7);
    }
    long v4[64] = {0};
    const uint32_t *v14 = (const uint32_t *) v4;
    uint32_t *v10 = (uint32_t *) v4;
    {
      uint32_t *v16;
      uint32_t v13;
      fn_1caee9efa0_6(&v10, &v14, &v16);
      v13 = fn_1caee9efa0_1(v14[1]);
      fn_1caee9efa0_3(v16, d_1caee9efa0_1, sizeof(d_1caee9efa0_1), v14);
      {
        {
          unsigned long v8 = ((unsigned long) v0) - 0xe8809da747a359b2ul;
          v8 ^= v8 << 38;
          v8 = v8 & (((unsigned long) v0) + 0x802fe605b8e59910ul);
          v8 = v8 - (((unsigned long) v12) ^ 0x4fca18eacb515cedul);
          v8 = v8 * 0xb665011c0c54a64bul;
          v8 = (v8 > ((unsigned long) v0)) ? (v8 - ((unsigned long) v0)) : (((unsigned long) v0) - v8);
          v8 = (v8 < ((unsigned long) v1)) ? (v8 - ((unsigned long) v1)) : (((unsigned long) v1) - v8);
          v8 = (v8 < ((unsigned long) v0)) ? (v8 - ((unsigned long) v0)) : (((unsigned long) v0) - v8);
          v2 = v2 + ((unsigned long) v8);
        }
        if ((v2 & 0xff) == 124)
        {
          return (unsigned int) v2;
        }
        fn_1caee9efa0_5(&v5, &v10, &v13, &v14, &v16);
        goto L0;
      }
    }
    L0:
    ;

  }
  ;
  return (((((((v12 ^ v15) ^ (v15 >> 2)) & (v15 << 3)) ^ (v15 << 2)) & 0x102) - ((unsigned int) v5)) + ((unsigned int) v0)) + ((unsigned int) v1);
  {
    unsigned int v6 = ((unsigned int) v12) - 0x506cbe48u;
    v6 ^= v6 >> 1;
    v6 = v6 & (((unsigned int) v12) + 0xeac2c86u);
    v6 ^= v6 >> 16;
    if (v6 & (((unsigned int) 1) << 28))
      v6 = v6 * 0xb0ea2db7u;
    else
      v6 = v6 ^ 0x48e62728u;
    v6 ^= v6 << 17;
    v0 = v0 + ((unsigned long) v6);
    {
      unsigned int v9 = ((unsigned int) v12) ^ 0xfa3f66e1u;
      v9 ^= v9 >> 19;
      v9 ^= v9 << 9;
      v9 = v9 + (((unsigned int) v2) + 0x4cbef4cfu);
      v9 = v9 - (((unsigned int) v12) + 0x153fe1dbu);
      v9 = (v9 > ((unsigned int) v12)) ? (v9 - ((unsigned int) v12)) : (((unsigned int) v12) ^ v9);
      v9 = (v9 > ((unsigned int) v2)) ? (v9 - ((unsigned int) v2)) : (((unsigned int) v2) ^ v9);
      v9 = (v9 > ((unsigned int) v0)) ? (v9 - ((unsigned int) v0)) : (((unsigned int) v0) - v9);
      v9 = v9 - (((unsigned int) v0) + 0x9ed3125u);
      v3 = v3 ^ ((unsigned long) v9);
    }
    if ((v3 & 0xff) == 200)
    {
      return (unsigned int) v3;
    }
  }
}

