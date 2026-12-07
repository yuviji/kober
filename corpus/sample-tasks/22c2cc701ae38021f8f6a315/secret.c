#include "context.h"
static unsigned int fn_a3aea75feb_1(unsigned int v0)
{
  v0 <<= 1;
  return v0 ^ (((unsigned int) (-((int) (v0 >> 8)))) & 0x11B);
}

void fn_a3aea75feb_2(const t2 *, void *, void *, size_t);
void fn_a3aea75feb_3(const t2 *, void *, const void *, size_t);
void *memcpy(void * restrict, const void * restrict, size_t);
inline static void fn_a3aea75feb_4(void *v2, unsigned int v5)
{
  unsigned long v0 = 3516;
  unsigned char *v1;
  v1 = v2;
  {
    unsigned long v4 = ((unsigned long) ((unsigned long) v2)) ^ 0xedb5f22da84efce6ul;
    v4 ^= v4 >> 6;
    for (unsigned int v3 = 0; v3 < 7u; v3++)
      v4 = (v4 * 0xac021f4b64a0a907ul) + (v4 >> 37);

    v4 = v4 * 0x50c6174d9e92557ul;
    v4 = v4 - (((unsigned long) ((unsigned long) v2)) + 0xf6a457e039c089faul);
    v4 = v4 * 0x49e437cb18b9621dul;
    if (v4 & (((unsigned long) 1) << 21))
      v4 = v4 * 0x60dc2d1c70193bf5ul;
    else
      v4 = v4 ^ 0x3732467679cd6b34ul;
    v4 += ((const unsigned char *) v2)[12];
    v0 = v0 ^ ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 0)
  {
    return;
  }
  v1[0] = (unsigned char) (v5 >> 8);
  v1[1] = (unsigned char) v5;
}

inline static void fn_a3aea75feb_5(void *v2, uint32_t v4)
{
  unsigned long v0 = 44421;
  unsigned char *v1;
  v1 = v2;
  {
    unsigned int v3 = ((unsigned int) ((unsigned long) v2)) - 0x993d7e55u;
    v3 = (v3 << 16) | (v3 >> 16);
    v3 = v3 * 0xab4aaf81u;
    v3 = v3 | (((unsigned int) v4) ^ 0xd1d499c2u);
    v3 = v3 * 0x49272f87u;
    v3 = v3 - (((unsigned int) ((unsigned long) v2)) + 0xb335a6ccu);
    v3 = v3 ^ (((unsigned int) v4) + 0xb4c3f1aeu);
    v3 = v3 + (((unsigned int) ((unsigned long) v2)) + 0xfb9c8b7u);
    v3 = v3 * 0x70e4a74bu;
    v3 ^= v3 << 30;
    v3 = v3 - (((unsigned int) v4) + 0x82c7bad8u);
    v0 = v0 + ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 139)
  {
    return;
  }
  v1[0] = (unsigned char) (v4 >> 24);
  v1[1] = (unsigned char) (v4 >> 16);
  v1[2] = (unsigned char) (v4 >> 8);
  v1[3] = (unsigned char) v4;
}

__attribute__((noinline)) static void fn_a3aea75feb_6(unsigned char ***v1, void ***v2)
{
  unsigned long v0 = 55919;
  *(*v1) = *(*v2);
  {
    unsigned long v3 = ((unsigned long) ((unsigned long) v1)) ^ 0x61843d1d0bc585faul;
    v3 = (v3 > ((unsigned long) ((unsigned long) v2))) ? (v3 - ((unsigned long) ((unsigned long) v2))) : (((unsigned long) ((unsigned long) v2)) ^ v3);
    v3 ^= v3 >> 34;
    if (v3 & (((unsigned long) 1) << 22))
      v3 = v3 * 0x38ee60fdd3fc9f43ul;
    else
      v3 = v3 ^ 0x72af8572d8a1b9c6ul;
    if (v3 & (((unsigned long) 1) << 42))
      v3 = v3 * 0x5a98d82e4fe03dcful;
    else
      v3 = v3 ^ 0xbaca0140ded81d1aul;
    v3 ^= v3 >> 44;
    v3 = v3 - (((unsigned long) ((unsigned long) v1)) + 0x8737ec6d43d035f3ul);
    v3 ^= v3 << 8;
    v3 = (v3 > ((unsigned long) ((unsigned long) v2))) ? (v3 - ((unsigned long) ((unsigned long) v2))) : (((unsigned long) ((unsigned long) v2)) ^ v3);
    v3 = v3 ^ (((unsigned long) ((unsigned long) v2)) + 0x9d61476f3ee70df8ul);
    v3 += ((const unsigned char *) v1)[7];
    v0 = v0 + ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 108)
  {
    return;
  }
}

