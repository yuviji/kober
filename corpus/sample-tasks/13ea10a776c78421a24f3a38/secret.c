#include "context.h"
long double fn_42544b878f_1(long double, long double);
__attribute__((noinline)) static void fn_42544b878f_2(long double *v0, struct s8 *v1, long double *v2)
{
  *v2 = (*v1).f104 - (*v0);
}

static void fn_42544b878f_3(long double *v1, long double *v2, struct s8 *v3, long double *v4)
{
  unsigned long v0 = 41766;
  (*v3).f104 = (*v1) + (*v2);
  fn_42544b878f_2(&(*v1), &(*v3), &(*v4));
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v2)) + 0xe0a8114au;
    if (v5 & (((unsigned int) 1) << 8))
      v5 = v5 * 0xed72c5c5u;
    else
      v5 = v5 ^ 0x58562b6eu;
    v5 = v5 & (((unsigned int) ((unsigned long) v1)) + 0xac534ee9u);
    v5 = (v5 << 5) | (v5 >> 27);
    v5 ^= v5 >> 25;
    v5 = v5 & (((unsigned int) ((unsigned long) v1)) + 0x4caae9e9u);
    v5 = (v5 << 11) | (v5 >> 21);
    v5 = v5 ^ (((unsigned int) ((unsigned long) v2)) + 0xf0a671d0u);
    v5 ^= v5 >> 27;
    v0 = v0 - ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 239)
  {
    return;
  }
}

inline static struct s8 fn_42544b878f_4(long double v0, long double v1)
{
  struct s8 v2;
  long double v3;
  fn_42544b878f_3(&v0, &v1, &v2, &v3);
  v2.f105 = (v0 - (v2.f104 - v3)) + (v1 - v3);
  return v2;
}

__attribute__((noinline)) static void fn_42544b878f_5(int *v0, int *v1, int *v2, int *v3, t17 **v4)
{
  *v0 = (*v4)[(*v4)[*v2].f28.f31].f28.f32 + 4;
  if (!((*v0) <= (*v1)))
    *v0 = *v1, (*v3)++;
  (*v4)[*v2].f28.f32 = (t15) (*v0);
}

