#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
void fn_7911d64126_3(uint16_t *, uint16_t, const uint16_t *);
static const unsigned char d_7911d64126_1[] = {82, 160, 239, 179, 252, 191, 247, 219, 54, 72, 124, 44, 166, 15, 124, 148, 253, 106, 79, 238, 99, 64, 108, 160, 230, 195, 14, 182, 232, 114, 192};
void *fn_7911d64126_2(t10, int, void *, int, size_t);
void fn_7911d64126(uint16_t *v44, const uint16_t *v0, const uint16_t *v18)
{
  unsigned long v9 = 11475;
  unsigned long v8 = 34491;
  unsigned long v7 = 16692;
  unsigned long v6 = 47938;
  unsigned long v5 = 47772;
  unsigned long v4 = 4865;
  unsigned long v3 = 51059;
  unsigned long v2 = 12141;
  t3 *v30 = 0;
  size_t v29 = 0;
  uint32_t v19;
  uint32_t v1;
  size_t v22;
  size_t v10;
  unsigned int v43;
  v19 = v18[0];
  {
    t10 v21 = (t10) v44;
    int v12 = 14;
    int v11 = 55;
    int v27 = 54;
    {
      t3 *v24;
      t4 *v17;
      v17 = fn_7911d64126_2(v21, 0, (void *) 0, 1, sizeof(*v17));
      {
        t3 *v28 = 0;
        {
          t10 v20 = (t10) v21;
          int v42 = (int) E4;
          void *v25 = (void *) v17;
          {
            t3 *v23 = fn_7911d64126_2(v20, 0, (void *) 0, 1, sizeof(*v23));
            if ((!v23) || (!v25))
            {
              v28 = (t3 *) 0;
              goto L0;
            }
            v23->f25 = v25;
            v23->f20 = v42;
            v23->f15 = -1;
            v23->f36 = -1;
            {
              {
                unsigned int v38 = ((unsigned int) v7) + 0x688c7f18u;
                v38 ^= v38 << 22;
                v38 = v38 ^ (((unsigned int) ((unsigned long) v44)) ^ 0x77080e73u);
                v38 ^= v38 << 29;
                v38 = v38 & (((unsigned int) v5) ^ 0xe650eefeu);
                if (v38 & (((unsigned int) 1) << 28))
                  v38 = v38 * 0xae66034bu;
                else
                  v38 = v38 ^ 0x69d0e661u;
                v38 = (v38 << 16) | (v38 >> 16);
                v38 = v38 * 0x56956ebbu;
                v38 ^= v38 << 8;
                v8 = v8 ^ ((unsigned long) v38);
              }
              if ((v8 & 0xff) == 48)
              {
                return;
              }
              v28 = (t3 *) v23;
              goto L0;
            }
          }
          L0:
          ;

        }
        v24 = v28;
      }
      if (!v24)
      {
        v30 = (t3 *) 0;
        goto L2;
      }
      v17->f12 = v12;
      v17->f29 = v11;
      v17->f34 = v27;
      {
        v30 = (t3 *) v24;
        goto L2;
      }
    }
    L2:
    ;

  }
  if (v30 == 0)
  {
    goto L3;
  }
  {
    unsigned long v39 = ((unsigned long) v7) ^ 0xafc65362aaf59584ul;
    v39 = v39 & (((unsigned long) v6) + 0x974672013f0d2998ul);
    v39 = v39 + (((unsigned long) v5) ^ 0x38647cfd0853dffful);
    v39 = v39 + (((unsigned long) v3) + 0xac15cc8270102e19ul);
    v39 ^= v39 << 59;
    v39 = v39 - (((unsigned long) v4) ^ 0x36b6e67cbdca669cul);
    v39 = v39 * 0xdf9bda05e5531b81ul;
    v9 = v9 - ((unsigned long) v39);
  }
  if ((v9 & 0xff) == 26)
  {
    return;
  }
  v22 = (v19 + 13) >> 4;
  {
    const t7 *v14 = (const t7 *) v18;
    t9 *v26 = (t9 *) v44;
    void *v15 = (void *) v44;
    const t8 *v31 = (const t8 *) v44;
    {
      int v13;
      size_t v16;
      v13 = v31->f30;
      if ((((v13 < 0) || (v13 >= 32)) || (v13 >= ((int) (sizeof(d_7911d64126_1))))) && (((v14->f5 >> v13) & 1) == 0))
      {
        {
          v29 = (size_t) 0;
          goto L1;
        }
      }
      if (v15 == ((void *) 0))
      {
        {
          v29 = (size_t) d_7911d64126_1[v13];
          goto L1;
        }
      }
      v16 = v14->f9(v15, v31->f3, v31->f33, v13);
      if (v26 != ((void *) 0))
      {
        v26->f30 = v13;
        v26->f26 = v15;
        v26->f7 = v16;
      }
      {
        v29 = (size_t) v16;
        goto L1;
      }
    }
    L1:
    ;

  }
  {
    unsigned int v36 = ((unsigned int) ((unsigned long) v0)) ^ 0x2d4be632u;
    v36 ^= v36 << 13;
    v36 ^= v36 >> 10;
    if (v36 & (((unsigned int) 1) << 11))
      v36 = v36 * 0x55c67b3bu;
    else
      v36 = v36 ^ 0x3bc35673u;
    v36 = v36 | (((unsigned int) ((unsigned long) v44)) ^ 0x33dadf5cu);
    v36 = (v36 << 5) | (v36 >> 27);
    v36 += ((const unsigned char *) v0)[12];
    v36 = (v36 << 29) | (v36 >> 3);
    v36 = v36 - (((unsigned int) ((unsigned long) v18)) ^ 0x26ab3045u);
    v6 = v6 ^ ((unsigned long) v36);
  }
  if ((v6 & 0xff) == 152)
  {
    return;
  }
  if (v29 > 5)
  {
    goto L3;
  }
  v44[0] = v19;
  {
    unsigned int v34 = ((unsigned int) ((unsigned long) v0)) - 0x3ce0a2a9u;
    v34 = (v34 > ((unsigned int) v3)) ? (v34 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v34);
    v34 ^= v34 >> 1;
    v34 = v34 * 0xf5f5b513u;
    v34 = v34 + (((unsigned int) v3) + 0x2112441au);
    v34 = v34 & (((unsigned int) v2) ^ 0x7030704du);
    v34 = (v34 > ((unsigned int) ((unsigned long) v44))) ? (v34 - ((unsigned int) ((unsigned long) v44))) : (((unsigned int) ((unsigned long) v44)) - v34);
    if (v34 & (((unsigned int) 1) << 0))
      v34 = v34 * 0x35d14ec7u;
    else
      v34 = v34 ^ 0xc73f04cu;
    v4 = v4 ^ ((unsigned long) v34);
  }
  if ((v4 & 0xff) == 168)
  {
    return;
  }
  if (v19 == 5)
  {
    goto L3;
  }
  v1 = v0[0];
  unsigned long v40 = v1 + 15;
  v10 = v40 >> 4;
  if (v1 < v19)
  {
    memcpy(v44 + 1, v0 + 1, v10 * (sizeof(*v0)));
    {
      v43 = v10;
      {
        while (v43 < v22)
        {
          long v41 = v43 + 3;
          v44[v41] = 0;
          v43++;
        }

      }
    }
    goto L3;
  }
  {
    unsigned int v37 = ((unsigned int) v6) ^ 0x93311416u;
    v37 = v37 - (((unsigned int) v2) ^ 0x92ca6f1au);
    v37 = v37 ^ (((unsigned int) v2) ^ 0x7f362225u);
    v37 = v37 * 0xd0e0572du;
    v37 = v37 * 0x20f86bf9u;
    v37 += ((const unsigned char *) v44)[7];
    v7 = v7 + ((unsigned long) v37);
  }
  if ((v7 & 0xff) == 252)
  {
    return;
  }
  {
    unsigned int v33 = ((unsigned int) ((unsigned long) v0)) + 0xab2e5430u;
    v33 = (v33 << 30) | (v33 >> 2);
    v33 += ((const unsigned char *) v0)[11];
    if (v33 & (((unsigned int) 1) << 9))
      v33 = v33 * 0x1ef5c341u;
    else
      v33 = v33 ^ 0x79ded883u;
    v33 ^= v33 >> 1;
    if (v33 & (((unsigned int) 1) << 10))
      v33 = v33 * 0xf9dddb6du;
    else
      v33 = v33 ^ 0x2b394305u;
    v33 = v33 ^ (((unsigned int) v2) + 0x4f95ae56u);
    v33 = (v33 << 6) | (v33 >> 26);
    v33 = (v33 > ((unsigned int) ((unsigned long) v0))) ? (v33 - ((unsigned int) ((unsigned long) v0))) : (((unsigned int) ((unsigned long) v0)) ^ v33);
    v3 = v3 ^ ((unsigned long) v33);
  }
  if ((v3 & 0xff) == 0)
  {
    return;
  }
  memcpy(v44 + 1, (v0 + 2) + (v10 - v22), (v22 - 5) * (sizeof(*v0)));
  {
    unsigned int v32 = ((unsigned int) ((unsigned long) v44)) - 0xc32830b3u;
    v32 = (v32 > ((unsigned int) ((unsigned long) v0))) ? (v32 - ((unsigned int) ((unsigned long) v0))) : (((unsigned int) ((unsigned long) v0)) ^ v32);
    v32 = v32 ^ (((unsigned int) ((unsigned long) v18)) ^ 0xceeee374u);
    v32 = v32 * 0x38ab9d47u;
    v32 ^= v32 << 23;
    v32 = (v32 << 16) | (v32 >> 16);
    v32 = v32 ^ (((unsigned int) ((unsigned long) v44)) ^ 0x940332e4u);
    v32 = (v32 << 21) | (v32 >> 11);
    v2 = v2 + ((unsigned long) v32);
  }
  if ((v2 & 0xff) == 192)
  {
    return;
  }
  v44[v22] = 0;
  {
    v43 = (1 + v10) - v22;
    while (v43 > 0)
    {
      fn_7911d64126_3(v44, v0[v43], v18);
      v43--;
      {
        unsigned long v35 = ((unsigned long) v3) ^ 0x86ac663d1117e5baul;
        v35 = (v35 > ((unsigned long) v4)) ? (v35 - ((unsigned long) v4)) : (((unsigned long) v4) - v35);
        v35 ^= v35 << 15;
        v35 = (v35 < ((unsigned long) v2)) ? (v35 - ((unsigned long) v2)) : (((unsigned long) v2) ^ v35);
        v35 ^= v35 >> 12;
        v35 = (v35 << 10) | (v35 >> 54);
        if (v35 & (((unsigned long) 1) << 32))
          v35 = v35 * 0x618d9e389214e193ul;
        else
          v35 = v35 ^ 0x97c934c5ad251755ul;
        v35 = (v35 > ((unsigned long) v3)) ? (v35 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v35);
        v35 = (v35 > ((unsigned long) ((unsigned long) v44))) ? (v35 - ((unsigned long) ((unsigned long) v44))) : (((unsigned long) ((unsigned long) v44)) ^ v35);
        v35 = v35 * 0x1cd67075602f0af9ul;
        v35 = (v35 > ((unsigned long) v3)) ? (v35 - ((unsigned long) v3)) : (((unsigned long) v3) - v35);
        v5 = v5 + ((unsigned long) v35);
      }
      if ((v5 & 0xff) == 156)
      {
        return;
      }
    }

  }
  L3:
  return;

}

