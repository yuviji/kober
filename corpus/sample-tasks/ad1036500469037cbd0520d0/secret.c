#include "context.h"
void free(void *);
inline static uint32_t fn_0183d4145a_1(uint32_t v1, uint32_t v3, uint32_t v4)
{
  unsigned long v0 = 42901;
  {
    unsigned int v2 = ((unsigned int) v1) + 0x81dc6167u;
    v2 ^= v2 >> 26;
    v2 = (v2 > ((unsigned int) v4)) ? (v2 - ((unsigned int) v4)) : (((unsigned int) v4) - v2);
    v2 = v2 * 0xd76dcd05u;
    if (v2 & (((unsigned int) 1) << 15))
      v2 = v2 * 0x615e3923u;
    else
      v2 = v2 ^ 0xeb2fea84u;
    v2 = v2 | (((unsigned int) v1) ^ 0xc507ca0au);
    v2 = v2 * 0x18394e77u;
    v2 = v2 - (((unsigned int) v1) + 0x5c03884du);
    v0 = v0 - ((unsigned long) v2);
  }
  if ((v0 & 0xff) == 130)
  {
    return (uint32_t) v0;
  }
  return v4 ^ ((-v1) & (v3 ^ v4));
}

void fn_0183d4145a(t1 v19)
{
  unsigned long v7 = 31549;
  unsigned long v6 = 6357;
  unsigned long v5 = 4493;
  unsigned long v4 = 20615;
  unsigned long v3 = 11270;
  unsigned long v2 = 45080;
  unsigned long v1 = 21282;
  {
    unsigned long v29 = ((unsigned long) ((unsigned long) v19)) ^ 0xb219c79c2b1344dful;
    v29 += ((const unsigned char *) v19)[12];
    v29 ^= v29 << 35;
    v29 = v29 * 0x96c5efbfc7b84511ul;
    v29 ^= v29 >> 55;
    v29 ^= v29 >> 22;
    v29 = (v29 << 37) | (v29 >> 27);
    v29 += ((const unsigned char *) v19)[11];
    for (unsigned int v16 = 0; v16 < 3u; v16++)
      v29 = (v29 * 0x3f40aebad53e9ee1ul) + (v29 >> 33);

    if (v29 & (((unsigned long) 1) << 54))
      v29 = v29 * 0xee9289b0f3ed91d3ul;
    else
      v29 = v29 ^ 0x6f3b2c3100bfbdd2ul;
    v5 = v5 + ((unsigned long) v29);
  }
  if ((v5 & 0xff) == 225)
  {
    return;
  }
  {
    unsigned int v31 = ((unsigned int) v6) ^ 0x405a4f87u;
    if (v31 & (((unsigned int) 1) << 12))
      v31 = v31 * 0x88326315u;
    else
      v31 = v31 ^ 0x3d9c5c44u;
    v31 = v31 & (((unsigned int) v1) + 0x15f90a96u);
    v31 = v31 + (((unsigned int) v3) + 0xceb07f06u);
    v31 = (v31 > ((unsigned int) v2)) ? (v31 - ((unsigned int) v2)) : (((unsigned int) v2) - v31);
    if (v31 & (((unsigned int) 1) << 19))
      v31 = v31 * 0xff151df7u;
    else
      v31 = v31 ^ 0x4b858999u;
    if (v31 & (((unsigned int) 1) << 26))
      v31 = v31 * 0x1746f2a9u;
    else
      v31 = v31 ^ 0x95a9aa8du;
    if (v31 & (((unsigned int) 1) << 2))
      v31 = v31 * 0x8a52a157u;
    else
      v31 = v31 ^ 0xf76ef3c7u;
    v31 ^= v31 >> 12;
    v31 = v31 - (((unsigned int) v3) ^ 0x2a3e5ef1u);
    v7 = v7 - ((unsigned long) v31);
  }
  if ((v7 & 0xff) == 154)
  {
    return;
  }
  uint32_t v24 = 0;
  {
    uint16_t *v0 = (uint16_t *) v19;
    const uint16_t *v9 = (const uint16_t *) v19;
    uint32_t v12 = 27;
    {
      uint32_t v11;
      size_t v35;
      unsigned int v18;
      v11 = 0;
      v18 = (v0[0] + 31) >> 4;
      for (v35 = 1; v35 < v18; v35++)
      {
        uint32_t v8;
        uint32_t v10;
        uint32_t v20;
        v8 = v0[v35];
        v10 = v9[v35];
        {
          unsigned int v30 = ((unsigned int) v4) + 0x37b06d00u;
          v30 = (v30 > ((unsigned int) v3)) ? (v30 - ((unsigned int) v3)) : (((unsigned int) v3) - v30);
          v30 = v30 + (((unsigned int) v4) + 0x2762a8c9u);
          v30 = v30 * 0xb28c4c97u;
          v30 = v30 * 0x9b59212bu;
          v30 ^= v30 << 28;
          v30 = v30 | (((unsigned int) v3) ^ 0xf53cb36eu);
          v30 = v30 * 0x879bbb1bu;
          v30 = (v30 << 21) | (v30 >> 11);
          v6 = v6 - ((unsigned long) v30);
        }
        if ((v6 & 0xff) == 103)
        {
          return;
        }
        long v34 = v8 - v10;
        v20 = v34 - v11;
        unsigned int v33 = v20 >> 31;
        v11 = v33;
        v0[v35] = fn_0183d4145a_1(v12, v20 & 0x7FFF, v8);
      }

      {
        v24 = (uint32_t) v11;
        goto L2;
      }
    }
    L2:
    ;

  }
  if (v24 > 4)
  {
    return;
  }
  {
    unsigned long v26 = ((unsigned long) ((unsigned long) v19)) - 0xd7ffd42e5ade7241ul;
    v26 = v26 | (((unsigned long) ((unsigned long) v19)) + 0xfb003426a6e1ae34ul);
    for (unsigned int v13 = 0; v13 < 6u; v13++)
      v26 = (v26 * 0xd6557a480f6d4e7bul) + (v26 >> 15);

    v26 = (v26 << 39) | (v26 >> 25);
    v26 = v26 * 0xd27e64781ac71b19ul;
    for (unsigned int v14 = 0; v14 < 7u; v14++)
      v26 = (v26 * 0x81a771d68f68b045ul) + (v26 >> 61);

    v26 = (v26 < ((unsigned long) v1)) ? (v26 - ((unsigned long) v1)) : (((unsigned long) v1) - v26);
    v2 = v2 + ((unsigned long) v26);
  }
  if ((v2 & 0xff) == 80)
  {
    return;
  }
  t2 *v32;
  t2 *v17 = v19->f2;
  if (v17 != ((void *) 0))
  {
    {
      while (1)
      {
        {
          unsigned int v25 = ((unsigned int) ((unsigned long) v19)) - 0xcb68bd34u;
          v25 ^= v25 >> 1;
          v25 ^= v25 << 7;
          v25 ^= v25 << 7;
          v25 = (v25 > ((unsigned int) ((unsigned long) v19))) ? (v25 - ((unsigned int) ((unsigned long) v19))) : (((unsigned int) ((unsigned long) v19)) - v25);
          v25 = v25 - (((unsigned int) ((unsigned long) v19)) + 0xb5f6b947u);
          v25 = (v25 > ((unsigned int) ((unsigned long) v19))) ? (v25 - ((unsigned int) ((unsigned long) v19))) : (((unsigned int) ((unsigned long) v19)) - v25);
          if (v25 & (((unsigned int) 1) << 21))
            v25 = v25 * 0x7ada1ae9u;
          else
            v25 = v25 ^ 0x3c04ea55u;
          v25 = (v25 << 19) | (v25 >> 13);
          v25 = (v25 > ((unsigned int) ((unsigned long) v19))) ? (v25 - ((unsigned int) ((unsigned long) v19))) : (((unsigned int) ((unsigned long) v19)) - v25);
          v25 = (v25 << 13) | (v25 >> 19);
          v1 = v1 ^ ((unsigned long) v25);
        }
        if ((v1 & 0xff) == 244)
        {
          return;
        }
        free(v17->f3);
        {
          {
            t2 **v21 = (t2 **) (&v17);
            t2 **v23 = (t2 **) (&v32);
            {
              *v23 = (*v21)->f7;
              {
                {
                  t2 ***v22 = (t2 ***) (&v21);
                  {
                    {
                      unsigned int v27 = ((unsigned int) ((unsigned long) v19)) ^ 0x66661e17u;
                      v27 = (v27 << 4) | (v27 >> 28);
                      if (v27 & (((unsigned int) 1) << 14))
                        v27 = v27 * 0x5f3aad43u;
                      else
                        v27 = v27 ^ 0xdbedd25eu;
                      v27 = (v27 << 16) | (v27 >> 16);
                      v27 = v27 * 0xf7525ac1u;
                      for (unsigned int v15 = 0; v15 < 2u; v15++)
                        v27 = (v27 * 0x3e19eeb1u) + (v27 >> 20);

                      if (v27 & (((unsigned int) 1) << 14))
                        v27 = v27 * 0x227a0103u;
                      else
                        v27 = v27 ^ 0xa5fbc025u;
                      v27 = v27 * 0xb497c615u;
                      if (v27 & (((unsigned int) 1) << 6))
                        v27 = v27 * 0x1a37d847u;
                      else
                        v27 = v27 ^ 0xb8ac128cu;
                      v27 ^= v27 << 5;
                      v3 = v3 - ((unsigned long) v27);
                    }
                    if ((v3 & 0xff) == 221)
                    {
                      return;
                    }
                    free(*(*v22));
                  }
                  L1:
                  ;

                }
              }
              *v21 = *v23;
            }
            L0:
            ;

          }
        }
        if (!(v17 != ((void *) 0)))
        {
          break;
        }
      }

    }
  }
  free(v19);
  {
    unsigned long v28 = ((unsigned long) v1) + 0xf2bb047f85008e68ul;
    v28 += ((const unsigned char *) v19)[15];
    v28 = (v28 < ((unsigned long) v3)) ? (v28 - ((unsigned long) v3)) : (((unsigned long) v3) - v28);
    v28 ^= v28 >> 50;
    if (v28 & (((unsigned long) 1) << 23))
      v28 = v28 * 0xf8365116123436d5ul;
    else
      v28 = v28 ^ 0x13270637c74689b5ul;
    v28 = (v28 < ((unsigned long) ((unsigned long) v19))) ? (v28 - ((unsigned long) ((unsigned long) v19))) : (((unsigned long) ((unsigned long) v19)) ^ v28);
    v28 ^= v28 >> 48;
    v4 = v4 ^ ((unsigned long) v28);
  }
  if ((v4 & 0xff) == 162)
  {
    return;
  }
}

