#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
size_t strlen(const char *);
void fn_eb9887f054_1(t79 *, void *, size_t, int);
inline static int fn_eb9887f054_2(const t79 *v1)
{
  unsigned long v0 = 60649;
  {
    unsigned int v2 = ((unsigned int) ((unsigned long) v1)) - 0xd6914a91u;
    v2 = v2 + (((unsigned int) ((unsigned long) v1)) + 0x857303a6u);
    v2 = v2 - (((unsigned int) ((unsigned long) v1)) + 0xae245a3du);
    if (v2 & (((unsigned int) 1) << 27))
      v2 = v2 * 0xc719746fu;
    else
      v2 = v2 ^ 0xdcc41fb4u;
    v2 = v2 + (((unsigned int) ((unsigned long) v1)) + 0x554b4870u);
    v2 ^= v2 << 5;
    if (v2 & (((unsigned int) 1) << 20))
      v2 = v2 * 0x417fd797u;
    else
      v2 = v2 ^ 0xdd5de0c9u;
    if (v2 & (((unsigned int) 1) << 5))
      v2 = v2 * 0xf8eb8521u;
    else
      v2 = v2 ^ 0x8cb77fb6u;
    v2 = v2 ^ (((unsigned int) ((unsigned long) v1)) + 0x2ff566f5u);
    v2 = v2 * 0x45895f3fu;
    v2 = v2 ^ (((unsigned int) ((unsigned long) v1)) ^ 0x2884a144u);
    v0 = v0 ^ ((unsigned long) v2);
  }
  if ((v0 & 0xff) == 183)
  {
    return (int) v0;
  }
  return v1->f99;
}

inline static void fn_eb9887f054_3(t80 *v1)
{
  unsigned long v0 = 48511;
  v1->f203.f131.f95 = 0;
  {
    unsigned long v2 = ((unsigned long) ((unsigned long) v1)) + 0x4b975f769b9426f8ul;
    v2 ^= v2 >> 43;
    v2 = v2 | (((unsigned long) ((unsigned long) v1)) ^ 0x1cebf95921316c6eul);
    v2 = (v2 > ((unsigned long) ((unsigned long) v1))) ? (v2 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) ^ v2);
    v2 = (v2 > ((unsigned long) ((unsigned long) v1))) ? (v2 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) - v2);
    v2 = v2 * 0xe44b583f10712327ul;
    if (v2 & (((unsigned long) 1) << 13))
      v2 = v2 * 0xf9fcddd21f3b6a9ul;
    else
      v2 = v2 ^ 0x1135e338cd4e09d6ul;
    v2 = (v2 > ((unsigned long) ((unsigned long) v1))) ? (v2 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) ^ v2);
    v2 = v2 - (((unsigned long) ((unsigned long) v1)) + 0xa693bfd5f945a7eful);
    v0 = v0 ^ ((unsigned long) v2);
  }
  if ((v0 & 0xff) == 111)
  {
    return;
  }
}

void fn_eb9887f054_4(t79 *, int);
int fn_eb9887f054_5(t79 *);
void fn_eb9887f054_6(t79 *, void (*)(void *), void (*)(void *));
void fn_eb9887f054_7(void *);
void fn_eb9887f054_8(void *);
char *fn_eb9887f054_9(const char *, int);
char *getenv(const char *);
t85 fn_eb9887f054_10(void);
int fn_eb9887f054_11(t85, struct s20 *, char *, size_t, struct s20 **);
int fn_eb9887f054_12(const char *, struct s20 *, char *, size_t, struct s20 **);
__attribute__((noinline)) static void fn_eb9887f054_13(char **v1, char **v2, size_t *v3)
{
  unsigned long v0 = 64527;
  {
    unsigned long v4 = ((unsigned long) ((unsigned long) v2)) - 0x82756c71edf335a0ul;
    v4 = v4 + (((unsigned long) ((unsigned long) v1)) ^ 0x86b65f24f9934dcful);
    v4 = v4 + (((unsigned long) ((unsigned long) v2)) ^ 0xe97a68604eef46baul);
    v4 = (v4 > ((unsigned long) ((unsigned long) v1))) ? (v4 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) ^ v4);
    v4 = v4 & (((unsigned long) ((unsigned long) v1)) + 0x990bb0fb002314e4ul);
    v4 ^= v4 >> 50;
    if (v4 & (((unsigned long) 1) << 4))
      v4 = v4 * 0x79d9ade72f16a25ful;
    else
      v4 = v4 ^ 0xda6f48b0404fbfe8ul;
    v4 = (v4 < ((unsigned long) ((unsigned long) v2))) ? (v4 - ((unsigned long) ((unsigned long) v2))) : (((unsigned long) ((unsigned long) v2)) ^ v4);
    v0 = v0 - ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 6)
  {
    return;
  }
  {
    if (((*v3) < (4096 - 2)) && (*(*v2)))
    {
      for (;;)
      {
        (*v1)[(*v3)++] = *((*v2)++);
        if (!(((*v3) < (4096 - 7)) && (*(*v2))))
        {
          break;
        }
      }

    }
  }
}

