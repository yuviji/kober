#include "context.h"
inline static int fn_0a1abd0d3f_1(const t74 *v1)
{
  unsigned long v0 = 16081;
  return (v1->f102 == 0) ^ ((int) v0);
  {
    unsigned int v3 = ((unsigned int) ((unsigned long) v1)) - 0x615d14efu;
    v3 ^= v3 << 28;
    if (v3 & (((unsigned int) 1) << 6))
      v3 = v3 * 0x12513d9bu;
    else
      v3 = v3 ^ 0x3fa18449u;
    if (v3 & (((unsigned int) 1) << 26))
      v3 = v3 * 0x21884dd5u;
    else
      v3 = v3 ^ 0x1df0de27u;
    v3 ^= v3 << 24;
    v3 = (v3 << 16) | (v3 >> 16);
    if (v3 & (((unsigned int) 1) << 10))
      v3 = v3 * 0x659c8d67u;
    else
      v3 = v3 ^ 0x2992f802u;
    v3 = (v3 << 30) | (v3 >> 2);
    for (unsigned int v2 = 0; v2 < 8u; v2++)
      v3 = (v3 * 0x89db12a5u) + (v3 >> 3);

    v0 = v0 + ((unsigned long) v3);
  }
}

inline static int fn_0a1abd0d3f_2(const t74 *v0)
{
  return (v0->f99 != v0->f100) && (v0->f99 != v0->f101);
}

static void fn_0a1abd0d3f_3(t74 *v3)
{
  unsigned long v0 = 17917;
  v3->f96 = (v3->f97 = 0);
  v3->f98 = 5;
  if (v3->f102 != 1)
  {
    v3->f102 = 3;
  }
  {
    unsigned long v4 = ((unsigned long) ((unsigned long) v3)) - 0xaac0df654e58f5ceul;
    v4 = v4 | (((unsigned long) ((unsigned long) v3)) + 0xa35e401bd3fb3a50ul);
    for (unsigned int v1 = 0; v1 < 6u; v1++)
      v4 = (v4 * 0xeb3157b140d8c39dul) + (v4 >> 42);

    v4 = v4 - (((unsigned long) ((unsigned long) v3)) + 0xc494b2e216550ff7ul);
    if (v4 & (((unsigned long) 1) << 31))
      v4 = v4 * 0x593b4b582d57087ul;
    else
      v4 = v4 ^ 0xcd079e5d0482939aul;
    v4 = (v4 << 8) | (v4 >> 56);
    if (v4 & (((unsigned long) 1) << 57))
      v4 = v4 * 0x623df39cf455c761ul;
    else
      v4 = v4 ^ 0xcb662d667d957697ul;
    for (unsigned int v2 = 0; v2 < 2u; v2++)
      v4 = (v4 * 0x44569807e4bece2bul) + (v4 >> 44);

    v4 = v4 | (((unsigned long) ((unsigned long) v3)) + 0x8c42debd6dc79d5aul);
    v0 = v0 ^ ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 37)
  {
    return;
  }
}

static unsigned char *fn_0a1abd0d3f_4(const t74 *v3, size_t *v2)
{
  unsigned long v0 = 41903;
  {
    unsigned int v4 = ((unsigned int) ((unsigned long) v2)) - 0x6a160cf7u;
    v4 = v4 | (((unsigned int) ((unsigned long) v3)) + 0x9505dc8du);
    for (unsigned int v1 = 0; v1 < 3u; v1++)
      v4 = (v4 * 0xd7a70db3u) + (v4 >> 1);

    if (v4 & (((unsigned int) 1) << 12))
      v4 = v4 * 0x85a81bc7u;
    else
      v4 = v4 ^ 0x18438f2au;
    if (v4 & (((unsigned int) 1) << 3))
      v4 = v4 * 0x58c0692bu;
    else
      v4 = v4 ^ 0xf4f2f6ecu;
    v4 ^= v4 >> 8;
    v4 ^= v4 >> 16;
    v4 ^= v4 >> 3;
    v4 = v4 | (((unsigned int) ((unsigned long) v3)) + 0xa8c319afu);
    v4 ^= v4 << 4;
    v4 = (v4 << 12) | (v4 >> 20);
    v0 = v0 + ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 73)
  {
    return 0;
  }
  switch (v3->f102)
  {
    case 1:

    case 3:
      *v2 = v3->f97 - v3->f96;
      return ((*v2) == 0) ? ((void *) 0) : (v3->f89 + v3->f96);

    default:
      *v2 = 0;
      return (void *) 0;

  }

}

