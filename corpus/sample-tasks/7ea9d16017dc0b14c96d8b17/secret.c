#include "context.h"
int *fn_aef48e2ce1_1(void);
extern struct s3 d_aef48e2ce1_1;
void fn_aef48e2ce1_2(t1 *, size_t);
void fn_aef48e2ce1_3(t1 *, const uint8_t *, size_t);
void fn_aef48e2ce1_4(t1 *, uint8_t *);
void fn_aef48e2ce1_5(uint8_t [32], const uint8_t [64]);
static void fn_aef48e2ce1_6(const t2 **v1, size_t *v2, const t2 **v3, size_t *v4, t1 *v5)
{
  unsigned long v0 = 7630;
  fn_aef48e2ce1_3(&(*v5), *v1, *v2);
  {
    unsigned long v6 = ((unsigned long) ((unsigned long) v1)) ^ 0xd80aaaa86f2102c4ul;
    v6 = (v6 < ((unsigned long) ((unsigned long) v1))) ? (v6 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) ^ v6);
    v6 = (v6 < ((unsigned long) ((unsigned long) v2))) ? (v6 - ((unsigned long) ((unsigned long) v2))) : (((unsigned long) ((unsigned long) v2)) ^ v6);
    v6 = (v6 << 25) | (v6 >> 39);
    v6 = v6 ^ (((unsigned long) ((unsigned long) v2)) + 0x7d6f7fcdecd48327ul);
    v0 = v0 ^ ((unsigned long) v6);
  }
  if ((v0 & 0xff) == 99)
  {
    return;
  }
  fn_aef48e2ce1_3(&(*v5), *v3, *v4);
}

unsigned long fn_aef48e2ce1(int v15)
{
  unsigned long v5 = 38923;
  unsigned long v4 = 43111;
  unsigned long v3 = 29595;
  unsigned long v2 = 34653;
  size_t *v6 = d_aef48e2ce1_1.f12;
  if (v15 == 26)
    return ((d_aef48e2ce1_1.f16 - ((unsigned long) v3)) ^ ((unsigned long) v4)) - ((unsigned long) v5);
  {
    unsigned int v17 = ((unsigned int) v15) + 0xc05dc638u;
    v17 = v17 * 0xfa40f257u;
    v17 = v17 & (((unsigned int) v15) ^ 0xd06b6248u);
    v17 = v17 ^ (((unsigned int) v15) + 0xbac4d5d9u);
    if (v17 & (((unsigned int) 1) << 26))
      v17 = v17 * 0xbe358ecbu;
    else
      v17 = v17 ^ 0x1b1b2ba7u;
    v17 = (v17 << 25) | (v17 >> 7);
    v2 = v2 + ((unsigned long) v17);
  }
  if ((v2 & 0xff) == 164)
  {
    return ((((unsigned long) v2) - ((unsigned long) v3)) ^ ((unsigned long) v4)) - ((unsigned long) v5);
  }
  {
    while (*v6)
    {
      if ((*v6) == v15)
        return ((v6[1] - ((unsigned long) v3)) ^ ((unsigned long) v4)) - ((unsigned long) v5);
      {
        unsigned int v19 = ((unsigned int) v2) ^ 0x23f6d85eu;
        v19 = (v19 << 9) | (v19 >> 23);
        v19 = v19 * 0xbe4581ffu;
        v19 = v19 & (((unsigned int) v2) ^ 0xd096e702u);
        v19 = v19 * 0x6f9b6133u;
        v19 = v19 & (((unsigned int) v3) + 0x7a0bef06u);
        v4 = v4 - ((unsigned long) v19);
      }
      v6 = v6 + 6;
    }

  }
  {
    long v9[64] = {0};
    t2 *v13 = (t2 *) v9;
    const t2 *v0 = (const t2 *) v9;
    size_t v1 = (size_t) v15;
    const t2 *v7 = (const t2 *) v9;
    size_t v8 = 23;
    {
      unsigned int v18 = ((unsigned int) v2) ^ 0x13fbed7u;
      v18 = (v18 << 22) | (v18 >> 10);
      for (unsigned int v16 = 0; v16 < 2u; v16++)
        v18 = (v18 * 0x1c351817u) + (v18 >> 16);

      v18 = (v18 << 19) | (v18 >> 13);
      v18 ^= v18 << 25;
      v18 ^= v18 >> 21;
      {
        unsigned int v20 = ((unsigned int) v3) ^ 0x6ce6cb6cu;
        v20 = v20 + (((unsigned int) v3) + 0x1a9b4784u);
        v20 ^= v20 >> 13;
        v20 = v20 & (((unsigned int) v4) ^ 0xc9f4435au);
        v20 = v20 + (((unsigned int) v15) + 0xaca27333u);
        v20 = v20 | (((unsigned int) v15) ^ 0xa563fa4bu);
        v5 = v5 ^ ((unsigned long) v20);
      }
      v18 = (v18 << 30) | (v18 >> 2);
      v18 = (v18 << 27) | (v18 >> 5);
      v3 = v3 ^ ((unsigned long) v18);
    }
    const t2 *v10 = (const t2 *) v9;
    unsigned int v11 = (size_t) v15;
    {
      t2 v14[64];
      t1 v12;
      fn_aef48e2ce1_2(&v12, 64);
      fn_aef48e2ce1_6(&v0, &v1, &v7, &v8, &v12);
      fn_aef48e2ce1_3(&v12, v10, v11);
      fn_aef48e2ce1_4(&v12, v14);
      fn_aef48e2ce1_5(v13, v14);
    }
    L0:
    ;

  }
  *fn_aef48e2ce1_1() = 0;
  return ((0 - ((unsigned long) v3)) ^ ((unsigned long) v4)) - ((unsigned long) v5);
}

