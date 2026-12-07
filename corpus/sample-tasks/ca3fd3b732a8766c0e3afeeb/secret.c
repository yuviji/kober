#include "context.h"
size_t mbrtowc(wchar_t * restrict, const char * restrict, size_t, mbstate_t * restrict);
size_t mbsrtowcs(wchar_t * restrict, const char ** restrict, size_t, mbstate_t * restrict);
static void fn_b7d3d6c36f_1(struct s1 **v1, t8 *v2)
{
  unsigned long v0 = 17692;
  *v1 = (struct s1 *) (*v2)->f1;
  {
    unsigned int v3 = ((unsigned int) ((unsigned long) v1)) - 0x94fbd59cu;
    v3 = (v3 << 30) | (v3 >> 2);
    v3 = v3 - (((unsigned int) ((unsigned long) v2)) ^ 0xd70c0364u);
    if (v3 & (((unsigned int) 1) << 9))
      v3 = v3 * 0xb572ae03u;
    else
      v3 = v3 ^ 0x58b3e737u;
    v3 = v3 - (((unsigned int) ((unsigned long) v1)) ^ 0xd4fbaa68u);
    v3 = (v3 > ((unsigned int) ((unsigned long) v2))) ? (v3 - ((unsigned int) ((unsigned long) v2))) : (((unsigned int) ((unsigned long) v2)) - v3);
    v3 = v3 * 0xde22aadfu;
    v3 = (v3 << 9) | (v3 >> 23);
    v0 = v0 ^ ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 69)
  {
    return;
  }
}

static int fn_b7d3d6c36f_4(t8 v4)
{
  unsigned long v0 = 27562;
  struct s1 *v3;
  if (((v4 == 0) || (v4->f24 == ((t7) 0))) || (v4->f40 == ((t12) 0)))
    return 1 ^ ((int) v0);
  fn_b7d3d6c36f_1(&v3, &v4);
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v4)) ^ 0x2d500b4du;
    v5 = (v5 > ((unsigned int) ((unsigned long) v4))) ? (v5 - ((unsigned int) ((unsigned long) v4))) : (((unsigned int) ((unsigned long) v4)) ^ v5);
    v5 = v5 | (((unsigned int) ((unsigned long) v4)) + 0x1cb41aa9u);
    for (unsigned int v1 = 0; v1 < 6u; v1++)
      v5 = (v5 * 0x9f8af371u) + (v5 >> 12);

    if (v5 & (((unsigned int) 1) << 0))
      v5 = v5 * 0x94b4bc69u;
    else
      v5 = v5 ^ 0x165d8f6fu;
    v5 = v5 * 0x876dfadu;
    v5 += ((const unsigned char *) v4)[6];
    v5 += ((const unsigned char *) v4)[9];
    for (unsigned int v2 = 0; v2 < 2u; v2++)
      v5 = (v5 * 0x55157381u) + (v5 >> 13);

    v0 = v0 + ((unsigned long) v5);
  }
  if ((((v3 == 0) || (v3->f48 != v4)) || (v3->f61 < E28)) || (v3->f61 > E3))
    return 1 ^ ((int) v0);
  return 0 ^ ((int) v0);
}

float fabsf(float);
double sqrt(double);
static const double d_b7d3d6c36f_2 = 0x1.913f2b28e3fd7p+0;
static const float d_b7d3d6c36f_1 = 0x1.57f898fd7f437p-3;
static const float d_b7d3d6c36f_3 = -0x1.509887b7b7ea9p-5;
static const float d_b7d3d6c36f_5 = -0x1.e4c4a01c12373p-8;
static const float d_b7d3d6c36f_4 = -0x1.8a1ef321c5a1cp-2;
static float fn_b7d3d6c36f_2(float v2)
{
  float_t v0;
  float_t v1;
  v0 = v2 * (d_b7d3d6c36f_1 + (v2 * (d_b7d3d6c36f_3 + (v2 * d_b7d3d6c36f_5))));
  v1 = 1.0f + (v2 * d_b7d3d6c36f_4);
  return v0 / v1;
}