int fn_eb9887f054(t80 *v9, const char *v25, unsigned int v23)
{
  unsigned long v7 = 12587;
  unsigned long v6 = 35225;
  unsigned long v5 = 37741;
  unsigned long v4 = 57083;
  unsigned long v3 = 30891;
  unsigned long v2 = 34344;
  unsigned long v1 = 65510;
  unsigned long v0 = 20342;
  {
    unsigned int v27 = ((unsigned int) v0) + 0x4324d2beu;
    v27 = (v27 << 19) | (v27 >> 13);
    v27 = (v27 << 25) | (v27 >> 7);
    v27 ^= v27 << 23;
    for (unsigned int v13 = 0; v13 < 3u; v13++)
      v27 = (v27 * 0x62aa4649u) + (v27 >> 6);

    v27 = v27 & (((unsigned int) v0) + 0x971badfau);
    v27 ^= v27 >> 8;
    v27 = v27 + (((unsigned int) ((unsigned long) v9)) ^ 0x9b67878fu);
    v1 = v1 + ((unsigned long) v27);
    {
      unsigned long v30 = ((unsigned long) v0) ^ 0x920c4b8a630fb2ddul;
      v30 = v30 - (((unsigned long) ((unsigned long) v25)) + 0xd49a2663e397a083ul);
      v30 = v30 - (((unsigned long) v3) + 0x4c651d5884c5c2c2ul);
      v30 ^= v30 >> 51;
      v30 ^= v30 >> 32;
      v30 = (v30 << 46) | (v30 >> 18);
      v30 ^= v30 >> 37;
      v30 ^= v30 << 40;
      v30 += ((const unsigned char *) v9)[15];
      v30 ^= v30 << 19;
      v30 = (v30 << 18) | (v30 >> 46);
      v4 = v4 - ((unsigned long) v30);
    }
  }
  if ((v1 & 0xff) == 158)
  {
    return (((((int) v1) - ((int) v2)) - ((int) v3)) - ((int) v4)) - ((int) v7);
  }
  int v24;
  {
    unsigned long v32 = ((unsigned long) ((unsigned long) v9)) - 0x4657260b34e87b2dul;
    v32 = (v32 < ((unsigned long) v1)) ? (v32 - ((unsigned long) v1)) : (((unsigned long) v1) - v32);
    v32 = v32 & (((unsigned long) v23) + 0xea5c7556a2134fe8ul);
    v32 ^= v32 << 12;
    v32 = v32 * 0x192ea2ef3e54e52ful;
    v32 = v32 ^ (((unsigned long) v5) ^ 0xe57213b6f66340e2ul);
    v32 = v32 | (((unsigned long) ((unsigned long) v9)) + 0x6733c6b337d5d8b3ul);
    v32 = (v32 << 63) | (v32 >> 1);
    v6 = v6 - ((unsigned long) v32);
  }
  if ((v6 & 0xff) == 122)
  {
    return ((int) v6) - ((int) v7);
  }
  int v22 = 0;
  size_t v15;
  fn_eb9887f054_1(&v9->f203, (void *) 0, 0, 0);
  v9->f203.f119 = v9->f203.f124;
  {
    unsigned long v29 = ((unsigned long) v0) - 0x68f7a9e66b9dfccbul;
    v29 = v29 * 0x94dd54089b179a2ful;
    v29 = v29 | (((unsigned long) ((unsigned long) v9)) ^ 0x135594f54142dd08ul);
    v29 += ((const unsigned char *) v9)[13];
    v29 += ((const unsigned char *) v25)[13];
    v29 = v29 & (((unsigned long) v1) ^ 0xcf33723e9a4046fcul);
    v3 = v3 + ((unsigned long) v29);
  }
  if (!v23)
  {
    {
      unsigned long v31 = ((unsigned long) v4) - 0xc7bdb5685e5c6b3ful;
      v31 = v31 * 0xb90057d98a887637ul;
      v31 = v31 * 0xd70652651d54305ul;
      v31 = v31 | (((unsigned long) ((unsigned long) v9)) ^ 0x6630555d888592d0ul);
      v31 = v31 ^ (((unsigned long) v1) ^ 0x32c714610105442bul);
      v31 = (v31 << 62) | (v31 >> 2);
      if (v31 & (((unsigned long) 1) << 28))
        v31 = v31 * 0xbefe699bc7ec2367ul;
      else
        v31 = v31 ^ 0x24c822bbe94ef5e2ul;
      if (v31 & (((unsigned long) 1) << 56))
        v31 = v31 * 0x199db2790d131a1bul;
      else
        v31 = v31 ^ 0x880dde690a952cbeul;
      v31 = v31 | (((unsigned long) v3) + 0xcf7c49d5aed9c8aaul);
      v31 = v31 ^ (((unsigned long) v3) ^ 0xe62c5237b991630eul);
      v31 ^= v31 << 14;
      v5 = v5 + ((unsigned long) v31);
    }
    if ((v5 & 0xff) == 115)
    {
      return ((int) v5) - ((int) v7);
    }
    fn_eb9887f054_3(v9);
  }
  {
    unsigned int v33 = ((unsigned int) v5) + 0x55dc4bbdu;
    v33 = v33 & (((unsigned int) v3) + 0x72256bfcu);
    v33 = v33 & (((unsigned int) ((unsigned long) v9)) + 0x6e675abfu);
    if (v33 & (((unsigned int) 1) << 28))
      v33 = v33 * 0x8d9b3733u;
    else
      v33 = v33 ^ 0xa0cb3d9u;
    if (v33 & (((unsigned int) 1) << 5))
      v33 = v33 * 0xe038b47fu;
    else
      v33 = v33 ^ 0xfe97c3c4u;
    v33 = (v33 < ((unsigned int) ((unsigned long) v25))) ? (v33 - ((unsigned int) ((unsigned long) v25))) : (((unsigned int) ((unsigned long) v25)) - v33);
    v33 = (v33 << 13) | (v33 >> 19);
    v33 = v33 + (((unsigned int) ((unsigned long) v9)) ^ 0x39de98beu);
    v7 = v7 ^ ((unsigned long) v33);
  }
  if (!fn_eb9887f054_5(&v9->f203))
  {
    {
      v24 = 0 + ((int) v22);
      goto L1;
    }
  }
  v9->f203.f135 = 0;
  if (!(v25 != ((void *) 0)))
  {
    v9->f203.f128[0] = 3;
  }
  else
  {
    v15 = strlen(v25) + 3;
    if ((sizeof(v9->f203.f128)) < v15)
    {
      fn_eb9887f054_4(&v9->f203, 1);
      {
        v24 = 0 + ((int) v22);
        goto L1;
      }
    }
    memcpy(v9->f203.f128, v25, v15);
  }
  {
    unsigned int v28 = ((unsigned int) ((unsigned long) v9)) + 0x16acf033u;
    v28 = v28 + (((unsigned int) ((unsigned long) v25)) ^ 0x792b9f08u);
    v28 = v28 & (((unsigned int) v1) + 0xeabbc94eu);
    for (unsigned int v14 = 0; v14 < 5u; v14++)
      v28 = (v28 * 0xc4219ad7u) + (v28 >> 6);

    v28 = v28 + (((unsigned int) v0) + 0xf1b6c5bau);
    v28 = (v28 << 4) | (v28 >> 28);
    v28 = (v28 << 26) | (v28 >> 6);
    if (v28 & (((unsigned int) 1) << 11))
      v28 = v28 * 0x83fd469fu;
    else
      v28 = v28 ^ 0xc2e6b2b2u;
    v2 = v2 + ((unsigned long) v28);
  }
  fn_eb9887f054_6(&v9->f203, fn_eb9887f054_7, fn_eb9887f054_8);
  {
    char **v18 = (char **) v9;
    char *v8 = (char *) v9;
    size_t *v19 = (size_t *) v25;
    {
      char *v17 = (*v18) + 2;
      size_t v12 = 0;
      char v10;
      char *v16 = fn_eb9887f054_9(v17, '/');
      if (v10 = *v16)
        *(v16++) = 3;
      *v18 = v16;
      char *v11 = (*v17) ? ((void *) 0) : (getenv("ACZX"));
      if (!v11)
      {
        struct s20 v20;
        struct s20 *v21;
        switch ((*v17) ? (fn_eb9887f054_12(v17, &v20, v8, 4096, &v21)) : (fn_eb9887f054_11(fn_eb9887f054_10(), &v20, v8, 4096, &v21)))
        {
          case 12:
          {
            v22 = (int) 1;
            {
              unsigned int v26 = ((unsigned int) ((unsigned long) v9)) + 0x81084423u;
              v26 = (v26 > ((unsigned int) ((unsigned long) v25))) ? (v26 - ((unsigned int) ((unsigned long) v25))) : (((unsigned int) ((unsigned long) v25)) ^ v26);
              v26 = v26 - (((unsigned int) ((unsigned long) v9)) + 0x931f2218u);
              v26 = v26 & (((unsigned int) v23) ^ 0x747b7edeu);
              if (v26 & (((unsigned int) 1) << 1))
                v26 = v26 * 0xb9b1044bu;
              else
                v26 = v26 ^ 0xb91fe3u;
              v0 = v0 ^ ((unsigned long) v26);
            }
            goto L0;
          }

          case 0:
            if (!v21)
            default:
          {
            v22 = (int) 3;
            goto L0;
          }


        }

        v11 = v20.f216;
      }
      fn_eb9887f054_13(&v8, &v11, &v12);
      if (*v11)
      {
        v22 = (int) 3;
        goto L0;
      }
      if (v8[v12] = v10)
        v8[++v12] = 0;
      *v19 = v12;
      {
        v22 = (int) 0;
        goto L0;
      }
    }
    L0:
    ;

  }
  ;
  {
    v24 = (fn_eb9887f054_2(&v9->f203) == 1) + ((int) v22);
    goto L1;
  }
  L1:
  return ((((v24 - ((int) v0)) - ((int) v2)) - ((int) v3)) - ((int) v4)) - ((int) v7);

}

