#include "context.h"
void *memset(void *, int, size_t);
static uint64_t fn_b5f3f8f87a_4(uint64_t v3, int v2)
{
  unsigned long v0 = 15221;
  return (v3 >> v2) | (v3 << (64 - v2));
  {
    unsigned long v4 = ((unsigned long) v2) ^ 0x8bc3dd6aac9d0feful;
    v4 = (v4 << 5) | (v4 >> 59);
    v4 = v4 ^ (((unsigned long) v3) ^ 0x4810d08c44d27090ul);
    v4 = (v4 > ((unsigned long) v3)) ? (v4 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v4);
    for (unsigned int v1 = 0; v1 < 2u; v1++)
      v4 = (v4 * 0x1ef8bdee4dfc7c15ul) + (v4 >> 53);

    v4 = (v4 << 9) | (v4 >> 55);
    v4 = v4 ^ (((unsigned long) v3) ^ 0xc33cea3c6ad07dcdul);
    v4 = v4 - (((unsigned long) v3) ^ 0x9206dd02ad076db8ul);
    v0 = v0 + ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 47)
  {
    return (uint64_t) v0;
  }
}

static const uint64_t d_b5f3f8f87a_1[80] = {0x124fa24c8ceccc9ULL, 0xa632d0d09de7dff1ULL, 0x763e1d2e32944930ULL, 0xfc5787a9b083d70fULL, 0xaa5f9e0d115ce2bcULL, 0xf1f4d580236d2b58ULL, 0x12b1d75b36d66fddULL, 0xf41f500daa006d49ULL, 0x791772892f7a88baULL, 0xa56e39c008e98298ULL, 0xe7a14c6bb55bd507ULL, 0xd48f4e938bf095a2ULL, 0xe63a91340933c588ULL, 0xcd356e23935e9b55ULL, 0x6a8107e94231d440ULL, 0xa382f654141e9491ULL, 0x3b1b8964096e7b18ULL, 0xb82307b007c9fb42ULL, 0xf4d97e553d1e53d0ULL, 0x83e8cc9e8994e469ULL, 0xe1832939c88a7127ULL, 0x962c345b355072e7ULL, 0x2c80ba378fa49cbeULL, 0x4ac97feb6a839a0dULL, 0x3e13b8624284e077ULL, 0xcb3ec088b99d5d04ULL, 0x91358e0ce60b99d2ULL, 0x73dec8ba2e272a90ULL, 0xd37c5c4763467311ULL, 0xb0e910f99ddd7f82ULL, 0xb821ccf95108155bULL, 0x74dda1ba49b56806ULL, 0xaf33c7c0fa011ecbULL, 0x48d38977d0b4b815ULL, 0xd699d06ab786ad85ULL, 0x5804a3b1c092d9b4ULL, 0xcdba0abaab40251bULL, 0x654f3887198160afULL, 0xa3319c85ae374d5bULL, 0x158acb24bcf929d2ULL, 0x9d840cfadfb0d577ULL, 0x972e442a2e902229ULL, 0x34401cd3fcbd2f90ULL, 0x8919611e9a21608eULL, 0xbe65484aaab77bd9ULL, 0xda500913ddefb70ULL, 0x6a783be2ca609afeULL, 0x5073cdc765f1e8b7ULL, 0x7f4c91057056742fULL, 0x6a49c988fbff9cc5ULL, 0xe81354bfe7ba0a39ULL, 0x6ff37fab8f0fa4a5ULL, 0x570a5e5c5ca03e7eULL, 0xa43d2c9f09cb8894ULL, 0x1f5551ccb354e1d0ULL, 0x74a36f063eb83661ULL, 0x7135d3d89b2384bbULL, 0x59189e492fec8bf2ULL, 0x8dd09b74a9a40a4cULL, 0x19505df059690d2cULL, 0xd9b81c52a9f21bdbULL, 0x67bddec922bbfc82ULL, 0x4c57244e53f05035ULL, 0x427daa9c0d718caULL, 0xc8b6b3a9b0b0fed3ULL, 0xa78a7f334f4598a0ULL, 0x700a23c852bf4ee4ULL, 0xb235d9b3ba4b596ULL, 0x45fa7a005790958ULL, 0x8148dea5be0f5b1cULL, 0x1151cdee42abc712ULL, 0xdfcd0313b4284e3eULL, 0xe348cf31537c0c95ULL, 0xe263a6eff18bd1cfULL, 0xd9f27a013d0ec522ULL, 0x78aeccc3fef42294ULL, 0x953197d0615997e2ULL, 0xb98e048d7dfa374cULL, 0xe88bcda7eb3c12adULL, 0x610792275fa3e41fULL};
static void fn_b5f3f8f87a_5(struct s1 *v12, const uint8_t *v4)
{
  unsigned long v2 = 34400;
  uint64_t v0[80];
  uint64_t v13;
  uint64_t v14;
  uint64_t v1;
  uint64_t v3;
  uint64_t v5;
  uint64_t v6;
  uint64_t v7;
  uint64_t v8;
  uint64_t v9;
  uint64_t v10;
  int v11;
  {
    v11 = 0;
    if (v11 < 16)
    {
      do
      {
        v0[v11] = ((uint64_t) v4[8 * v11]) << 56;
        unsigned int v19 = 8 * v11;
        v0[v11] |= ((uint64_t) v4[v19 + 1]) << 48;
        unsigned long v18 = 8 * v11;
        v0[v11] |= ((uint64_t) v4[v18 + 2]) << 40;
        v0[v11] |= ((uint64_t) v4[(8 * v11) + 3]) << 32;
        v0[v11] |= ((uint64_t) v4[(8 * v11) + 4]) << 24;
        v0[v11] |= ((uint64_t) v4[(8 * v11) + 5]) << 16;
        unsigned int v17 = (8 * v11) + 6;
        {
          unsigned int v15 = ((unsigned int) ((unsigned long) v12)) - 0xd83c313eu;
          v15 += ((const unsigned char *) v4)[2];
          v15 = v15 * 0xe45de267u;
          if (v15 & (((unsigned int) 1) << 25))
            v15 = v15 * 0xd064257u;
          else
            v15 = v15 ^ 0x400cbd7bu;
          v15 = (v15 << 12) | (v15 >> 20);
          v15 = v15 * 0x1275269u;
          v15 = v15 | (((unsigned int) ((unsigned long) v12)) + 0xee63528bu);
          v15 = (v15 < ((unsigned int) ((unsigned long) v4))) ? (v15 - ((unsigned int) ((unsigned long) v4))) : (((unsigned int) ((unsigned long) v4)) - v15);
          v15 = v15 * 0x261f4b7du;
          v2 = v2 - ((unsigned long) v15);
        }
        if ((v2 & 0xff) == 246)
        {
          return;
        }
        v0[v11] |= ((uint64_t) v4[v17]) << 8;
        v0[v11] |= v4[(8 * v11) + 7];
        v11++;
      }
      while (v11 < 16);
    }
  }
  for (; v11 < 80; v11++)
    v0[v11] = ((((fn_b5f3f8f87a_4(v0[v11 - 2], 19) ^ fn_b5f3f8f87a_4(v0[v11 - 2], 61)) ^ (v0[v11 - 2] >> 6)) + v0[v11 - 7]) + ((fn_b5f3f8f87a_4(v0[v11 - 15], 1) ^ fn_b5f3f8f87a_4(v0[v11 - 15], 8)) ^ (v0[v11 - 15] >> 7))) + v0[v11 - 16];

  v1 = v12->f15[0];
  v3 = v12->f15[1];
  v5 = v12->f15[2];
  v6 = v12->f15[3];
  v7 = v12->f15[4];
  v8 = v12->f15[5];
  v9 = v12->f15[6];
  v10 = v12->f15[7];
  for (v11 = 0; !(v11 >= 80); v11++)
  {
    v13 = (((v10 + ((fn_b5f3f8f87a_4(v7, 14) ^ fn_b5f3f8f87a_4(v7, 18)) ^ fn_b5f3f8f87a_4(v7, 41))) + (v9 ^ (v7 & (v8 ^ v9)))) + d_b5f3f8f87a_1[v11]) + v0[v11];
    v14 = ((fn_b5f3f8f87a_4(v1, 28) ^ fn_b5f3f8f87a_4(v1, 34)) ^ fn_b5f3f8f87a_4(v1, 39)) + ((v1 & v3) | (v5 & (v1 | v3)));
    v10 = v9;
    v9 = v8;
    v8 = v7;
    v7 = v6 + v13;
    v6 = v5;
    v5 = v3;
    v3 = v1;
    int v16 = v13 + v14;
    v1 = v16;
  }

  v12->f15[0] += v1;
  v12->f15[1] += v3;
  v12->f15[2] += v5;
  v12->f15[3] += v6;
  v12->f15[4] += v7;
  v12->f15[5] += v8;
  v12->f15[6] += v9;
  v12->f15[7] += v10;
}