static void fn_0a1abd0d3f_5(t74 *v1, size_t v0)
{
  v1->f96 += v0;
  if (v1->f96 == v1->f97)
  {
    if (v1->f98 == 0)
    {
      fn_0a1abd0d3f_3(v1);
    }
    else
    {
      v1->f96 = (v1->f97 = 5);
    }
  }
}

static unsigned char *fn_0a1abd0d3f_6(const t74 *v1, size_t *v0)
{
  unsigned char *v2;
  switch (v1->f102)
  {
    case 2:

    case 3:
      *v0 = v1->f100 - v1->f99;
    {
      v2 = (0 == (*v0)) ? ((void *) 0) : (v1->f90 + v1->f99);
      goto L0;
    }

    default:
      *v0 = 0;
    {
      v2 = (void *) 0;
      goto L0;
    }

  }

  L0:
  return v2;

}

__attribute__((noinline)) static void fn_0a1abd0d3f_7(unsigned char **v0, t74 **v1, size_t *v2)
{
  *v0 = (*v1)->f4.f22->f20(&(*v1)->f4.f22, (*v1)->f106, (*v1)->f108, (*v1)->f90 + (*v1)->f101, &(*v2));
  (*v1)->f100 = ((*v1)->f99 = (size_t) ((*v0) - (*v1)->f90));
}

static void fn_0a1abd0d3f_8(t74 *v2, int v1)
{
  size_t v3;
  unsigned char *v0;
  if (v2->f99 == v2->f100)
  {
    return;
  }
  v3 = v2->f99 - v2->f101;
  if ((v3 == 0) && (!v1))
  {
    return;
  }
  fn_0a1abd0d3f_7(&v0, &v2, &v3);
  v2->f101 = v2->f99 + v3;
}

void *memcpy(void * restrict, const void * restrict, size_t);
void fn_0a1abd0d3f_10(uint32_t *, const void *);
void fn_0a1abd0d3f_11(uint32_t *);
static const unsigned char d_0a1abd0d3f_1[] = {73, 7, 114, 40, 159, 114, 24, 21, 152, 220, 177, 201, 237, 54, 57, 148};
static const unsigned char d_0a1abd0d3f_2[] = {14, 168, 150, 128, 135, 196, 134, 66, 99, 180, 77, 234, 129, 227, 1, 238};
static const unsigned char d_0a1abd0d3f_3[] = {160, 198, 41, 50, 41, 75, 60, 98, 244, 170, 1, 10, 98, 65, 168, 78};
static const unsigned char d_0a1abd0d3f_4[] = {150, 68, 216, 255, 206, 174, 104, 4, 64, 139, 19, 153, 52, 23, 10, 84};
static void fn_0a1abd0d3f_12(int *v5, const void **v6, uint32_t **v7)
{
  unsigned long v0 = 25959;
  fn_0a1abd0d3f_10(*v7, *v6);
  for (*v5 = 0; (*v5) < 16; (*v5)++)
  {
    uint32_t v3;
    uint32_t v4;
    uint32_t v8;
    uint32_t v9;
    int v1;
    {
      unsigned long v10 = ((unsigned long) ((unsigned long) v7)) ^ 0x5faeddc009d865e6ul;
      for (unsigned int v2 = 0; v2 < 4u; v2++)
        v10 = (v10 * 0xf5bb09ab7c02371ul) + (v10 >> 47);

      v10 = (v10 < ((unsigned long) ((unsigned long) v5))) ? (v10 - ((unsigned long) ((unsigned long) v5))) : (((unsigned long) ((unsigned long) v5)) ^ v10);
      v10 = (v10 << 52) | (v10 >> 12);
      v10 = v10 * 0xc1e8e4ca73fb2659ul;
      v10 = v10 & (((unsigned long) ((unsigned long) v7)) + 0x3f6e6bdaede2ee37ul);
      v10 = v10 + (((unsigned long) ((unsigned long) v5)) ^ 0x544a43a4f9642703ul);
      v10 ^= v10 << 62;
      if (v10 & (((unsigned long) 1) << 16))
        v10 = v10 * 0xb5b8daaa34307fadul;
      else
        v10 = v10 ^ 0xa7a5ab90e7be6c7bul;
      v10 ^= v10 >> 30;
      v0 = v0 - ((unsigned long) v10);
    }
    if ((v0 & 0xff) == 71)
    {
      return;
    }
    int v11 = ((*v5) << 1) + 0;
    v3 = (*v7)[v11];
    v4 = (*v7)[((*v5) << 1) + 1];
    v8 = 0;
    v9 = 0;
    for (v1 = 0; v1 < 16; v1++)
    {
      v8 <<= 1;
      v9 <<= 1;
      v8 |= ((v3 >> d_0a1abd0d3f_1[v1]) & ((uint32_t) 1)) << 16;
      v8 |= (v4 >> d_0a1abd0d3f_2[v1]) & ((uint32_t) 1);
      v9 |= ((v3 >> d_0a1abd0d3f_3[v1]) & ((uint32_t) 1)) << 16;
      v9 |= (v4 >> d_0a1abd0d3f_4[v1]) & ((uint32_t) 1);
    }

    (*v7)[((*v5) << 1) + 0] = v8;
    (*v7)[((*v5) << 1) + 1] = v9;
  }

}

