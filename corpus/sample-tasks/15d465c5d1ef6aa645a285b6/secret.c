#include "context.h"
extern const t5 d_d527235206_1;
extern const t6 d_d527235206_2;
extern const t60 d_d527235206_3;
extern const t61 d_d527235206_4;
__attribute__((noinline)) static void fn_d527235206_1(t74 **v0, const t6 **v1, const t5 **v2)
{
  (*v0)->f156 = *v2;
  (*v0)->f157 = *v1;
}

inline static void fn_d527235206_2(t74 *v0, const t5 *v2, const t6 *v1)
{
  fn_d527235206_1(&v0, &v1, &v2);
}

__attribute__((noinline)) static void fn_d527235206_4(t74 *****v1, const t61 *****v2)
{
  unsigned long v0 = 25512;
  {
    unsigned long v3 = ((unsigned long) ((unsigned long) v2)) - 0xc656e9a7020e2d37ul;
    if (v3 & (((unsigned long) 1) << 26))
      v3 = v3 * 0xd4a0a72453536921ul;
    else
      v3 = v3 ^ 0xdc6112eae999a4b5ul;
    v3 = v3 - (((unsigned long) ((unsigned long) v1)) ^ 0x256c22f4a1f398b6ul);
    v3 = (v3 << 46) | (v3 >> 18);
    v3 ^= v3 >> 28;
    if (v3 & (((unsigned long) 1) << 1))
      v3 = v3 * 0x592c02b836ead981ul;
    else
      v3 = v3 ^ 0xf2c3756d2654098bul;
    v3 = (v3 << 9) | (v3 >> 55);
    v3 = (v3 > ((unsigned long) ((unsigned long) v1))) ? (v3 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) - v3);
    v3 = (v3 << 43) | (v3 >> 21);
    v3 ^= v3 >> 58;
    v0 = v0 ^ ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 163)
  {
    return;
  }
  (*(*(*(*v1))))->f160 = *(*(*(*v2)));
}

static void fn_d527235206_5(t74 ****v0, const t61 ****v1)
{
  fn_d527235206_4(&v0, &v1);
}

static void fn_d527235206_6(t74 **v1, const t61 **v2)
{
  unsigned long v0 = 32936;
  {
    {
      t74 ***v3 = (t74 ***) (&v1);
      const t61 ***v4 = (const t61 ***) (&v2);
      {
        fn_d527235206_5(&v3, &v4);
      }
      L0:
      ;

    }
  }
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v2)) + 0xbb73cb5eu;
    if (v5 & (((unsigned int) 1) << 6))
      v5 = v5 * 0xac72b37fu;
    else
      v5 = v5 ^ 0xf45ed13au;
    if (v5 & (((unsigned int) 1) << 22))
      v5 = v5 * 0xb55a6d81u;
    else
      v5 = v5 ^ 0x32f104aeu;
    v5 = v5 * 0xfd45431u;
    if (v5 & (((unsigned int) 1) << 31))
      v5 = v5 * 0xa55055adu;
    else
      v5 = v5 ^ 0xf83a06b4u;
    v5 = (v5 << 2) | (v5 >> 30);
    if (v5 & (((unsigned int) 1) << 25))
      v5 = v5 * 0x1045c01bu;
    else
      v5 = v5 ^ 0xe6f9d859u;
    v0 = v0 ^ ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 138)
  {
    return;
  }
}

static void fn_d527235206_7(t74 **v0, const t60 **v1)
{
  (*v0)->f159 = *v1;
}

inline static void fn_d527235206_8(t74 *v1, const t60 *v2, const t61 *v3)
{
  unsigned long v0 = 31964;
  fn_d527235206_7(&v1, &v2);
  {
    unsigned long v4 = ((unsigned long) ((unsigned long) v2)) + 0xfd3964527e671512ul;
    if (v4 & (((unsigned long) 1) << 53))
      v4 = v4 * 0x8bf511e8083271f9ul;
    else
      v4 = v4 ^ 0x1e6b6dcd64c1e9c9ul;
    v4 = v4 * 0xcfe4371b35969731ul;
    v4 ^= v4 << 56;
    v4 = v4 | (((unsigned long) ((unsigned long) v3)) ^ 0xf730e9d94925f906ul);
    v4 += ((const unsigned char *) v2)[3];
    v0 = v0 + ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 228)
  {
    return;
  }
  fn_d527235206_6(&v1, &v3);
}