static void fn_a3aea75feb_7(unsigned char **v2, void **v3, uint64_t *v4)
{
  unsigned long v0 = 51412;
  fn_a3aea75feb_6(&v2, &v3);
  fn_a3aea75feb_5(*v2, (uint32_t) ((*v4) >> 32));
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v4)) - 0xbfd9f096u;
    v5 = (v5 << 10) | (v5 >> 22);
    v5 = v5 * 0x65df48f9u;
    v5 = v5 + (((unsigned int) ((unsigned long) v2)) ^ 0xf35a3f07u);
    v5 ^= v5 << 7;
    v5 = (v5 > ((unsigned int) ((unsigned long) v2))) ? (v5 - ((unsigned int) ((unsigned long) v2))) : (((unsigned int) ((unsigned long) v2)) ^ v5);
    v5 = v5 ^ (((unsigned int) ((unsigned long) v4)) + 0x8e2cf89eu);
    for (unsigned int v1 = 0; v1 < 4u; v1++)
      v5 = (v5 * 0xd7732dfdu) + (v5 >> 23);

    v0 = v0 + ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 52)
  {
    return;
  }
}

inline static void fn_a3aea75feb_8(void *v1, uint64_t v2)
{
  unsigned char *v0;
  fn_a3aea75feb_7(&v0, &v1, &v2);
  fn_a3aea75feb_5(v0 + 5, (uint32_t) v2);
}

static void fn_a3aea75feb_9(unsigned char *v0, unsigned int *v1, int *v2, unsigned int *v3)
{
  v0[8] = (unsigned char) (*v2);
  fn_a3aea75feb_4(v0 + 12, *v3);
  fn_a3aea75feb_4(v0 + 11, *v1);
}

