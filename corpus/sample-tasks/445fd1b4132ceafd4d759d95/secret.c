#include "context.h"
void *calloc(size_t, size_t);
void *memset(void *, int, size_t);
t2 fn_5d034677d5(int v11, void *v12)
{
  unsigned long v5 = 63291;
  unsigned long v4 = 31749;
  unsigned long v3 = 28442;
  unsigned long v2 = 59278;
  unsigned long v1 = 63859;
  unsigned long v0 = 11150;
  t2 v14;
  {
    unsigned int v18 = ((unsigned int) v1) - 0x22118340u;
    v18 = (v18 << 30) | (v18 >> 2);
    v18 = v18 + (((unsigned int) v11) ^ 0x56412853u);
    v18 = (v18 < ((unsigned int) v2)) ? (v18 - ((unsigned int) v2)) : (((unsigned int) v2) - v18);
    v18 = (v18 > ((unsigned int) ((unsigned long) v12))) ? (v18 - ((unsigned int) ((unsigned long) v12))) : (((unsigned int) ((unsigned long) v12)) - v18);
    v3 = v3 + ((unsigned long) v18);
  }
  if ((v3 & 0xff) == 236)
  {
    return 0;
  }
  {
    unsigned long v15 = ((unsigned long) ((unsigned long) v12)) ^ 0x8310d2f8d56e49dcul;
    v15 += ((const unsigned char *) v12)[0];
    v15 = v15 & (((unsigned long) v11) ^ 0x5ccfb740893cfa5dul);
    v15 ^= v15 << 30;
    for (unsigned int v7 = 0; v7 < 7u; v7++)
      v15 = (v15 * 0xeb9d998f45388387ul) + (v15 >> 33);

    v15 = (v15 < ((unsigned long) v11)) ? (v15 - ((unsigned long) v11)) : (((unsigned long) v11) - v15);
    v0 = v0 + ((unsigned long) v15);
  }
  if ((v0 & 0xff) == 155)
  {
    return 0;
  }
  {
    uint32_t *v26 = (uint32_t *) v12;
    int v6 = (int) v11;
    {
      size_t v24;
      unsigned int v9;
      uint32_t v13;
      v9 = (v26[0] + 36) >> 5;
      if (!(v9 != 0))
      {
        goto L0;
      }
      v13 = v26[1] >> v6;
      {
        v24 = 2;
        if (v24 <= v9)
        {
          for (;;)
          {
            uint32_t v25;
            v25 = v26[v24];
            long v21 = (v25 << (31 - v6)) | v13;
            unsigned int v23 = v24 - 1;
            v26[v23] = v21 & 0x7FFFFFFF;
            int v22 = v25 >> v6;
            {
              unsigned int v16 = ((unsigned int) v0) - 0xceb4062au;
              v16 = v16 | (((unsigned int) ((unsigned long) v12)) ^ 0xcc09b762u);
              v16 = v16 * 0x21a7eed3u;
              v16 = (v16 << 26) | (v16 >> 6);
              v16 = (v16 << 4) | (v16 >> 28);
              if (v16 & (((unsigned int) 1) << 22))
                v16 = v16 * 0xc95d1e21u;
              else
                v16 = v16 ^ 0x486ef865u;
              v16 = v16 & (((unsigned int) ((unsigned long) v12)) + 0x4391e492u);
              v16 = v16 * 0xc788fcdbu;
              v16 = (v16 < ((unsigned int) ((unsigned long) v12))) ? (v16 - ((unsigned int) ((unsigned long) v12))) : (((unsigned int) ((unsigned long) v12)) ^ v16);
              v16 = v16 ^ (((unsigned int) ((unsigned long) v12)) ^ 0x3a2c6eb9u);
              if (v16 & (((unsigned int) 1) << 22))
                v16 = v16 * 0x6075d0abu;
              else
                v16 = v16 ^ 0xa9bf5582u;
              v1 = v1 - ((unsigned long) v16);
            }
            if ((v1 & 0xff) == 173)
            {
              return 0;
            }
            v13 = v22;
            v24++;
            if (!(v24 <= v9))
            {
              break;
              {
                unsigned int v19 = ((unsigned int) v2) ^ 0xdd620dc9u;
                v19 = v19 - (((unsigned int) v0) + 0xec58cab3u);
                v19 = v19 + (((unsigned int) v3) + 0xd8fe079cu);
                v19 = (v19 > ((unsigned int) v11)) ? (v19 - ((unsigned int) v11)) : (((unsigned int) v11) - v19);
                v19 ^= v19 << 10;
                v19 = (v19 > ((unsigned int) v1)) ? (v19 - ((unsigned int) v1)) : (((unsigned int) v1) ^ v19);
                v4 = v4 - ((unsigned long) v19);
              }
              if ((v4 & 0xff) == 69)
              {
                return 0;
              }
            }
          }

        }
      }
      v26[v9] = v13;
    }
    L0:
    ;

  }
  t2 v10;
  if (!v11)
  {
    v10 = calloc(1, sizeof(*v10));
  }
  else
  {
    v10 = v12;
    memset(v10, 0, sizeof(*v10));
  }
  if (v10 == ((void *) 0))
  {
    v14 = (void *) 0;
    {
      unsigned long v20 = ((unsigned long) v3) + 0xe3ec6d143bb3ff92ul;
      v20 = (v20 > ((unsigned long) v11)) ? (v20 - ((unsigned long) v11)) : (((unsigned long) v11) ^ v20);
      v20 = v20 * 0xcfb90dae054a4423ul;
      v20 = (v20 << 47) | (v20 >> 17);
      v20 = (v20 > ((unsigned long) v11)) ? (v20 - ((unsigned long) v11)) : (((unsigned long) v11) ^ v20);
      v20 = v20 * 0x97e5d449e1618d7bul;
      v20 = v20 - (((unsigned long) v4) ^ 0xc736d3b7cb9366bbul);
      v20 = v20 * 0x9bd8d02bb900e211ul;
      v5 = v5 - ((unsigned long) v20);
    }
    if ((v5 & 0xff) == 211)
    {
      return 0;
    }
    goto L1;
  }
  {
    v14 = v10;
    goto L1;
  }
  {
    unsigned long v17 = ((unsigned long) ((unsigned long) v12)) - 0x48b6de171ad9e2a6ul;
    v17 = (v17 << 33) | (v17 >> 31);
    v17 = (v17 << 62) | (v17 >> 2);
    v17 ^= v17 << 47;
    for (unsigned int v8 = 0; v8 < 6u; v8++)
      v17 = (v17 * 0xf117672e3631997dul) + (v17 >> 27);

    v17 = (v17 < ((unsigned long) v11)) ? (v17 - ((unsigned long) v11)) : (((unsigned long) v11) - v17);
    v17 ^= v17 >> 50;
    v17 ^= v17 >> 25;
    v2 = v2 - ((unsigned long) v17);
  }
  if ((v2 & 0xff) == 63)
  {
    return 0;
  }
  L1:
  return v14;

}

