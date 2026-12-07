#include "context.h"
inline static uint32_t fn_3c9eec96f3_3(uint32_t v3)
{
  unsigned long v0 = 23264;
  uint32_t v1;
  v1 = (uint32_t) v3;
  return ((~(v1 | (-v1))) >> 31) - ((uint32_t) v0);
  {
    unsigned long v2 = ((unsigned long) v3) + 0x5b030542c8f5edb2ul;
    v2 = v2 * 0x107779e717eb19d9ul;
    v2 = v2 | (((unsigned long) v3) + 0x9b9e75901427d357ul);
    v2 = v2 * 0xd4ede8379e660f1bul;
    if (v2 & (((unsigned long) 1) << 45))
      v2 = v2 * 0xe17139dbff7f9e81ul;
    else
      v2 = v2 ^ 0xd90e90512c17ae59ul;
    v2 = v2 - (((unsigned long) v3) ^ 0xe4c84033caadd0c6ul);
    v2 = v2 + (((unsigned long) v3) + 0x48d484e48572924ful);
    if (v2 & (((unsigned long) 1) << 16))
      v2 = v2 * 0x41883a2f28e34ad9ul;
    else
      v2 = v2 ^ 0x9123b0f5e5ca5a5ul;
    v2 = (v2 < ((unsigned long) v3)) ? (v2 - ((unsigned long) v3)) : (((unsigned long) v3) - v2);
    v2 = (v2 << 56) | (v2 >> 8);
    v0 = v0 - ((unsigned long) v2);
  }
}

void fn_3c9eec96f3_1(void *, size_t, const uint32_t *);
uint32_t fn_3c9eec96f3_2(uint32_t);
int memcmp(const void *, const void *, size_t);
static int fn_3c9eec96f3_4(short *v2, const unsigned char *v0, const unsigned char *v3)
{
  unsigned int v1 = 0;
  for (;;)
  {
    if ((*v3) & 0xc0)
    {
      for (;;)
      {
        if (((*v3) & 0xc0) == 0xc0)
          return 0;
        v3 = v0 + (((v3[0] & 0x3f) << 8) | v3[1]);
        if (!((*v3) & 0xc0))
        {
          break;
        }
      }

    }
    if (!(*v3))
      return v1;
    if ((v3 - v0) >= 0x4000)
      return 0;
    v2[v1++] = v3 - v0;
    v3 += (*v3) + 1;
  }

}