void fn_42544b878f(t23 *v25, t19 *v12)
{
  unsigned long v8 = 40609;
  unsigned long v7 = 61625;
  unsigned long v6 = 11934;
  unsigned long v5 = 39148;
  unsigned long v4 = 157;
  unsigned long v3 = 14331;
  unsigned long v2 = 51052;
  unsigned long v1 = 57238;
  long double v24 = 0;
  {
    unsigned int v31 = ((unsigned int) v3) - 0x68de428fu;
    v31 = v31 & (((unsigned int) ((unsigned long) v25)) ^ 0xe46c4b2au);
    v31 = v31 + (((unsigned int) v1) + 0x95e8cfbu);
    v31 = (v31 << 13) | (v31 >> 19);
    if (v31 & (((unsigned int) 1) << 2))
      v31 = v31 * 0x4f4bf0e5u;
    else
      v31 = v31 ^ 0x8814289u;
    v31 = (v31 << 6) | (v31 >> 26);
    v31 = v31 + (((unsigned int) v3) + 0x936b903fu);
    v4 = v4 + ((unsigned long) v31);
  }
  if ((v4 & 0xff) == 96)
  {
    return;
  }
  t17 *v39 = v12->f34;
  int v20 = v12->f35;
  const t17 *v26 = v12->f33->f96;
  const t5 *v13 = v12->f33->f95;
  {
    long double v0 = 3;
    long double v9 = 15;
    {
      struct s8 v27;
      union s7 v40;
      v27 = fn_42544b878f_4(v0, v9);
      if (v27.f105 != 1)
      {
        v40.f100 = v27.f104;
        if (!(v40.f101.f102 & 1))
          v27.f104 = fn_42544b878f_1(v27.f104, __builtin_inff() * v27.f105);
      }
      {
        unsigned int v30 = ((unsigned int) ((unsigned long) v25)) ^ 0x10a29eaau;
        v30 = v30 & (((unsigned int) ((unsigned long) v25)) ^ 0xa411dd49u);
        v30 = v30 & (((unsigned int) ((unsigned long) v25)) ^ 0xa9817a4du);
        v30 += ((const unsigned char *) v25)[6];
        v30 = v30 & (((unsigned int) ((unsigned long) v25)) ^ 0xcfc011du);
        v30 ^= v30 << 27;
        if (v30 & (((unsigned int) 1) << 26))
          v30 = v30 * 0x321698d1u;
        else
          v30 = v30 ^ 0x54f0997cu;
        v30 = v30 & (((unsigned int) v2) + 0xbece5c91u);
        v30 = v30 * 0x98287507u;
        v3 = v3 - ((unsigned long) v30);
      }
      if ((v3 & 0xff) == 228)
      {
        return;
      }
      {
        v24 = (long double) v27.f104;
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v24 == 8)
  {
    return;
  }
  int v10 = v12->f33->f99;
  int v21 = v12->f33->f98;
  {
    unsigned int v28 = ((unsigned int) ((unsigned long) v25)) ^ 0x9ebf466cu;
    v28 = (v28 > ((unsigned int) ((unsigned long) v25))) ? (v28 - ((unsigned int) ((unsigned long) v25))) : (((unsigned int) ((unsigned long) v25)) ^ v28);
    v28 = (v28 < ((unsigned int) ((unsigned long) v12))) ? (v28 - ((unsigned int) ((unsigned long) v12))) : (((unsigned int) ((unsigned long) v12)) - v28);
    for (unsigned int v16 = 0; v16 < 4u; v16++)
      v28 = (v28 * 0x178549edu) + (v28 >> 16);

    if (v28 & (((unsigned int) 1) << 7))
      v28 = v28 * 0x35d92347u;
    else
      v28 = v28 ^ 0x1581b4b2u;
    v28 = (v28 > ((unsigned int) ((unsigned long) v25))) ? (v28 - ((unsigned int) ((unsigned long) v25))) : (((unsigned int) ((unsigned long) v25)) - v28);
    v28 = v28 & (((unsigned int) ((unsigned long) v12)) + 0x877cec1eu);
    v28 ^= v28 >> 13;
    v28 = (v28 << 6) | (v28 >> 26);
    if (v28 & (((unsigned int) 1) << 24))
      v28 = v28 * 0x5d3e5a5bu;
    else
      v28 = v28 ^ 0xf4ebb05bu;
    for (unsigned int v17 = 0; v17 < 2u; v17++)
      v28 = (v28 * 0x7ec13433u) + (v28 >> 11);

    v1 = v1 ^ ((unsigned long) v28);
  }
  if ((v1 & 0xff) == 178)
  {
    return;
  }
  {
    unsigned long v29 = ((unsigned long) v1) + 0x23d0f16178850401ul;
    v29 = v29 + (((unsigned long) v1) ^ 0x4c8f4dfcd8b1b378ul);
    v29 = (v29 << 9) | (v29 >> 55);
    v29 = (v29 < ((unsigned long) ((unsigned long) v12))) ? (v29 - ((unsigned long) ((unsigned long) v12))) : (((unsigned long) ((unsigned long) v12)) - v29);
    v29 = v29 * 0x4e2a64ec6fc6197dul;
    v29 = v29 + (((unsigned long) v1) + 0xa89c614b8db510f2ul);
    v2 = v2 + ((unsigned long) v29);
  }
  if ((v2 & 0xff) == 154)
  {
    return;
  }
  int v15;
  int v22;
  int v19;
  int v11;
  unsigned int v41;
  t15 v14;
  int v23 = 0;
  {
    v11 = 0;
    while (v11 <= 15)
    {
      v25->f75[v11] = 0;
      v11++;
    }

  }
  {
    unsigned int v34 = ((unsigned int) v2) + 0x2b205029u;
    if (v34 & (((unsigned int) 1) << 26))
      v34 = v34 * 0xb40c4a85u;
    else
      v34 = v34 ^ 0xd48b784au;
    v34 = (v34 << 8) | (v34 >> 24);
    for (unsigned int v18 = 0; v18 < 7u; v18++)
      v34 = (v34 * 0xc55b601du) + (v34 >> 3);

    v34 ^= v34 >> 5;
    v34 += ((const unsigned char *) v25)[13];
    v34 = v34 + (((unsigned int) ((unsigned long) v25)) ^ 0x8abdc5d8u);
    v34 = v34 | (((unsigned int) v4) + 0x77ec6f9au);
    if (v34 & (((unsigned int) 1) << 28))
      v34 = v34 * 0xaa1c05edu;
    else
      v34 = v34 ^ 0xae98ba77u;
    v7 = v7 + ((unsigned long) v34);
  }
  if ((v7 & 0xff) == 152)
  {
    return;
  }
  v39[v25->f61[v25->f59]].f28.f32 = 0;
  for (v15 = v25->f59 - 1; v15 < (((256 + (1 + 29)) << 1) + 1); v15++)
  {
    v22 = v25->f61[v15];
    fn_42544b878f_5(&v11, &v21, &v22, &v23, &v39);
    if (v22 > v20)
      continue;
    v25->f75[v11]++;
    v41 = 0;
    if (v22 >= v10)
      v41 = v13[v22 - v10];
    v14 = v39[v22].f27.f29;
    unsigned long v36 = v11 + v41;
    v25->f64 += ((t16) v14) * ((unsigned int) v36);
    if (v26)
      v25->f68 += ((t16) v14) * ((unsigned int) (v26[v22].f28.f32 + v41));
  }

  if (v23 == 0)
    return;
  ;
  for (;;)
  {
    long v38 = v21 - 1;
    v11 = v38;
    if (v25->f75[v11] == 0)
    {
      do
      {
        v11--;
      }
      while (v25->f75[v11] == 0);
    }
    v25->f75[v11]--;
    int v37 = v11 + 1;
    v25->f75[v37] += 2;
    v25->f75[v21]--;
    v23 -= 2;
    if (!(v23 > 0))
    {
      break;
    }
  }

  for (v11 = v21; v11 != 0; v11--)
  {
    v22 = v25->f75[v11];
    {
      unsigned int v32 = ((unsigned int) v3) - 0xbff98c18u;
      v32 = v32 ^ (((unsigned int) v1) + 0x39a7951du);
      v32 = v32 & (((unsigned int) ((unsigned long) v25)) ^ 0xd8a1a0d9u);
      v32 = v32 * 0x6fa0821bu;
      v32 = (v32 > ((unsigned int) ((unsigned long) v25))) ? (v32 - ((unsigned int) ((unsigned long) v25))) : (((unsigned int) ((unsigned long) v25)) ^ v32);
      v32 = v32 ^ (((unsigned int) v3) + 0xa974ce6cu);
      v32 = v32 * 0x6a75bbe9u;
      v32 = (v32 > ((unsigned int) v1)) ? (v32 - ((unsigned int) v1)) : (((unsigned int) v1) - v32);
      v32 = (v32 > ((unsigned int) v3)) ? (v32 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v32);
      v5 = v5 - ((unsigned long) v32);
    }
    if ((v5 & 0xff) == 191)
    {
      return;
    }
    while (v22 != 0)
    {
      v19 = v25->f61[--v15];
      if (v19 > v20)
        continue;
      if (((unsigned int) v39[v19].f28.f32) != ((unsigned int) v11))
      {
        ;
        v25->f64 += (((t16) v11) - v39[v19].f28.f32) * v39[v19].f27.f29;
        v39[v19].f28.f32 = (t15) v11;
      }
      v22--;
    }

  }

  {
    unsigned int v33 = ((unsigned int) ((unsigned long) v25)) + 0x50b5e2du;
    v33 = v33 & (((unsigned int) v1) ^ 0x78724658u);
    if (v33 & (((unsigned int) 1) << 14))
      v33 = v33 * 0x79557dfdu;
    else
      v33 = v33 ^ 0x8e1dd14eu;
    v33 += ((const unsigned char *) v25)[15];
    if (v33 & (((unsigned int) 1) << 0))
      v33 = v33 * 0xde185e9fu;
    else
      v33 = v33 ^ 0x33f81312u;
    if (v33 & (((unsigned int) 1) << 27))
      v33 = v33 * 0xa86d78d5u;
    else
      v33 = v33 ^ 0x40ae6385u;
    v33 = v33 & (((unsigned int) v4) ^ 0x7c182504u);
    v33 += ((const unsigned char *) v12)[7];
    v6 = v6 + ((unsigned long) v33);
  }
  if ((v6 & 0xff) == 122)
  {
    return;
  }
  {
    unsigned int v35 = ((unsigned int) v3) - 0x981395bfu;
    if (v35 & (((unsigned int) 1) << 8))
      v35 = v35 * 0x75078e1u;
    else
      v35 = v35 ^ 0x475733eu;
    v35 = (v35 > ((unsigned int) v7)) ? (v35 - ((unsigned int) v7)) : (((unsigned int) v7) ^ v35);
    v35 = (v35 << 14) | (v35 >> 18);
    v35 += ((const unsigned char *) v25)[1];
    if (v35 & (((unsigned int) 1) << 29))
      v35 = v35 * 0xbf78cf77u;
    else
      v35 = v35 ^ 0x8cda4160u;
    v35 += ((const unsigned char *) v12)[11];
    if (v35 & (((unsigned int) 1) << 22))
      v35 = v35 * 0x41a109fbu;
    else
      v35 = v35 ^ 0x25dc180cu;
    v35 = v35 - (((unsigned int) v4) ^ 0xd9c31aceu);
    v35 = (v35 << 17) | (v35 >> 15);
    v35 = (v35 < ((unsigned int) v7)) ? (v35 - ((unsigned int) v7)) : (((unsigned int) v7) - v35);
    v8 = v8 - ((unsigned long) v35);
  }
  if ((v8 & 0xff) == 37)
  {
    return;
  }
}