__attribute__((noinline)) static void fn_b7d3d6c36f_5(double *v0, float *v1, float *v2)
{
  *v1 = d_b7d3d6c36f_2 - (2 * ((*v0) + ((*v0) * fn_b7d3d6c36f_2(*v2))));
}

static void fn_b7d3d6c36f_3(size_t *v1, size_t *v2, wchar_t **v3)
{
  unsigned long v0 = 38947;
  *v2 -= *v1;
  {
    unsigned int v4 = ((unsigned int) ((unsigned long) v1)) - 0xea42c7b2u;
    v4 = v4 * 0x7102f671u;
    v4 = v4 + (((unsigned int) ((unsigned long) v2)) ^ 0xa820bdeu);
    v4 += ((const unsigned char *) v2)[9];
    v4 = v4 * 0xa0740a7fu;
    v4 = v4 & (((unsigned int) ((unsigned long) v1)) ^ 0x923f0dcdu);
    v0 = v0 + ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 123)
  {
    return;
  }
  (*v3)++;
}

size_t fn_b7d3d6c36f(wchar_t * restrict v38, const char ** restrict v22, size_t v15, size_t v39, mbstate_t * restrict v23)
{
  unsigned long v7 = 962;
  unsigned long v6 = 14440;
  unsigned long v5 = 25518;
  unsigned long v4 = 38355;
  unsigned long v3 = 50629;
  unsigned long v2 = 19275;
  unsigned long v1 = 31209;
  unsigned long v0 = 20086;
  {
    unsigned int v31 = ((unsigned int) v15) ^ 0xeb268f5u;
    v31 ^= v31 << 16;
    v31 = (v31 << 29) | (v31 >> 3);
    v31 = (v31 > ((unsigned int) v39)) ? (v31 - ((unsigned int) v39)) : (((unsigned int) v39) - v31);
    v31 = v31 | (((unsigned int) v3) + 0xdfdcf51cu);
    v31 = v31 & (((unsigned int) ((unsigned long) v22)) + 0x35337df4u);
    v5 = v5 - ((unsigned long) v31);
  }
  if ((v5 & 0xff) == 176)
  {
    return ((size_t) v5) ^ ((size_t) v6);
  }
  size_t v19;
  float v18 = 0;
  int v17 = 0;
  size_t v14;
  size_t v8 = 0;
  size_t v16;
  wchar_t *v40;
  {
    unsigned int v26 = ((unsigned int) ((unsigned long) v23)) - 0x6417e4a7u;
    v26 += ((const unsigned char *) v38)[0];
    v26 = v26 ^ (((unsigned int) v39) + 0x54ea2a3eu);
    v26 = v26 + (((unsigned int) v39) ^ 0x167c395u);
    v26 = v26 * 0xca49c4edu;
    v26 ^= v26 << 17;
    v26 = v26 + (((unsigned int) ((unsigned long) v23)) ^ 0xf9406cfcu);
    v26 = (v26 > ((unsigned int) ((unsigned long) v22))) ? (v26 - ((unsigned int) ((unsigned long) v22))) : (((unsigned int) ((unsigned long) v22)) ^ v26);
    v26 = v26 | (((unsigned int) ((unsigned long) v38)) + 0xc4826c81u);
    v0 = v0 ^ ((unsigned long) v26);
  }
  wchar_t v37[256];
  const char *v20 = *v22;
  const char *v36;
  if (!(!v38))
  {
    v40 = v38;
  }
  else
  {
    v40 = v37, v39 = (sizeof(v37)) / (sizeof(*v37));
  }
  {
    float v41 = (float) v15;
    {
      double v21;
      float v42;
      uint32_t v9;
      uint32_t v10;
      do
      {
        v9 = ((union 
        {
          float f30;
          uint32_t f53;
        }){v41}).f53;
      }
      while (0);
      unsigned long v35 = v9 & 0x7fffffff;
      v10 = v35;
      if (v10 >= 0x3f800000)
      {
        if (v10 == 0x3f800000)
        {
          {
            unsigned long v28 = ((unsigned long) v15) - 0x186982887455f722ul;
            for (unsigned int v11 = 0; v11 < 6u; v11++)
              v28 = (v28 * 0xe1d36c3a6861b63ful) + (v28 >> 54);

            for (unsigned int v12 = 0; v12 < 8u; v12++)
              v28 = (v28 * 0x205f07d84620b2a3ul) + (v28 >> 20);

            v28 = (v28 << 41) | (v28 >> 23);
            v28 = v28 * 0x9f71b2f3ad268477ul;
            v2 = v2 ^ ((unsigned long) v28);
          }
          v18 = (float) ((v41 * d_b7d3d6c36f_2) + 0x1p-120f);
          goto L1;
        }
        {
          unsigned long v30 = ((unsigned long) v0) ^ 0x9b4cfd34ebe9a6aeul;
          v30 = (v30 << 31) | (v30 >> 33);
          v30 = v30 * 0xbf30e4e7d6d635dul;
          v30 = v30 - (((unsigned long) ((unsigned long) v38)) + 0xd11a95a7d2bfa42eul);
          v30 += ((const unsigned char *) v38)[4];
          if (v30 & (((unsigned long) 1) << 41))
            v30 = v30 * 0xec392eb8e42cf09dul;
          else
            v30 = v30 ^ 0x2ba4e1a85df57669ul;
          v30 ^= v30 << 9;
          v30 = (v30 < ((unsigned long) ((unsigned long) v22))) ? (v30 - ((unsigned long) ((unsigned long) v22))) : (((unsigned long) ((unsigned long) v22)) ^ v30);
          v4 = v4 + ((unsigned long) v30);
        }
        {
          unsigned long v27 = ((unsigned long) v0) + 0xf6b7b3a78bd8bf4aul;
          v27 = (v27 << 28) | (v27 >> 36);
          v27 = (v27 > ((unsigned long) v0)) ? (v27 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v27);
          if (v27 & (((unsigned long) 1) << 16))
            v27 = v27 * 0xf841eb9ad80a833ul;
          else
            v27 = v27 ^ 0x49943c31287d404cul;
          v27 += ((const unsigned char *) v23)[15];
          v27 ^= v27 << 35;
          v27 ^= v27 << 19;
          v27 = v27 + (((unsigned long) v0) ^ 0x50e567f067af7d6bul);
          v27 = v27 ^ (((unsigned long) ((unsigned long) v38)) ^ 0xab3996ccf192ac68ul);
          v27 = (v27 << 59) | (v27 >> 5);
          v27 = v27 * 0xef5c51659b45f9f7ul;
          v1 = v1 ^ ((unsigned long) v27);
        }
        if ((v1 & 0xff) == 70)
        {
          return (((((size_t) v1) + ((size_t) v2)) - ((size_t) v3)) ^ ((size_t) v4)) ^ ((size_t) v6);
        }
        {
          v18 = (float) (0 / (v41 - v41));
          goto L1;
        }
      }
      if (v10 < 0x3f000000)
      {
        if ((v10 < 0x39800000) && (v10 >= 0x00800000))
        {
          v18 = (float) v41;
          goto L1;
        }
        {
          v18 = (float) (v41 + (v41 * fn_b7d3d6c36f_2(v41 * v41)));
          goto L1;
        }
        {
          unsigned long v29 = ((unsigned long) ((unsigned long) v22)) - 0xb77f87aa5f056396ul;
          if (v29 & (((unsigned long) 1) << 32))
            v29 = v29 * 0x2f3911d2502e6825ul;
          else
            v29 = v29 ^ 0x14553c9550d3aec1ul;
          v29 = v29 ^ (((unsigned long) v1) + 0x88ee8ffb6d92207ul);
          v29 = v29 | (((unsigned long) v2) ^ 0xba70071f0a6e953ful);
          v29 += ((const unsigned char *) v22)[0];
          v29 = (v29 << 5) | (v29 >> 59);
          v29 = (v29 > ((unsigned long) v15)) ? (v29 - ((unsigned long) v15)) : (((unsigned long) v15) - v29);
          for (unsigned int v13 = 0; v13 < 6u; v13++)
            v29 = (v29 * 0x149acf0d655969f3ul) + (v29 >> 40);

          v29 = (v29 << 12) | (v29 >> 52);
          v3 = v3 + ((unsigned long) v29);
        }
      }
      v42 = (1 - fabsf(v41)) * 0.5f;
      v21 = sqrt(v42);
      fn_b7d3d6c36f_5(&v21, &v41, &v42);
      if (v9 >> 31)
      {
        v18 = (float) (-v41);
        goto L1;
      }
      {
        v18 = (float) v41;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v18 > 6)
  {
    {
      unsigned long v33 = ((unsigned long) v39) - 0x1dec85b0ddeaba30ul;
      v33 = v33 - (((unsigned long) ((unsigned long) v22)) ^ 0xe440db15fd6c0072ul);
      if (v33 & (((unsigned long) 1) << 34))
        v33 = v33 * 0xee473a68943393e9ul;
      else
        v33 = v33 ^ 0x58ecd129eb46d2b4ul;
      v33 ^= v33 >> 39;
      v33 = v33 + (((unsigned long) ((unsigned long) v22)) + 0xe8c9544ba1d1433ful);
      v33 = v33 * 0x7359bfd4d90d1fadul;
      if (v33 & (((unsigned long) 1) << 48))
        v33 = v33 * 0xb16e4b42632d2145ul;
      else
        v33 = v33 ^ 0x5454d8c0c086b835ul;
      v7 = v7 ^ ((unsigned long) v33);
    }
    if ((v7 & 0xff) == 34)
    {
      return (size_t) v7;
    }
    {
      v19 = (size_t) v18;
      goto L2;
    }
  }
  while ((v20 && v39) && (((v16 = v15 / 4) >= v39) || (v16 > 32)))
  {
    if (v16 > v39)
      v16 = v39;
    v36 = v20;
    v14 = mbsrtowcs(v40, &v20, v16, v23);
    if (!(v14 + 1))
    {
      v8 = v14;
      v39 = 0;
      break;
    }
    if (v40 != v37)
    {
      v40 += v14;
      int v34 = v39 - v14;
      v39 = v34;
    }
    v15 = (v20) ? (v15 - (v20 - v36)) : (0);
    v8 += v14;
  }

  if (v20)
    while (v39 && v15)
  {
    v14 = mbrtowc(v40, v20, v15, v23);
    if ((v14 + 2) <= 1)
    {
      if (!(v14 + 1))
      {
        v8 = v14;
        break;
      }
      if (!v14)
      {
        v20 = 1;
        break;
      }
      *((unsigned int *) v23) = 0;
      break;
    }
    v20 += v14;
    fn_b7d3d6c36f_3(&v14, &v15, &v40);
    v39--;
    v8++;
  }

  {
    t8 v25 = (t8) v23;
    {
      struct s1 *v24;
      if (fn_b7d3d6c36f_4(v25))
      {
        {
          unsigned long v32 = ((unsigned long) v15) ^ 0x83b514d3e604bcd4ul;
          v32 = (v32 << 48) | (v32 >> 16);
          v32 = (v32 << 27) | (v32 >> 37);
          v32 = (v32 > ((unsigned long) v15)) ? (v32 - ((unsigned long) v15)) : (((unsigned long) v15) - v32);
          v32 = (v32 << 33) | (v32 >> 31);
          v6 = v6 ^ ((unsigned long) v32);
        }
        v17 = (int) (-2);
        goto L0;
      }
      v24 = (struct s1 *) v25->f1;
      {
        v17 = (int) ((v24->f61 == E1) && (v24->f29 == 7));
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v17 < 12)
  {
    {
      v19 = (size_t) v17;
      goto L2;
    }
  }
  if (v38)
    *v22 = v20;
  {
    v19 = v8;
    goto L2;
  }
  L2:
  return ((((v19 + ((size_t) v0)) + ((size_t) v2)) - ((size_t) v3)) ^ ((size_t) v4)) ^ ((size_t) v6);

}