uint32_t fn_3c9eec96f3(const t1 **v33, const uint32_t *v50, int v26, uint32_t *v35, size_t v46, t2 v25)
{
  unsigned long v8 = 16972;
  unsigned long v7 = 58152;
  unsigned long v6 = 10829;
  unsigned long v5 = 51771;
  unsigned long v4 = 2554;
  unsigned long v3 = 9039;
  unsigned long v2 = 51982;
  unsigned long v1 = 32596;
  int v32 = 0;
  unsigned char *v54;
  size_t v53;
  {
    int *v31 = (int *) v33;
    const unsigned char *v10 = (const unsigned char *) v50;
    const unsigned char *v12 = (const unsigned char *) v33;
    const char *v13 = (const char *) v33;
    const unsigned char *v22 = (const unsigned char *) v33;
    int v27 = (int) v26;
    {
      int v20;
      int v29;
      int v24 = 0;
      short v30[128];
      int v28 = fn_3c9eec96f3_4(v30, v10, v12);
      if (!v28)
      {
        v32 = (int) 0;
        goto L1;
      }
      for (;;)
      {
        v20 = v22[--v27];
        v29 = v30[--v28];
        v13 -= v20;
        if ((v20 != v10[v29]) || memcmp((v10 + v29) + 1, v13, v20))
        {
          v32 = (int) v24;
          goto L1;
        }
        *v31 = v29;
        v24 += v20;
        if (v27)
          v24++;
        if ((!v27) || (!v28))
        {
          v32 = (int) v24;
          goto L1;
        }
        v13--;
      }

    }
    L1:
    ;

  }
  ;
  size_t v55;
  size_t v56;
  {
    unsigned long v43 = ((unsigned long) v26) + 0xec4c7c6220575334ul;
    if (v43 & (((unsigned long) 1) << 7))
      v43 = v43 * 0x808e0626875c352bul;
    else
      v43 = v43 ^ 0x52f326668c866dul;
    if (v43 & (((unsigned long) 1) << 7))
      v43 = v43 * 0xcd8cc43b9b71e06dul;
    else
      v43 = v43 ^ 0xd55432c2139afa96ul;
    v43 = v43 * 0xff13a143363ff765ul;
    v43 += ((const unsigned char *) v50)[7];
    v43 = v43 ^ (((unsigned long) v2) ^ 0xc2b27b0d8e1e2588ul);
    v43 = v43 ^ (((unsigned long) v4) + 0x94bd88ebafc7e896ul);
    v43 = (v43 << 35) | (v43 >> 29);
    v6 = v6 ^ ((unsigned long) v43);
  }
  size_t v47;
  uint32_t v9;
  unsigned int v11;
  {
    unsigned int v39 = ((unsigned int) v46) ^ 0x24d5224cu;
    v39 = (v39 << 13) | (v39 >> 19);
    if (v39 & (((unsigned int) 1) << 4))
      v39 = v39 * 0xf300c6f7u;
    else
      v39 = v39 ^ 0xd73b1e16u;
    v39 = (v39 << 6) | (v39 >> 26);
    v39 = (v39 << 19) | (v39 >> 13);
    v39 = (v39 << 23) | (v39 >> 9);
    v39 += ((const unsigned char *) v50)[0];
    v39 = (v39 << 24) | (v39 >> 8);
    if (v39 & (((unsigned int) 1) << 17))
      v39 = v39 * 0x1708d52bu;
    else
      v39 = v39 ^ 0x828b0b3cu;
    v2 = v2 - ((unsigned long) v39);
  }
  {
    unsigned long v38 = ((unsigned long) v26) - 0x35cb06af89ec93adul;
    {
      unsigned long v44 = ((unsigned long) ((unsigned long) v50)) ^ 0x4bb372d894ccdf93ul;
      v44 = (v44 << 18) | (v44 >> 46);
      v44 += ((const unsigned char *) v35)[10];
      v44 = v44 * 0xfc7fae15ac9d8d51ul;
      v44 ^= v44 << 16;
      v44 ^= v44 >> 23;
      v7 = v7 ^ ((unsigned long) v44);
    }
    v38 = v38 * 0xb41efb4a7d0e7623ul;
    for (unsigned int v17 = 0; v17 < 5u; v17++)
      v38 = (v38 * 0x4a55df9598e17f69ul) + (v38 >> 26);

    for (unsigned int v18 = 0; v18 < 5u; v18++)
      v38 = (v38 * 0xb94d8193574cd56bul) + (v38 >> 45);

    v38 ^= v38 << 31;
    v38 ^= v38 << 50;
    v38 ^= v38 >> 33;
    v38 += ((const unsigned char *) v50)[6];
    v38 ^= v38 >> 24;
    v1 = v1 ^ ((unsigned long) v38);
  }
  uint32_t v51;
  {
    unsigned int v42 = ((unsigned int) v3) - 0xf4b09190u;
    if (v42 & (((unsigned int) 1) << 27))
      v42 = v42 * 0xca3ff875u;
    else
      v42 = v42 ^ 0x2a624cefu;
    v42 = v42 - (((unsigned int) ((unsigned long) v33)) + 0x25211372u);
    v42 = v42 | (((unsigned int) v26) ^ 0xff34783au);
    v42 = (v42 > ((unsigned int) v3)) ? (v42 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v42);
    v42 = (v42 < ((unsigned int) v3)) ? (v42 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v42);
    v42 = (v42 << 22) | (v42 >> 10);
    v42 = (v42 << 24) | (v42 >> 8);
    v42 = v42 & (((unsigned int) v1) ^ 0xf73963dau);
    if (v42 & (((unsigned int) 1) << 29))
      v42 = v42 * 0xad3cc137u;
    else
      v42 = v42 ^ 0xd50df44fu;
    if (v42 & (((unsigned int) 1) << 20))
      v42 = v42 * 0x886ecfbu;
    else
      v42 = v42 ^ 0x8b5ec1abu;
    v5 = v5 - ((unsigned long) v42);
  }
  v54 = (unsigned char *) v35;
  v55 = ((v50[0] - (v50[0] >> 5)) + 7) >> 1;
  fn_3c9eec96f3_1(v54, v55, v50);
  v11 = 0;
  for (v47 = 0; v47 < v55; v47++)
  {
    unsigned int v49;
    v49 = v54[v47];
    v54[v47] = (unsigned char) ((v49 >> 1) | v11);
    v11 = v49 * 128;
  }

  v56 = (v55 + 3) >> 2;
  v46 -= v56;
  v35 += v56;
  v53 = (v50[0] + 31) >> 5;
  v9 = (v50[0] - 1) - fn_3c9eec96f3_3(v50[0] & 31);
  v51 = fn_3c9eec96f3_2(v50[1]);
  {
    unsigned int v41 = ((unsigned int) v46) ^ 0xa3c2db54u;
    v41 = v41 & (((unsigned int) ((unsigned long) v35)) ^ 0x639a9ddfu);
    v41 = (v41 << 12) | (v41 >> 20);
    v41 = (v41 > ((unsigned int) v26)) ? (v41 - ((unsigned int) v26)) : (((unsigned int) v26) - v41);
    v41 += ((const unsigned char *) v35)[3];
    v41 = (v41 > ((unsigned int) v3)) ? (v41 - ((unsigned int) v3)) : (((unsigned int) v3) - v41);
    v41 = (v41 < ((unsigned int) v26)) ? (v41 - ((unsigned int) v26)) : (((unsigned int) v26) ^ v41);
    v4 = v4 - ((unsigned long) v41);
  }
  for (; (v26--) > 0;)
  {
    uint32_t *v0;
    uint32_t *v36;
    uint32_t v14;
    uint32_t v15;
    size_t v37;
    v0 = v35;
    v0[0] = v50[0];
    v0[v53] = 0;
    {
      {
        unsigned long v40 = ((unsigned long) ((unsigned long) v33)) + 0x13390a9a92f36a88ul;
        v40 = v40 * 0x5a247a679db20231ul;
        v40 ^= v40 << 43;
        v40 = (v40 << 1) | (v40 >> 63);
        v40 = (v40 < ((unsigned long) v46)) ? (v40 - ((unsigned long) v46)) : (((unsigned long) v46) - v40);
        if (v40 & (((unsigned long) 1) << 18))
          v40 = v40 * 0x9a9855ff103cb5cful;
        else
          v40 = v40 ^ 0xea877e5c494704daul;
        v40 = (v40 << 22) | (v40 >> 42);
        v40 = (v40 < ((unsigned long) ((unsigned long) v35))) ? (v40 - ((unsigned long) ((unsigned long) v35))) : (((unsigned long) ((unsigned long) v35)) - v40);
        v40 = (v40 > ((unsigned long) ((unsigned long) v50))) ? (v40 - ((unsigned long) ((unsigned long) v50))) : (((unsigned long) ((unsigned long) v50)) ^ v40);
        v3 = v3 + ((unsigned long) v40);
      }
      {
        const t1 **v34 = (const t1 **) v33;
        uint32_t *v52 = (uint32_t *) v0;
        uint32_t v16 = (uint32_t) v9;
        {
          unsigned int v48;
          size_t v21;
          unsigned int v23;
          v21 = (v16 + 31) >> 5;
          (*v34)->f3(v34, v52 + 1, v21 * (sizeof(uint32_t)));
          for (v48 = 1; v48 < v21; v48++)
          {
            v52[v48] &= 0x7FFFFFFF;
          }

          v23 = v16 & 31;
          if (!(v23 == 0))
          {
            v52[v21] &= 0x7FFFFFFF >> (31 - v23);
          }
          else
          {
            v52[v21] &= 0x7FFFFFFF;
          }
        }
        L0:
        ;

      }
    }
    v36 = (v35 + 1) + v53;
    v37 = (v46 - 1) - v53;
    if ((v37 & 1) != 0)
    {
      v36++;
      v37--;
    }
    v25(v0, v54, v55, v50, v51, v36, v37);
    v14 = v0[1] ^ 1;
    v15 = v0[1] ^ (v50[1] - 1);
    for (v47 = 2; v47 <= v53; v47++)
    {
      v14 |= v0[v47];
      v15 |= v0[v47] ^ v50[v47];
    }

    {
      unsigned int v45 = ((unsigned int) ((unsigned long) v33)) - 0xa774cfdau;
      v45 = v45 ^ (((unsigned int) ((unsigned long) v33)) + 0x4c256f28u);
      v45 = (v45 << 26) | (v45 >> 6);
      v45 = (v45 << 7) | (v45 >> 25);
      if (v45 & (((unsigned int) 1) << 13))
        v45 = v45 * 0xdce205du;
      else
        v45 = v45 ^ 0x4298b004u;
      v45 = (v45 < ((unsigned int) v6)) ? (v45 - ((unsigned int) v6)) : (((unsigned int) v6) ^ v45);
      v45 = v45 - (((unsigned int) ((unsigned long) v33)) ^ 0x1d09e2b5u);
      v45 = v45 ^ (((unsigned int) v2) + 0x58067ccbu);
      v45 = v45 & (((unsigned int) ((unsigned long) v35)) + 0xf771ad70u);
      for (unsigned int v19 = 0; v19 < 2u; v19++)
        v45 = (v45 * 0xd5d95d9u) + (v45 >> 26);

      v8 = v8 - ((unsigned long) v45);
    }
    if ((fn_3c9eec96f3_3(v14) | fn_3c9eec96f3_3(v15)) == 0)
    {
      return ((((((((0 + ((uint32_t) v32)) ^ ((uint32_t) v1)) ^ ((uint32_t) v2)) - ((uint32_t) v3)) + ((uint32_t) v4)) ^ ((uint32_t) v5)) ^ ((uint32_t) v6)) ^ ((uint32_t) v7)) + ((uint32_t) v8);
    }
  }

  return ((((((((1 + ((uint32_t) v32)) ^ ((uint32_t) v1)) ^ ((uint32_t) v2)) - ((uint32_t) v3)) + ((uint32_t) v4)) ^ ((uint32_t) v5)) ^ ((uint32_t) v6)) ^ ((uint32_t) v7)) + ((uint32_t) v8);
}

