#include "context.h"
static void fn_f22a6ac7e5_5(double ***v0, volatile double ***v1)
{
  *(*(*v1)) = *(*(*v0));
}

static void fn_f22a6ac7e5_6(double *v5, volatile double *v6)
{
  unsigned long v0 = 44588;
  {
    {
      double **v3 = (double **) (&v5);
      volatile double **v4 = (volatile double **) (&v6);
      {
        fn_f22a6ac7e5_5(&v3, &v4);
      }
      L0:
      ;

    }
  }
  {
    unsigned int v7 = ((unsigned int) ((unsigned long) v6)) + 0xf0af10b8u;
    v7 ^= v7 >> 10;
    v7 = (v7 < ((unsigned int) ((unsigned long) v5))) ? (v7 - ((unsigned int) ((unsigned long) v5))) : (((unsigned int) ((unsigned long) v5)) ^ v7);
    v7 ^= v7 << 20;
    for (unsigned int v1 = 0; v1 < 7u; v1++)
      v7 = (v7 * 0x4904034du) + (v7 >> 5);

    v7 ^= v7 >> 14;
    v7 = v7 * 0x40e11499u;
    for (unsigned int v2 = 0; v2 < 3u; v2++)
      v7 = (v7 * 0xe7a7d35u) + (v7 >> 2);

    v7 = (v7 < ((unsigned int) ((unsigned long) v6))) ? (v7 - ((unsigned int) ((unsigned long) v6))) : (((unsigned int) ((unsigned long) v6)) - v7);
    v0 = v0 + ((unsigned long) v7);
  }
  if ((v0 & 0xff) == 110)
  {
    return;
  }
}

inline static void fn_f22a6ac7e5_7(double v0)
{
  volatile double v1;
  fn_f22a6ac7e5_6(&v0, &v1);
}

__attribute__((noinline)) static void fn_f22a6ac7e5_8(long double *v1, volatile long double *v2)
{
  unsigned long v0 = 23837;
  *v2 = *v1;
  {
    unsigned int v3 = ((unsigned int) ((unsigned long) v2)) + 0x5d267d51u;
    if (v3 & (((unsigned int) 1) << 2))
      v3 = v3 * 0x62bff69du;
    else
      v3 = v3 ^ 0x1a0a8f61u;
    v3 = (v3 << 21) | (v3 >> 11);
    v3 ^= v3 << 29;
    v3 += ((const unsigned char *) v2)[3];
    v0 = v0 - ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 132)
  {
    return;
  }
}

inline static void fn_f22a6ac7e5_9(long double v0)
{
  volatile long double v1;
  fn_f22a6ac7e5_8(&v0, &v1);
}