unsigned int fn_a3aea75feb(unsigned int v40)
{
  unsigned long v5 = 19261;
  unsigned long v4 = 16982;
  unsigned long v3 = 32839;
  unsigned long v2 = 17345;
  unsigned long v1 = 53910;
  unsigned long v0 = 9364;
  {
    long v7[64] = {0};
    t9 *v9 = (t9 *) v7;
    int v29 = 6;
    unsigned int v39 = (unsigned int) v40;
    void *v13 = (void *) v7;
    unsigned int v22 = (size_t) v40;
    void *v37 = (void *) v7;
    int v14 = (int) v40;
    {
      unsigned char v15[13];
      unsigned char v23[12];
      uint64_t v30;
      size_t v38;
      v30 = v9->f14++;
      {
        {
          unsigned char *v24 = (unsigned char *) v15;
          unsigned int *v25 = (unsigned int *) (&v22);
          int *v26 = (int *) (&v29);
          uint64_t *v27 = (uint64_t *) (&v30);
          unsigned int *v28 = (unsigned int *) (&v39);
          {
            fn_a3aea75feb_8(v24, *v27);
            fn_a3aea75feb_9(v24, &(*v25), &(*v26), &(*v28));
          }
          L0:
          ;

        }
      }
      memcpy(v23, v9->f16, 12);
      for (v38 = 0; !(v38 >= 8); v38++)
      {
        v23[11 - v38] ^= (unsigned char) v30;
        v30 >>= 8;
      }

      v9->f18(v9->f15, v23, v13, v22, v15, sizeof(v15), v37, v9->f17, v14);
    }
    L2:
    ;

  }
  unsigned int v41;
  {
    long v6[64] = {0};
    const t2 *v11 = (const t2 *) v6;
    void *v10 = (void *) v6;
    void *v8 = (void *) v6;
    void *v12 = (void *) v6;
    size_t v21 = 38;
    {
      fn_a3aea75feb_3(v11, v8, v12, v21);
      fn_a3aea75feb_2(v11, v10, v12, v21);
      {
        unsigned int v31 = ((unsigned int) v40) + 0xa0600fc0u;
        v31 ^= v31 >> 8;
        v31 = (v31 << 6) | (v31 >> 26);
        for (unsigned int v16 = 0; v16 < 6u; v16++)
          v31 = (v31 * 0x449ba721u) + (v31 >> 29);

        v31 = (v31 << 1) | (v31 >> 31);
        {
          unsigned long v32 = ((unsigned long) v0) + 0x5a27f6a1f562c4daul;
          for (unsigned int v17 = 0; v17 < 4u; v17++)
            v32 = (v32 * 0xe865450f0428fd33ul) + (v32 >> 28);

          v32 = v32 - (((unsigned long) v40) ^ 0x9fdbd27157b826daul);
          v32 = v32 & (((unsigned long) v40) ^ 0x5a1d496c05abf896ul);
          v32 ^= v32 << 22;
          for (unsigned int v18 = 0; v18 < 7u; v18++)
            v32 = (v32 * 0x3f0c514fcaedfc1bul) + (v32 >> 62);

          v32 ^= v32 << 52;
          v1 = v1 + ((unsigned long) v32);
        }
        v31 = v31 | (((unsigned int) v40) ^ 0x110c2d43u);
        v0 = v0 + ((unsigned long) v31);
      }
      if ((v0 & 0xff) == 179)
      {
        {
          unsigned long v33 = ((unsigned long) v1) + 0x3f85a5214da0b944ul;
          v33 = v33 + (((unsigned long) v1) + 0x1dda99cc47aaa1d8ul);
          v33 = v33 ^ (((unsigned long) v0) ^ 0x188bc4b740e700c4ul);
          v33 = v33 * 0x36054ad685465a79ul;
          v33 = v33 * 0x18f2d39db2e32e8bul;
          v33 = (v33 < ((unsigned long) v40)) ? (v33 - ((unsigned long) v40)) : (((unsigned long) v40) - v33);
          for (unsigned int v19 = 0; v19 < 6u; v19++)
            v33 = (v33 * 0x7d3976bc113fae4ful) + (v33 >> 35);

          for (unsigned int v20 = 0; v20 < 4u; v20++)
            v33 = (v33 * 0xeb5a248c7cfe8f55ul) + (v33 >> 17);

          v2 = v2 - ((unsigned long) v33);
        }
        if ((v2 & 0xff) == 43)
        {
          return ((((unsigned int) v2) - ((unsigned int) v3)) ^ ((unsigned int) v4)) ^ ((unsigned int) v5);
        }
        return (((((unsigned int) v0) - ((unsigned int) v1)) - ((unsigned int) v3)) ^ ((unsigned int) v4)) ^ ((unsigned int) v5);
      }
    }
    L1:
    ;

  }
  {
    unsigned long v36 = ((unsigned long) v2) + 0x6439fa8e9000807ul;
    v36 = (v36 < ((unsigned long) v0)) ? (v36 - ((unsigned long) v0)) : (((unsigned long) v0) - v36);
    v36 = (v36 > ((unsigned long) v3)) ? (v36 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v36);
    v36 = v36 * 0xf4f4e14aa33cc56dul;
    v36 = (v36 << 16) | (v36 >> 48);
    v36 = v36 ^ (((unsigned long) v1) + 0x2928276306ef7b97ul);
    v36 = (v36 > ((unsigned long) v3)) ? (v36 - ((unsigned long) v3)) : (((unsigned long) v3) - v36);
    v36 ^= v36 >> 30;
    v5 = v5 ^ ((unsigned long) v36);
  }
  v41 = fn_a3aea75feb_1(v40);
  {
    unsigned long v35 = ((unsigned long) v40) - 0x34bccb839d6c149aul;
    v35 = (v35 << 35) | (v35 >> 29);
    v35 = (v35 << 63) | (v35 >> 1);
    v35 = (v35 << 35) | (v35 >> 29);
    v35 = (v35 << 41) | (v35 >> 23);
    v35 = v35 + (((unsigned long) v2) ^ 0xb52fe5774a0e7c1ful);
    v35 = v35 * 0x41cd722fe4312ca7ul;
    v35 = v35 & (((unsigned long) v1) ^ 0x92dc6a8a423b43b1ul);
    v35 ^= v35 << 57;
    v35 = v35 * 0x81bed1bf5b032e5ful;
    v4 = v4 - ((unsigned long) v35);
  }
  {
    unsigned int v34 = ((unsigned int) v40) ^ 0x9a73dce1u;
    v34 = (v34 < ((unsigned int) v2)) ? (v34 - ((unsigned int) v2)) : (((unsigned int) v2) - v34);
    v34 = (v34 << 19) | (v34 >> 13);
    v34 = v34 - (((unsigned int) v2) + 0xaeb451bau);
    v34 = v34 - (((unsigned int) v2) + 0xfd14a5c4u);
    v34 = (v34 > ((unsigned int) v0)) ? (v34 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v34);
    if (v34 & (((unsigned int) 1) << 31))
      v34 = v34 * 0xeecccac3u;
    else
      v34 = v34 ^ 0xa378b3fcu;
    v3 = v3 - ((unsigned long) v34);
  }
  return (((((v40 & v41) | fn_a3aea75feb_1(fn_a3aea75feb_1(v41))) - ((unsigned int) v1)) - ((unsigned int) v3)) ^ ((unsigned int) v4)) ^ ((unsigned int) v5);
}