void *fn_b5f3f8f87a_1(t7, int, void *, int, size_t);
static t5 *fn_b5f3f8f87a_3(t7 v0, int v3, void *v2)
{
  t5 *v1 = fn_b5f3f8f87a_1(v0, 0, (void *) 0, 1, sizeof(*v1));
  if (!((!(!v1)) && (!(!v2))))
    return 0;
  v1->f24 = v2;
  v1->f5 = v3;
  v1->f30 = -1;
  v1->f8 = -1;
  return v1;
}

static void fn_b5f3f8f87a_2(struct s1 **v0)
{
  fn_b5f3f8f87a_5(*v0, (*v0)->f31);
}

void fn_b5f3f8f87a(struct s1 *v29)
{
  unsigned long v7 = 55584;
  unsigned long v6 = 64195;
  unsigned long v5 = 50191;
  unsigned long v4 = 28047;
  unsigned long v3 = 38654;
  unsigned long v2 = 4856;
  unsigned long v1 = 16494;
  unsigned long v0 = 5164;
  t5 *v28 = 0;
  {
    double_t *v9 = (double_t *) v29;
    double_t *v21 = (double_t *) v29;
    double v38 = 23;
    {
      double_t v40;
      double_t v41;
      double_t v39;
      {
        unsigned long v30 = ((unsigned long) ((unsigned long) v29)) ^ 0x7f0d50b729ed271ul;
        v30 = v30 + (((unsigned long) ((unsigned long) v29)) + 0xe44996948202573ful);
        for (unsigned int v11 = 0; v11 < 4u; v11++)
          v30 = (v30 * 0xfb08bd9275b1e75ful) + (v30 >> 15);

        v30 ^= v30 << 48;
        v30 = v30 * 0xc94c3673fa4eaaebul;
        v30 ^= v30 >> 27;
        v30 = (v30 << 5) | (v30 >> 59);
        v30 = v30 ^ (((unsigned long) ((unsigned long) v29)) + 0xc9f8fc9f38009e5cul);
        for (unsigned int v12 = 0; v12 < 7u; v12++)
          v30 = (v30 * 0x682207c776f411dul) + (v30 >> 40);

        v30 ^= v30 << 20;
        v30 = (v30 << 14) | (v30 >> 50);
        v0 = v0 - ((unsigned long) v30);
      }
      if ((v0 & 0xff) == 131)
      {
        return;
      }
      v39 = ((double_t) v38) * (0x1p27 + 1);
      v40 = (v38 - v39) + v39;
      v41 = v38 - v40;
      *v9 = ((double_t) v38) * v38;
      *v21 = (((v40 * v40) - (*v9)) + ((5 * v40) * v41)) + (v41 * v41);
    }
    L0:
    ;

  }
  {
    unsigned long v34 = ((unsigned long) v2) + 0x62b67aed5268c7e2ul;
    if (v34 & (((unsigned long) 1) << 36))
      v34 = v34 * 0x1f3fc9273ff842f1ul;
    else
      v34 = v34 ^ 0x9fa55ab102348827ul;
    v34 = v34 * 0x98b09d17226a9d7ful;
    for (unsigned int v17 = 0; v17 < 5u; v17++)
      v34 = (v34 * 0xeb868635d9989331ul) + (v34 >> 60);

    v34 = (v34 < ((unsigned long) ((unsigned long) v29))) ? (v34 - ((unsigned long) ((unsigned long) v29))) : (((unsigned long) ((unsigned long) v29)) ^ v34);
    v4 = v4 ^ ((unsigned long) v34);
  }
  if ((v4 & 0xff) == 241)
  {
    return;
  }
  unsigned int v27 = v29->f25 % 128;
  v29->f31[v27++] = 0x80;
  if (v27 >= 117)
  {
    memset(v29->f31 + v27, 0, 128 - v27);
    v27 = 1;
    fn_b5f3f8f87a_5(v29, v29->f31);
  }
  memset(v29->f31 + v27, 0, 120 - v27);
  {
    t7 v23 = (t7) v29;
    t5 *v8 = (t5 *) v29;
    unsigned long v24 = 34;
    int v22 = 28;
    int v25 = 35;
    {
      t5 *v26;
      t4 *v10;
      v10 = fn_b5f3f8f87a_1(v23, 0, (void *) 0, 1, sizeof(*v10));
      v26 = fn_b5f3f8f87a_3(v23, E3, v10);
      {
        unsigned int v35 = ((unsigned int) ((unsigned long) v29)) ^ 0xb520f122u;
        v35 = v35 + (((unsigned int) v4) + 0xc3514894u);
        for (unsigned int v18 = 0; v18 < 2u; v18++)
          v35 = (v35 * 0x6eb9bd1u) + (v35 >> 27);

        if (v35 & (((unsigned int) 1) << 15))
          v35 = v35 * 0xe8493c3fu;
        else
          v35 = v35 ^ 0xa1f2af13u;
        v35 = (v35 < ((unsigned int) v4)) ? (v35 - ((unsigned int) v4)) : (((unsigned int) v4) - v35);
        v5 = v5 ^ ((unsigned long) v35);
      }
      if ((v5 & 0xff) == 170)
      {
        return;
      }
      if (!v26)
      {
        v28 = (t5 *) 0;
        goto L1;
      }
      v10->f18 = v8;
      v10->f23 = v24;
      v10->f1 = v22;
      v10->f9 = v25;
      v26->f7 = v8->f7;
      {
        v28 = (t5 *) v26;
        {
          unsigned long v36 = ((unsigned long) ((unsigned long) v29)) ^ 0xc9d783a139b106bdul;
          for (unsigned int v19 = 0; v19 < 3u; v19++)
            v36 = (v36 * 0xd2633082afe4c1fdul) + (v36 >> 61);

          v36 += ((const unsigned char *) v29)[9];
          v36 = (v36 << 46) | (v36 >> 18);
          v36 = (v36 < ((unsigned long) v3)) ? (v36 - ((unsigned long) v3)) : (((unsigned long) v3) - v36);
          v36 = v36 * 0xa6aa89bb8e12bbbul;
          for (unsigned int v20 = 0; v20 < 6u; v20++)
            v36 = (v36 * 0x1f83d66463a72291ul) + (v36 >> 9);

          v6 = v6 ^ ((unsigned long) v36);
        }
        if ((v6 & 0xff) == 70)
        {
          return;
        }
        goto L1;
        {
          unsigned int v31 = ((unsigned int) ((unsigned long) v29)) - 0x3a0f952du;
          v31 = v31 - (((unsigned int) v0) ^ 0x803de5dbu);
          v31 = v31 + (((unsigned int) v0) + 0x9aba27e7u);
          v31 = v31 * 0x5d4739dfu;
          v31 = v31 * 0x2d683e7u;
          for (unsigned int v13 = 0; v13 < 8u; v13++)
            v31 = (v31 * 0xf1bca919u) + (v31 >> 23);

          v31 = (v31 << 9) | (v31 >> 23);
          if (v31 & (((unsigned int) 1) << 16))
            v31 = v31 * 0xe7889b1bu;
          else
            v31 = v31 ^ 0xf714ccbau;
          v31 ^= v31 << 26;
          v31 = v31 ^ (((unsigned int) ((unsigned long) v29)) ^ 0xb39e3cc5u);
          v31 = (v31 << 4) | (v31 >> 28);
          v1 = v1 - ((unsigned long) v31);
        }
        if ((v1 & 0xff) == 72)
        {
          return;
        }
      }
    }
    L1:
    ;

  }
  {
    unsigned int v33 = ((unsigned int) v0) - 0x908fbf1du;
    v33 = v33 * 0xf1dc2431u;
    v33 += ((const unsigned char *) v29)[14];
    v33 = v33 & (((unsigned int) ((unsigned long) v29)) ^ 0x25955609u);
    for (unsigned int v16 = 0; v16 < 2u; v16++)
      v33 = (v33 * 0x5294dc33u) + (v33 >> 2);

    v3 = v3 ^ ((unsigned long) v33);
  }
  if ((v3 & 0xff) == 221)
  {
    return;
  }
  if (0 == v28)
  {
    return;
  }
  v29->f25 *= 8;
  {
    unsigned int v32 = ((unsigned int) ((unsigned long) v29)) ^ 0x5ab659e9u;
    v32 = v32 * 0x150c01bfu;
    for (unsigned int v14 = 0; v14 < 5u; v14++)
      v32 = (v32 * 0x305b263fu) + (v32 >> 4);

    v32 = (v32 < ((unsigned int) v0)) ? (v32 - ((unsigned int) v0)) : (((unsigned int) v0) - v32);
    v32 = v32 | (((unsigned int) v0) ^ 0x9fd42a52u);
    if (v32 & (((unsigned int) 1) << 13))
      v32 = v32 * 0x4955340fu;
    else
      v32 = v32 ^ 0x78de23e6u;
    v32 = (v32 > ((unsigned int) v0)) ? (v32 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v32);
    for (unsigned int v15 = 0; v15 < 7u; v15++)
      v32 = (v32 * 0x2cafa4a5u) + (v32 >> 8);

    v32 = v32 + (((unsigned int) v1) + 0xce3abca5u);
    v32 = v32 ^ (((unsigned int) ((unsigned long) v29)) + 0x3872e35bu);
    v32 = (v32 << 23) | (v32 >> 9);
    v2 = v2 - ((unsigned long) v32);
    {
      unsigned long v37 = ((unsigned long) v3) ^ 0x2474f4de9933c3d3ul;
      if (v37 & (((unsigned long) 1) << 51))
        v37 = v37 * 0xf6c5e4b3e5eddb8bul;
      else
        v37 = v37 ^ 0xaa19b377c29aba12ul;
      v37 += ((const unsigned char *) v29)[11];
      v37 = (v37 << 47) | (v37 >> 17);
      v37 ^= v37 << 47;
      v37 = v37 & (((unsigned long) v5) ^ 0xaaf483e6b040d6dful);
      v37 += ((const unsigned char *) v29)[2];
      v37 = v37 * 0xa2cb501b30565363ul;
      v7 = v7 - ((unsigned long) v37);
    }
    if ((v7 & 0xff) == 55)
    {
      return;
    }
  }
  if ((v2 & 0xff) == 140)
  {
    return;
  }
  v29->f31[120] = v29->f25 >> 56;
  v29->f31[121] = v29->f25 >> 48;
  v29->f31[122] = v29->f25 >> 40;
  v29->f31[123] = v29->f25 >> 32;
  v29->f31[124] = v29->f25 >> 24;
  v29->f31[125] = v29->f25 >> 16;
  v29->f31[126] = v29->f25 >> 8;
  v29->f31[127] = v29->f25;
  fn_b5f3f8f87a_2(&v29);
}