static const double_t d_f22a6ac7e5_1 = 91 / 0x1.d8c3fcc60e179p-53;
void fn_f22a6ac7e5(t2 v8, const t2 v9, long v6)
{
  unsigned long v5 = 39454;
  unsigned long v4 = 34667;
  unsigned long v3 = 10723;
  unsigned long v2 = 993;
  unsigned long v1 = 53895;
  unsigned long v0 = 49774;
  {
    unsigned int v19 = ((unsigned int) ((unsigned long) v9)) ^ 0x94579c22u;
    v19 ^= v19 >> 13;
    v19 = (v19 > ((unsigned int) ((unsigned long) v9))) ? (v19 - ((unsigned int) ((unsigned long) v9))) : (((unsigned int) ((unsigned long) v9)) - v19);
    v19 ^= v19 << 31;
    for (unsigned int v12 = 0; v12 < 7u; v12++)
      v19 = (v19 * 0xdafdae87u) + (v19 >> 22);

    if (v19 & (((unsigned int) 1) << 26))
      v19 = v19 * 0xe9a557du;
    else
      v19 = v19 ^ 0xcc95cf6cu;
    v19 = (v19 < ((unsigned int) v0)) ? (v19 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v19);
    v19 = (v19 > ((unsigned int) ((unsigned long) v9))) ? (v19 - ((unsigned int) ((unsigned long) v9))) : (((unsigned int) ((unsigned long) v9)) - v19);
    v19 ^= v19 >> 28;
    v19 ^= v19 >> 28;
    v3 = v3 ^ ((unsigned long) v19);
  }
  if ((v3 & 0xff) == 11)
  {
    return;
  }
  double v15 = 0;
  t1 v14 = -v6;
  {
    unsigned long v16 = ((unsigned long) ((unsigned long) v9)) + 0x6997082f2442897aul;
    for (unsigned int v11 = 0; v11 < 2u; v11++)
      v16 = (v16 * 0x61b59252c76840f5ul) + (v16 >> 60);

    v16 = v16 * 0x14b9872c4e25bac9ul;
    v16 = (v16 < ((unsigned long) ((unsigned long) v8))) ? (v16 - ((unsigned long) ((unsigned long) v8))) : (((unsigned long) ((unsigned long) v8)) ^ v16);
    if (v16 & (((unsigned long) 1) << 10))
      v16 = v16 * 0xce964fd1739af2b3ul;
    else
      v16 = v16 ^ 0x290b95218b987990ul;
    v16 = (v16 << 57) | (v16 >> 7);
    v16 = (v16 < ((unsigned long) ((unsigned long) v9))) ? (v16 - ((unsigned long) ((unsigned long) v9))) : (((unsigned long) ((unsigned long) v9)) - v16);
    v16 = (v16 << 13) | (v16 >> 51);
    v0 = v0 + ((unsigned long) v16);
  }
  if ((v0 & 0xff) == 137)
  {
    return;
  }
  {
    unsigned long v21 = ((unsigned long) ((unsigned long) v9)) ^ 0x44c39786a3537638ul;
    v21 = v21 + (((unsigned long) v3) + 0xb179fe4e624368ddul);
    v21 += ((const unsigned char *) v8)[12];
    v21 = v21 + (((unsigned long) v6) ^ 0xb2f7bb9e8aedb168ul);
    v21 = (v21 > ((unsigned long) v0)) ? (v21 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v21);
    if (v21 & (((unsigned long) 1) << 40))
      v21 = v21 * 0x42444090b864ca05ul;
    else
      v21 = v21 ^ 0xd7ff2ca11611e378ul;
    v21 = v21 * 0x37329a2a220abee7ul;
    v21 = v21 ^ (((unsigned long) ((unsigned long) v9)) + 0xfb30052c87a2d11bul);
    v21 ^= v21 << 62;
    v21 = (v21 < ((unsigned long) v4)) ? (v21 - ((unsigned long) v4)) : (((unsigned long) v4) - v21);
    v21 = v21 + (((unsigned long) v2) ^ 0xfcea08a7b5f430d0ul);
    v5 = v5 - ((unsigned long) v21);
  }
  if ((v5 & 0xff) == 221)
  {
    return;
  }
  {
    double v25 = (double) v6;
    {
      union 
      {
        double f0;
        uint64_t f1;
      } v22 = {v25};
      int v7 = (v22.f1 >> 52) & 0x7ff;
      double_t v27;
      if ((v7 >= (0x3ff + 52)) || (v25 == 0))
      {
        v15 = (double) v25;
        goto L1;
      }
      if (v22.f1 >> 63)
        v27 = ((v25 - d_f22a6ac7e5_1) + d_f22a6ac7e5_1) - v25;
      else
        v27 = ((v25 + d_f22a6ac7e5_1) - d_f22a6ac7e5_1) - v25;
      if (v7 <= (0x3ff - 1))
      {
        do
        {
          if ((sizeof(v27)) == (sizeof(float)))
          {
            {
              {
                float v24 = (float) v27;
                {
                  volatile float v26;
                  v26 = v24;
                }
                L0:
                ;

              }
            }
          }
          else
            if ((sizeof(v27)) == (sizeof(double)))
          {
            fn_f22a6ac7e5_7(v27);
          }
          else
          {
            fn_f22a6ac7e5_9(v27);
          }
        }
        while (0);
        {
          v15 = (double) ((v22.f1 >> 63) ? (-0.0) : (1));
          goto L1;
        }
      }
      if (v27 < 0)
      {
        v15 = (double) ((v25 + v27) + 1);
        goto L1;
        {
          unsigned long v17 = ((unsigned long) v6) ^ 0x3d314c91be47f70ul;
          v17 = (v17 << 47) | (v17 >> 17);
          v17 = (v17 < ((unsigned long) v0)) ? (v17 - ((unsigned long) v0)) : (((unsigned long) v0) - v17);
          if (v17 & (((unsigned long) 1) << 16))
            v17 = v17 * 0x4565844be58721e5ul;
          else
            v17 = v17 ^ 0x67f198349d4a56caul;
          if (v17 & (((unsigned long) 1) << 45))
            v17 = v17 * 0xfa4d0f592bfb006ful;
          else
            v17 = v17 ^ 0xad82b3d10e655a87ul;
          v17 = v17 + (((unsigned long) ((unsigned long) v9)) + 0x22e36358f919ae8ful);
          v17 = (v17 < ((unsigned long) ((unsigned long) v9))) ? (v17 - ((unsigned long) ((unsigned long) v9))) : (((unsigned long) ((unsigned long) v9)) ^ v17);
          v17 = v17 ^ (((unsigned long) ((unsigned long) v8)) ^ 0xcea5eabcad1bd16ul);
          v17 = (v17 < ((unsigned long) v6)) ? (v17 - ((unsigned long) v6)) : (((unsigned long) v6) ^ v17);
          v1 = v1 - ((unsigned long) v17);
        }
        if ((v1 & 0xff) == 21)
        {
          return;
        }
      }
      {
        v15 = (double) (v25 + v27);
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v15 > 5)
  {
    return;
    {
      unsigned int v18 = ((unsigned int) v6) - 0xb2032787u;
      v18 += ((const unsigned char *) v9)[9];
      v18 = v18 ^ (((unsigned int) v0) + 0xeafde71fu);
      v18 = v18 - (((unsigned int) ((unsigned long) v9)) ^ 0xee8dc37eu);
      v18 = v18 * 0x92f6ef85u;
      v18 += ((const unsigned char *) v9)[10];
      v2 = v2 ^ ((unsigned long) v18);
    }
    if ((v2 & 0xff) == 97)
    {
      return;
    }
  }
  {
    unsigned long v20 = ((unsigned long) v1) ^ 0x763991dbf655b4f9ul;
    if (v20 & (((unsigned long) 1) << 35))
      v20 = v20 * 0xd77ce6facbdf074dul;
    else
      v20 = v20 ^ 0xd2914fc429eb835ul;
    for (unsigned int v13 = 0; v13 < 3u; v13++)
      v20 = (v20 * 0x4d23c9c22c408441ul) + (v20 >> 21);

    v20 = (v20 < ((unsigned long) ((unsigned long) v9))) ? (v20 - ((unsigned long) ((unsigned long) v9))) : (((unsigned long) ((unsigned long) v9)) ^ v20);
    if (v20 & (((unsigned long) 1) << 47))
      v20 = v20 * 0x48c2b4bcf4680d8ful;
    else
      v20 = v20 ^ 0xa3d207f7364e5233ul;
    v20 = (v20 << 55) | (v20 >> 9);
    v20 = v20 ^ (((unsigned long) v3) ^ 0x57fedcd12a7929caul);
    v20 = (v20 > ((unsigned long) v3)) ? (v20 - ((unsigned long) v3)) : (((unsigned long) v3) - v20);
    v20 = (v20 < ((unsigned long) ((unsigned long) v8))) ? (v20 - ((unsigned long) ((unsigned long) v8))) : (((unsigned long) ((unsigned long) v8)) ^ v20);
    v4 = v4 - ((unsigned long) v20);
  }
  if ((v4 & 0xff) == 162)
  {
    return;
  }
  {
    size_t v10 = 0;
    while (v10 < 17)
    {
      t1 v23 = (v8[v10] ^ v9[v10]) ^ v14;
      v8[v10] = v8[v10] | v23;
      v10++;
    }

  }
}