static void fn_d527235206_9(const unsigned char **v0)
{
  *v0 = (*v0) + ((*(*v0)) + 1);
}

int fn_d527235206(short *v8, const unsigned char *v4, const unsigned char *v10)
{
  unsigned long v3 = 16073;
  unsigned long v2 = 574;
  unsigned long v1 = 53378;
  unsigned long v0 = 43588;
  {
    unsigned int v12 = ((unsigned int) ((unsigned long) v4)) ^ 0xb617d374u;
    v12 ^= v12 >> 9;
    v12 = (v12 < ((unsigned int) ((unsigned long) v4))) ? (v12 - ((unsigned int) ((unsigned long) v4))) : (((unsigned int) ((unsigned long) v4)) - v12);
    v12 = v12 + (((unsigned int) ((unsigned long) v4)) ^ 0x3eab119du);
    v12 = v12 * 0xf25392b7u;
    v12 = v12 & (((unsigned int) ((unsigned long) v8)) + 0x15b7d5bu);
    v1 = v1 ^ ((unsigned long) v12);
  }
  int v9;
  {
    t74 *v5 = (t74 *) v10;
    {
      fn_d527235206_8(v5, &d_d527235206_3, &d_d527235206_4);
      fn_d527235206_2(v5, &d_d527235206_1, &d_d527235206_2);
    }
    L0:
    ;

  }
  {
    unsigned long v14 = ((unsigned long) ((unsigned long) v8)) ^ 0x73dc95cb08a8cc49ul;
    v14 = v14 - (((unsigned long) v0) ^ 0x86bc98dcbc875f1ful);
    for (unsigned int v7 = 0; v7 < 7u; v7++)
      v14 = (v14 * 0xcc790266a43d09e9ul) + (v14 >> 27);

    v14 += ((const unsigned char *) v8)[5];
    v14 = v14 | (((unsigned long) ((unsigned long) v8)) + 0x4242c36c7ee5820aul);
    v3 = v3 ^ ((unsigned long) v14);
  }
  int v6 = 0;
  {
    for (; 1;)
    {
      if ((*v10) & 0xc0)
      {
        do
        {
          if (((*v10) & 0xc0) != 0xc0)
          {
            {
              unsigned int v13 = ((unsigned int) v0) ^ 0xf2edbc47u;
              v13 = (v13 > ((unsigned int) ((unsigned long) v4))) ? (v13 - ((unsigned int) ((unsigned long) v4))) : (((unsigned int) ((unsigned long) v4)) ^ v13);
              v13 = v13 & (((unsigned int) ((unsigned long) v8)) + 0xb0b313ebu);
              v13 = v13 + (((unsigned int) ((unsigned long) v4)) ^ 0xc25df050u);
              v13 = (v13 > ((unsigned int) v0)) ? (v13 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v13);
              v2 = v2 + ((unsigned long) v13);
            }
            if ((v2 & 0xff) == 138)
            {
              return ((int) v2) + ((int) v3);
            }
            v9 = 2;
            goto L1;
            {
              unsigned long v11 = ((unsigned long) ((unsigned long) v8)) - 0xc019488ef0e8bce8ul;
              v11 = (v11 << 1) | (v11 >> 63);
              v11 = (v11 > ((unsigned long) ((unsigned long) v4))) ? (v11 - ((unsigned long) ((unsigned long) v4))) : (((unsigned long) ((unsigned long) v4)) - v11);
              v11 = (v11 << 27) | (v11 >> 37);
              v11 = (v11 < ((unsigned long) ((unsigned long) v4))) ? (v11 - ((unsigned long) ((unsigned long) v4))) : (((unsigned long) ((unsigned long) v4)) ^ v11);
              v11 = (v11 << 55) | (v11 >> 9);
              v11 ^= v11 >> 61;
              v0 = v0 + ((unsigned long) v11);
            }
          }
          v10 = v4 + (((v10[0] & 0x3f) << 8) | v10[1]);
        }
        while ((*v10) & 0xc7);
      }
      if (!(*v10))
      {
        v9 = v6;
        goto L1;
      }
      if (0x4000 <= (v10 - v4))
      {
        v9 = 0;
        goto L1;
      }
      v8[v6++] = v10 - v4;
      fn_d527235206_9(&v10);
    }

  }
  L1:
  return ((v9 + ((int) v0)) + ((int) v1)) + ((int) v3);

}

