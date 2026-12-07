#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
void fn_28e3eb26d4_2(uint16_t *, const uint16_t *, const uint16_t *, const uint16_t *, uint16_t);
static const uint16_t d_28e3eb26d4_1[] = {0x98ea, 0x464b, 0x3dc6, 0x9d4, 0x29d, 0xbe2d, 0xdc4f, 0xb983, 0xdc3, 0x8b52, 0x1845, 0x7409, 0xf76e, 0xf18d, 0x4ce0, 0xefad, 0xe59e, 0x3e8c};
float fn_28e3eb26d4_3(float);
__attribute__((noinline)) static void fn_28e3eb26d4_1(long long *v0, float *v1)
{
  *v0 = (long long) fn_28e3eb26d4_3(*v1);
}

void fn_28e3eb26d4(uint16_t *v6, const uint16_t *v0, const uint16_t *v5)
{
  unsigned long v4 = 47326;
  unsigned long v3 = 58695;
  unsigned long v2 = 32688;
  unsigned long v1 = 39116;
  long long v12 = 0;
  uint16_t v13[18];
  {
    {
      unsigned int v16 = ((unsigned int) ((unsigned long) v6)) ^ 0x6ddb26a9u;
      v16 = (v16 > ((unsigned int) v2)) ? (v16 - ((unsigned int) v2)) : (((unsigned int) v2) - v16);
      v16 = v16 - (((unsigned int) ((unsigned long) v6)) + 0x91bc5e6eu);
      for (unsigned int v8 = 0; v8 < 2u; v8++)
        v16 = (v16 * 0xf398c0f9u) + (v16 >> 17);

      v16 ^= v16 << 29;
      v3 = v3 - ((unsigned long) v16);
    }
    if ((v3 & 0xff) == 4)
    {
      return;
    }
    {
      const uint16_t **v9 = (const uint16_t **) (&v0);
      const uint16_t **v10 = (const uint16_t **) (&v5);
      uint16_t *v11 = (uint16_t *) v13;
      {
        fn_28e3eb26d4_2(v11, *v9, *v10, d_28e3eb26d4_1, 0x4A1B);
      }
      L0:
      ;

    }
  }
  {
    float v18 = 39;
    {
      {
        fn_28e3eb26d4_1(&v12, &v18);
        {
          unsigned int v14 = ((unsigned int) ((unsigned long) v5)) - 0x5301fedcu;
          v14 = v14 | (((unsigned int) ((unsigned long) v5)) ^ 0x98c715a7u);
          v14 = v14 * 0xc98bbabu;
          if (v14 & (((unsigned int) 1) << 25))
            v14 = v14 * 0xcadaa97du;
          else
            v14 = v14 ^ 0x573eda24u;
          v14 = (v14 > ((unsigned int) ((unsigned long) v5))) ? (v14 - ((unsigned int) ((unsigned long) v5))) : (((unsigned int) ((unsigned long) v5)) - v14);
          v14 = v14 & (((unsigned int) ((unsigned long) v6)) ^ 0x4fc10d17u);
          {
            unsigned int v17 = ((unsigned int) ((unsigned long) v6)) ^ 0x3fa95aa3u;
            if (v17 & (((unsigned int) 1) << 25))
              v17 = v17 * 0x9116003fu;
            else
              v17 = v17 ^ 0xbc159b69u;
            if (v17 & (((unsigned int) 1) << 4))
              v17 = v17 * 0x57643735u;
            else
              v17 = v17 ^ 0x73e68f1eu;
            v17 = (v17 << 10) | (v17 >> 22);
            v17 = (v17 << 23) | (v17 >> 9);
            v17 = v17 + (((unsigned int) ((unsigned long) v5)) ^ 0x66dd1627u);
            v17 = (v17 << 12) | (v17 >> 20);
            v17 += ((const unsigned char *) v5)[15];
            v17 = (v17 << 31) | (v17 >> 1);
            v17 = v17 * 0x6d8cfb05u;
            v4 = v4 - ((unsigned long) v17);
          }
          if ((v4 & 0xff) == 80)
          {
            return;
          }
          v14 ^= v14 << 10;
          if (v14 & (((unsigned int) 1) << 29))
            v14 = v14 * 0xa8b41871u;
          else
            v14 = v14 ^ 0xe710ae2eu;
          v14 = v14 & (((unsigned int) ((unsigned long) v6)) ^ 0xd2b515cau);
          v1 = v1 ^ ((unsigned long) v14);
        }
        if ((v1 & 0xff) == 90)
        {
          return;
        }
        goto L1;
      }
    }
    L1:
    ;

  }
  if (6 <= v12)
  {
    return;
  }
  memcpy(v6, v13, sizeof(v13));
  {
    unsigned long v15 = ((unsigned long) ((unsigned long) v6)) ^ 0x78a54df19e27fa81ul;
    v15 = v15 * 0x296a5ac4eda22e51ul;
    v15 ^= v15 << 25;
    v15 = v15 + (((unsigned long) v1) ^ 0x9894baab4424dc35ul);
    for (unsigned int v7 = 0; v7 < 7u; v7++)
      v15 = (v15 * 0x9ed038691e79a237ul) + (v15 >> 36);

    v15 = (v15 > ((unsigned long) ((unsigned long) v6))) ? (v15 - ((unsigned long) ((unsigned long) v6))) : (((unsigned long) ((unsigned long) v6)) ^ v15);
    v2 = v2 - ((unsigned long) v15);
  }
  if ((v2 & 0xff) == 193)
  {
    return;
  }
}

