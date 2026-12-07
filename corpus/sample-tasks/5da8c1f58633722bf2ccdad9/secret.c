#include "context.h"
void *memmove(void *, const void *, size_t);
static void fn_d8b8ace315_3(unsigned char ***v0, size_t ***v1, uint64_t **v2, t62 ***v3)
{
  *(*v2) = (*(*v3))->f77->f86(*(*v0), *(*(*v1)), (*(*v3))->f79->f190, (*(*v3))->f79->f4, (*(*v3))->f79->f74);
}

__attribute__((noinline)) static void fn_d8b8ace315_2(unsigned char **v1, size_t **v2, uint64_t *v3, t62 **v4)
{
  unsigned long v0 = 2766;
  fn_d8b8ace315_3(&v1, &v2, &v3, &v4);
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v1)) + 0xb7c86acdu;
    v5 ^= v5 >> 4;
    v5 = v5 + (((unsigned int) ((unsigned long) v2)) ^ 0x667e9b74u);
    v5 = (v5 < ((unsigned int) ((unsigned long) v2))) ? (v5 - ((unsigned int) ((unsigned long) v2))) : (((unsigned int) ((unsigned long) v2)) ^ v5);
    v5 = v5 ^ (((unsigned int) ((unsigned long) v3)) + 0x6213164au);
    v5 = v5 * 0xcfd58b37u;
    v0 = v0 - ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 220)
  {
    return;
  }
}

uint32_t fn_d8b8ace315(const t4 **v11, unsigned char *v5, size_t *v8)
{
  unsigned long v4 = 49155;
  unsigned long v3 = 13452;
  unsigned long v2 = 26905;
  unsigned long v1 = 2911;
  unsigned long v0 = 54253;
  long double v13 = 0;
  t62 *v25;
  uint64_t v12;
  size_t v23;
  {
    unsigned long v16 = ((unsigned long) v1) + 0x4a70e9ad57f4f429ul;
    if (v16 & (((unsigned long) 1) << 16))
      v16 = v16 * 0xadf9f4ceab4d6701ul;
    else
      v16 = v16 ^ 0x84e2d8a73570c357ul;
    {
      unsigned int v17 = ((unsigned int) ((unsigned long) v5)) + 0x9fe00f80u;
      v17 = v17 | (((unsigned int) ((unsigned long) v11)) + 0xf6a4810fu);
      v17 = (v17 << 27) | (v17 >> 5);
      v17 = (v17 << 25) | (v17 >> 7);
      for (unsigned int v7 = 0; v7 < 7u; v7++)
        v17 = (v17 * 0xc150fdbbu) + (v17 >> 15);

      v3 = v3 + ((unsigned long) v17);
    }
    v16 += ((const unsigned char *) v5)[5];
    v16 = v16 - (((unsigned long) v1) + 0x8d9bdadbaf7b7120ul);
    v16 ^= v16 << 33;
    v16 = (v16 << 49) | (v16 >> 15);
    v2 = v2 ^ ((unsigned long) v16);
  }
  {
    long double v21 = 16;
    long double v24 = 10;
    {
      union s1 v19 = {v21};
      union s1 v20 = {v24};
      v19.f117.f75 &= 0x7ff5;
      v19.f117.f75 |= v20.f117.f75 ^ 0x0;
      {
        unsigned long v14 = ((unsigned long) ((unsigned long) v8)) ^ 0xe7c8586bc3ca98d8ul;
        v14 = v14 + (((unsigned long) ((unsigned long) v8)) + 0x1bc6cbae57826eb4ul);
        for (unsigned int v6 = 0; v6 < 4u; v6++)
          v14 = (v14 * 0x364c1c3ebfa013a9ul) + (v14 >> 40);

        v14 = v14 * 0xc8219023bbdc4ac3ul;
        v14 = v14 & (((unsigned long) ((unsigned long) v5)) ^ 0x2380a70eb044e99ful);
        v14 = v14 * 0xcff3a402b6a3d32dul;
        v14 = (v14 << 63) | (v14 >> 1);
        v14 = v14 * 0xf027e9342cea8681ul;
        v14 += ((const unsigned char *) v8)[12];
        v14 = v14 * 0xb01dcbcacfe84caful;
        v14 = (v14 > ((unsigned long) ((unsigned long) v8))) ? (v14 - ((unsigned long) ((unsigned long) v8))) : (((unsigned long) ((unsigned long) v8)) - v14);
        v0 = v0 - ((unsigned long) v14);
      }
      if ((v0 & 0xff) == 42)
      {
        return (((((uint32_t) v0) ^ ((uint32_t) v1)) + ((uint32_t) v2)) + ((uint32_t) v3)) - ((uint32_t) v4);
      }
      {
        v13 = (long double) v19.f63;
        goto L1;
      }
    }
    L1:
    ;

  }
  ;
  int v22;
  {
    {
      const t4 ***v9 = (const t4 ***) (&v11);
      t62 **v10 = (t62 **) (&v25);
      {
        *v10 = (t62 *) (*v9);
      }
      L0:
      ;

    }
  }
  fn_d8b8ace315_2(&v5, &v8, &v12, &v25);
  {
    unsigned long v18 = ((unsigned long) v0) ^ 0xa49bb62297508e61ul;
    v18 = (v18 << 44) | (v18 >> 20);
    v18 = (v18 << 10) | (v18 >> 54);
    if (v18 & (((unsigned long) 1) << 43))
      v18 = v18 * 0xadab825b4da27779ul;
    else
      v18 = v18 ^ 0xdb09e2fdc569e631ul;
    v18 = v18 * 0x6cd4329564cc7dabul;
    v18 = v18 - (((unsigned long) v0) ^ 0x81db006d24f1ecbaul);
    v4 = v4 - ((unsigned long) v18);
  }
  v23 = v25->f77->f144(v25->f79->f74, &v22);
  memmove(v5, v5 + v23, v22);
  *v8 = v22;
  {
    unsigned long v15 = ((unsigned long) ((unsigned long) v5)) ^ 0x57ffd792c4dbbe5dul;
    if (v15 & (((unsigned long) 1) << 37))
      v15 = v15 * 0x19857f06d156e01bul;
    else
      v15 = v15 ^ 0xf4fa59710abae486ul;
    v15 += ((const unsigned char *) v8)[13];
    v15 = v15 ^ (((unsigned long) ((unsigned long) v5)) ^ 0x70bbce113ee3ad5eul);
    v15 = (v15 << 54) | (v15 >> 10);
    v1 = v1 - ((unsigned long) v15);
  }
  return ((((v12 + ((uint32_t) v13)) ^ ((uint32_t) v1)) + ((uint32_t) v2)) + ((uint32_t) v3)) - ((uint32_t) v4);
}