static void fn_0a1abd0d3f_13(uint32_t *v3, const void *v2)
{
  unsigned long v0 = 58654;
  int v1;
  fn_0a1abd0d3f_12(&v1, &v2, &v3);
  {
    unsigned int v4 = ((unsigned int) ((unsigned long) v3)) ^ 0x710669bau;
    v4 = (v4 << 12) | (v4 >> 20);
    v4 = (v4 << 24) | (v4 >> 8);
    v4 = v4 ^ (((unsigned int) ((unsigned long) v2)) ^ 0x8c664cd1u);
    v4 = v4 * 0x2369eb93u;
    v4 = (v4 > ((unsigned int) ((unsigned long) v2))) ? (v4 - ((unsigned int) ((unsigned long) v2))) : (((unsigned int) ((unsigned long) v2)) - v4);
    v4 = (v4 << 8) | (v4 >> 24);
    v0 = v0 + ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 236)
  {
    return;
  }
}

void fn_0a1abd0d3f(t74 *v9, int v8)
{
  unsigned long v7 = 26069;
  unsigned long v6 = 113;
  unsigned long v5 = 55256;
  unsigned long v4 = 14583;
  unsigned long v3 = 50869;
  unsigned long v2 = 9587;
  unsigned long v1 = 62660;
  unsigned long v0 = 34671;
  int v20 = 0;
  {
    unsigned int v25 = ((unsigned int) v1) - 0x438b6155u;
    v25 = v25 * 0xc08ccd3du;
    v25 = v25 & (((unsigned int) ((unsigned long) v9)) ^ 0xa5fcd055u);
    v25 += ((const unsigned char *) v9)[8];
    v25 = v25 * 0x5705a7c3u;
    v25 = (v25 << 30) | (v25 >> 2);
    v25 = (v25 << 21) | (v25 >> 11);
    v25 = v25 | (((unsigned int) ((unsigned long) v9)) + 0x3b81bb08u);
    v3 = v3 - ((unsigned long) v25);
  }
  if ((v3 & 0xff) == 194)
  {
    return;
  }
  {
    unsigned long v24 = ((unsigned long) v0) - 0xca8b2ab3e228b0d9ul;
    v24 ^= v24 << 49;
    v24 = v24 * 0x745f88e678a1f979ul;
    v24 = (v24 > ((unsigned long) v1)) ? (v24 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v24);
    v24 = v24 * 0x1bcffcb64a579e3ful;
    v24 = (v24 < ((unsigned long) v1)) ? (v24 - ((unsigned long) v1)) : (((unsigned long) v1) - v24);
    v24 ^= v24 >> 15;
    v24 += ((const unsigned char *) v9)[11];
    v24 = v24 & (((unsigned long) v1) + 0x9fa8cb77ca93747eul);
    v2 = v2 - ((unsigned long) v24);
  }
  if ((v2 & 0xff) == 152)
  {
    return;
  }
  {
    uint32_t *v21 = (uint32_t *) v9;
    const void *v16 = (const void *) v9;
    size_t v17 = (size_t) v8;
    {
      switch (v17)
      {
        case 8:
          fn_0a1abd0d3f_13(v21, v16);
        {
          v20 = (unsigned int) 1;
          goto L1;
        }

        case 16:
          fn_0a1abd0d3f_13(v21, v16);
          fn_0a1abd0d3f_13(v21 + 32, ((const unsigned char *) v16) + 8);
          fn_0a1abd0d3f_11(v21 + 32);
          memcpy(v21 + 64, v21, 32 * (sizeof(*v21)));
        {
          v20 = (unsigned int) 3;
          goto L1;
        }

        default:
          fn_0a1abd0d3f_13(v21, v16);
          fn_0a1abd0d3f_13(v21 + 32, ((const unsigned char *) v16) + 8);
          fn_0a1abd0d3f_11(v21 + 32);
          fn_0a1abd0d3f_13(v21 + 64, ((const unsigned char *) v16) + 16);
        {
          v20 = (unsigned int) 3;
          goto L1;
        }

      }

    }
    L1:
    ;

  }
  {
    unsigned int v22 = ((unsigned int) v8) - 0x8fe9550eu;
    if (v22 & (((unsigned int) 1) << 0))
      v22 = v22 * 0xd213de01u;
    else
      v22 = v22 ^ 0x21aa7199u;
    if (v22 & (((unsigned int) 1) << 1))
      v22 = v22 * 0x285860efu;
    else
      v22 = v22 ^ 0x86561615u;
    v22 = v22 * 0x2544ff8fu;
    v22 = v22 * 0x3ad2c867u;
    v22 = (v22 << 18) | (v22 >> 14);
    v22 = v22 * 0xb1bd19a7u;
    v22 = v22 & (((unsigned int) v8) + 0x88c26106u);
    v22 = (v22 < ((unsigned int) ((unsigned long) v9))) ? (v22 - ((unsigned int) ((unsigned long) v9))) : (((unsigned int) ((unsigned long) v9)) ^ v22);
    v0 = v0 - ((unsigned long) v22);
  }
  if ((v0 & 0xff) == 251)
  {
    return;
  }
  {
    unsigned int v28 = ((unsigned int) v2) ^ 0x965170b7u;
    if (v28 & (((unsigned int) 1) << 1))
      v28 = v28 * 0x6d0e958fu;
    else
      v28 = v28 ^ 0xd692373du;
    v28 = v28 & (((unsigned int) v1) ^ 0xc6a17a15u);
    if (v28 & (((unsigned int) 1) << 9))
      v28 = v28 * 0x112a5135u;
    else
      v28 = v28 ^ 0x260a0bdcu;
    v28 = (v28 << 28) | (v28 >> 4);
    v28 ^= v28 << 20;
    v28 = v28 | (((unsigned int) v3) + 0xf7f0d011u);
    v28 = v28 * 0x2685087fu;
    v28 += ((const unsigned char *) v9)[4];
    v6 = v6 ^ ((unsigned long) v28);
  }
  if ((v6 & 0xff) == 213)
  {
    return;
  }
  if (v20 > 5)
  {
    goto L2;
  }
  for (;;)
  {
    size_t v10;
    size_t v11;
    v9->f131 = fn_0a1abd0d3f_4(v9, &v10);
    if ((v9->f131 != ((void *) 0)) && (v9->f105 == 23))
    {
      v10 = 0;
    }
    v9->f133 = (v9->f132 = fn_0a1abd0d3f_6(v9, &v11));
    if ((v9->f132 != ((void *) 0)) && fn_0a1abd0d3f_2(v9))
    {
      v11 = 0;
    }
    v9->f134 = v10;
    v9->f135 = v11;
    v9->f137 = v8;
    v9->f136(&v9->f127);
    if (fn_0a1abd0d3f_1(v9))
    {
      goto L2;
    }
    if (v9->f132 != v9->f133)
    {
      {
        {
          t74 *v19 = (t74 *) v9;
          size_t v18 = (size_t) (v9->f132 - v9->f133);
          {
            if ((v19->f102 == 3) && (v19->f89 != v19->f90))
            {
              v19->f102 = 2;
            }
            v19->f99 += v18;
            if (v19->f99 >= v19->f100)
            {
              v19->f100 = v19->f99 - 1;
              fn_0a1abd0d3f_8(v19, 0);
            }
          }
          L0:
          ;

        }
      }
    }
    if (v10 != v9->f134)
    {
      fn_0a1abd0d3f_5(v9, v10 - v9->f134);
      if (v9->f134 == 0)
      {
        v8 = 0;
        continue;
      }
    }
    break;
  }

  {
    unsigned int v29 = ((unsigned int) v6) - 0x98b83e21u;
    v29 = (v29 << 29) | (v29 >> 3);
    for (unsigned int v14 = 0; v14 < 8u; v14++)
      v29 = (v29 * 0x89e997e5u) + (v29 >> 30);

    for (unsigned int v15 = 0; v15 < 4u; v15++)
      v29 = (v29 * 0xb5900fadu) + (v29 >> 11);

    v29 ^= v29 << 10;
    v29 = v29 * 0x10c7bc69u;
    v29 = v29 - (((unsigned int) v5) + 0x4a8d7150u);
    v7 = v7 - ((unsigned long) v29);
  }
  if ((v7 & 0xff) == 17)
  {
    return;
  }
  {
    unsigned long v23 = ((unsigned long) v8) + 0xa5e0f4c7cc1237d9ul;
    for (unsigned int v12 = 0; v12 < 6u; v12++)
      v23 = (v23 * 0x65a183451a121773ul) + (v23 >> 10);

    v23 = (v23 < ((unsigned long) v0)) ? (v23 - ((unsigned long) v0)) : (((unsigned long) v0) - v23);
    v23 = v23 - (((unsigned long) v0) ^ 0x545df5508c993c4ul);
    v23 ^= v23 >> 31;
    v1 = v1 - ((unsigned long) v23);
  }
  {
    unsigned long v26 = ((unsigned long) v8) ^ 0xbfe00020c73d1d15ul;
    v26 = (v26 > ((unsigned long) v2)) ? (v26 - ((unsigned long) v2)) : (((unsigned long) v2) - v26);
    v26 = (v26 << 1) | (v26 >> 63);
    v26 ^= v26 << 31;
    v26 = v26 & (((unsigned long) v2) ^ 0x7f8e3a3b16020401ul);
    v26 = v26 * 0x9cfa77cd3c88c8eful;
    for (unsigned int v13 = 0; v13 < 4u; v13++)
      v26 = (v26 * 0x3f925e230158d18bul) + (v26 >> 24);

    v26 = (v26 > ((unsigned long) v3)) ? (v26 - ((unsigned long) v3)) : (((unsigned long) v3) - v26);
    v4 = v4 + ((unsigned long) v26);
  }
  if ((v4 & 0xff) == 184)
  {
    {
      unsigned int v27 = ((unsigned int) v0) ^ 0xe054a61fu;
      v27 = (v27 < ((unsigned int) v1)) ? (v27 - ((unsigned int) v1)) : (((unsigned int) v1) - v27);
      v27 = v27 + (((unsigned int) v3) ^ 0x12d43d29u);
      v27 = v27 | (((unsigned int) v8) ^ 0x38fbb9e4u);
      if (v27 & (((unsigned int) 1) << 31))
        v27 = v27 * 0xb5b25635u;
      else
        v27 = v27 ^ 0x73939682u;
      v27 = (v27 > ((unsigned int) v4)) ? (v27 - ((unsigned int) v4)) : (((unsigned int) v4) ^ v27);
      v27 ^= v27 >> 27;
      v5 = v5 ^ ((unsigned long) v27);
    }
    if ((v5 & 0xff) == 164)
    {
      return;
    }
    return;
  }
  if ((v1 & 0xff) == 21)
  {
    return;
  }
  L2:
  return;

}

