#include "context.h"
char *strcpy(char * restrict, const char * restrict);
size_t strlen(const char *);
extern const struct s1
{
  struct 
  {
    double f1;
    double f2;
    double f4;
    double f10;
  } f5[1 << 7];
  double f7;
  double f3;
  double f8[8 - 1];
} d_03ed8d6566_1;
__attribute__((noinline)) static void fn_03ed8d6566_1(int *v0, double_t *v1, double_t *v2)
{
  *v1 = d_03ed8d6566_1.f5[*v0].f1;
  *v2 = d_03ed8d6566_1.f5[*v0].f4;
}

__attribute__((noinline)) static void fn_03ed8d6566_2(uint64_t *v1, uint64_t *v2, unsigned int *v3, uint64_t *v4)
{
  unsigned long v0 = 2281;
  *v2 = (*v1) + ((*v4) & (0xfffULL << 52));
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v3)) ^ 0x73da8e1du;
    if (v5 & (((unsigned int) 1) << 13))
      v5 = v5 * 0x8caa1adfu;
    else
      v5 = v5 ^ 0xbaf56f2eu;
    v5 = v5 - (((unsigned int) ((unsigned long) v3)) + 0x432689cbu);
    v5 = v5 & (((unsigned int) ((unsigned long) v4)) ^ 0xc903cfau);
    v5 = v5 + (((unsigned int) ((unsigned long) v1)) ^ 0x802d917u);
    v5 ^= v5 >> 5;
    v5 = v5 & (((unsigned int) ((unsigned long) v1)) + 0xef41f176u);
    v5 = (v5 << 2) | (v5 >> 30);
    v0 = v0 - ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 160)
  {
    return;
  }
  *v3 = ((int64_t) (*v4)) >> 52;
}

char *fn_03ed8d6566(char * restrict v13, const char * restrict v38)
{
  unsigned long v7 = 41635;
  unsigned long v6 = 56629;
  unsigned long v5 = 58344;
  unsigned long v4 = 32133;
  unsigned long v3 = 14614;
  unsigned long v2 = 2895;
  unsigned long v1 = 11612;
  unsigned long v0 = 30625;
  char *v35;
  double_t v34 = 0;
  {
    unsigned int v45 = ((unsigned int) ((unsigned long) v38)) + 0xbe4c02cu;
    v45 = v45 & (((unsigned int) ((unsigned long) v13)) ^ 0x1fac68a0u);
    {
      unsigned long v46 = ((unsigned long) v2) + 0xcec2146ed3291011ul;
      v46 = v46 ^ (((unsigned long) v2) ^ 0x861a718403917bd6ul);
      if (v46 & (((unsigned long) 1) << 7))
        v46 = v46 * 0x981f7b5fe2b31103ul;
      else
        v46 = v46 ^ 0x416483127d578046ul;
      v46 = (v46 > ((unsigned long) ((unsigned long) v13))) ? (v46 - ((unsigned long) ((unsigned long) v13))) : (((unsigned long) ((unsigned long) v13)) - v46);
      v46 = v46 - (((unsigned long) ((unsigned long) v38)) ^ 0xe600152099ebda2aul);
      if (v46 & (((unsigned long) 1) << 35))
        v46 = v46 * 0xfbfe32efd6539d5ful;
      else
        v46 = v46 ^ 0xc6533b162d7d0a68ul;
      if (v46 & (((unsigned long) 1) << 22))
        v46 = v46 * 0x1bf6b31f72071347ul;
      else
        v46 = v46 ^ 0x442de5e5051554b4ul;
      v46 ^= v46 << 29;
      v5 = v5 ^ ((unsigned long) v46);
    }
    if ((v5 & 0xff) == 202)
    {
      return 0;
    }
    v45 = v45 & (((unsigned int) v0) ^ 0x86b1ba46u);
    v45 = v45 & (((unsigned int) v0) + 0x9cc6e63cu);
    v45 = v45 & (((unsigned int) v1) + 0xab7ea955u);
    v45 ^= v45 << 29;
    v4 = v4 + ((unsigned long) v45);
  }
  if ((v4 & 0xff) == 163)
  {
    return 0;
  }
  {
    unsigned long v48 = ((unsigned long) v4) + 0x424de1aaf5dcc3f1ul;
    v48 = v48 ^ (((unsigned long) v1) + 0x25c3141eaae94586ul);
    v48 = v48 ^ (((unsigned long) v2) + 0x5a16c8c47dceca1aul);
    v48 = (v48 < ((unsigned long) v6)) ? (v48 - ((unsigned long) v6)) : (((unsigned long) v6) ^ v48);
    v48 = (v48 << 21) | (v48 >> 43);
    v48 = v48 * 0x5e7fe42de88ee9fful;
    v48 = v48 - (((unsigned long) v5) ^ 0x340ec75e64670662ul);
    v48 = v48 * 0x57a573e18e8c98bul;
    v48 = (v48 < ((unsigned long) v6)) ? (v48 - ((unsigned long) v6)) : (((unsigned long) v6) ^ v48);
    v48 = v48 * 0x8b3de1c30cb499d7ul;
    v48 = (v48 < ((unsigned long) v6)) ? (v48 - ((unsigned long) v6)) : (((unsigned long) v6) - v48);
    v7 = v7 + ((unsigned long) v48);
  }
  if ((v7 & 0xff) == 182)
  {
    return 0;
  }
  {
    uint64_t v17 = 5;
    double_t *v49 = (double_t *) v38;
    {
      double_t v52;
      double_t v33;
      double_t v51;
      double_t v16;
      double_t v26;
      double_t v27;
      double_t v20;
      double_t v14;
      double_t v40;
      double_t v41;
      double_t v25;
      double_t v21;
      double_t v22;
      double_t v29;
      uint64_t v18;
      uint64_t v50;
      unsigned int v19;
      int v15;
      v50 = v17 - 0x3fe6955500000000;
      v15 = (v50 >> (52 - 7)) % (1 << 7);
      fn_03ed8d6566_2(&v17, &v18, &v19, &v50);
      v52 = ((union 
      {
        uint64_t f9;
        double f6;
      }){v18}).f6;
      v20 = (double_t) v19;
      fn_03ed8d6566_1(&v15, &v16, &v26);
      v27 = d_03ed8d6566_1.f5[v15].f10;
      double_t v53 = ((union 
      {
        uint64_t f9;
        double f6;
      }){(v18 + (1ULL << 31)) | ((-1ULL) << 32)}).f6;
      double_t v54 = v52 - v53;
      double_t v36 = (v53 * v16) - 1.0;
      double_t v37 = v54 * v16;
      v33 = v36 + v37;
      v40 = (v20 * d_03ed8d6566_1.f3) + v26;
      v41 = v40 + v33;
      v21 = (v20 * d_03ed8d6566_1.f7) + v27;
      v22 = (v40 - v41) - v33;
      double_t v10;
      double_t v8;
      double_t v9;
      double_t v23;
      double_t v24;
      v10 = d_03ed8d6566_1.f8[0] * v33;
      v8 = v33 * v10;
      v9 = v33 * v8;
      double_t v12 = d_03ed8d6566_1.f8[0] * v36;
      double_t v11 = v36 * v12;
      v14 = v41 + v11;
      v23 = v37 * (v10 + v12);
      v24 = (v41 - v14) + v11;
      v29 = v9 * ((d_03ed8d6566_1.f8[1] + (v33 * d_03ed8d6566_1.f8[2])) + (v8 * ((d_03ed8d6566_1.f8[3] + (v33 * d_03ed8d6566_1.f8[4])) + (v8 * (d_03ed8d6566_1.f8[5] + (v33 * d_03ed8d6566_1.f8[6]))))));
      v25 = (((v21 + v22) + v23) + v24) + v29;
      {
        {
          double_t *v28 = (double_t *) (&v14);
          double_t *v30 = (double_t *) (&v25);
          double_t **v31 = (double_t **) (&v49);
          double_t *v32 = (double_t *) (&v51);
          {
            *v32 = (*v28) + (*v30);
            *(*v31) = ((*v28) + (*v32)) + (*v30);
          }
          L0:
          ;

          {
            unsigned long v39 = ((unsigned long) ((unsigned long) v38)) ^ 0x215752aebdd06826ul;
            v39 ^= v39 << 9;
            v39 = v39 & (((unsigned long) ((unsigned long) v13)) ^ 0x5fe8b2e878293031ul);
            v39 = v39 * 0xbf7cc8884cf6e92bul;
            v39 = v39 ^ (((unsigned long) ((unsigned long) v13)) ^ 0xce9f914ba053281ful);
            v0 = v0 ^ ((unsigned long) v39);
          }
          if ((v0 & 0xff) == 112)
          {
            {
              unsigned int v44 = ((unsigned int) ((unsigned long) v13)) ^ 0xb25f8023u;
              v44 = v44 - (((unsigned int) v1) ^ 0xdf5f32a3u);
              v44 = (v44 << 22) | (v44 >> 10);
              v44 = v44 - (((unsigned int) v1) ^ 0x4adf393du);
              v44 = v44 - (((unsigned int) v1) ^ 0x40c4ae94u);
              v44 = (v44 << 26) | (v44 >> 6);
              v44 = (v44 > ((unsigned int) ((unsigned long) v13))) ? (v44 - ((unsigned int) ((unsigned long) v13))) : (((unsigned int) ((unsigned long) v13)) ^ v44);
              v44 += ((const unsigned char *) v38)[2];
              v3 = v3 - ((unsigned long) v44);
            }
            if ((v3 & 0xff) == 200)
            {
              return 0;
            }
            return 0;
          }
        }
      }
      {
        v34 = (double_t) v51;
        goto L1;
      }
    }
    {
      unsigned int v47 = ((unsigned int) ((unsigned long) v38)) ^ 0x1424946bu;
      v47 = (v47 < ((unsigned int) v2)) ? (v47 - ((unsigned int) v2)) : (((unsigned int) v2) ^ v47);
      if (v47 & (((unsigned int) 1) << 24))
        v47 = v47 * 0xa6eb6d71u;
      else
        v47 = v47 ^ 0x9373728bu;
      if (v47 & (((unsigned int) 1) << 23))
        v47 = v47 * 0xc6ef7e51u;
      else
        v47 = v47 ^ 0xde73f906u;
      if (v47 & (((unsigned int) 1) << 19))
        v47 = v47 * 0x3cb7ea47u;
      else
        v47 = v47 ^ 0xa6bbb151u;
      v47 += ((const unsigned char *) v38)[2];
      v47 = v47 * 0xd51344c7u;
      v47 = v47 | (((unsigned int) v2) ^ 0x85a88bd9u);
      v6 = v6 ^ ((unsigned long) v47);
    }
    if ((v6 & 0xff) == 33)
    {
      return 0;
    }
    L1:
    ;

  }
  if (0 == v34)
  {
    {
      {
        unsigned long v43 = ((unsigned long) ((unsigned long) v13)) - 0x1f3e78206a839007ul;
        v43 += ((const unsigned char *) v38)[13];
        v43 = v43 - (((unsigned long) ((unsigned long) v38)) ^ 0x535cbfc46dbaf843ul);
        v43 ^= v43 << 61;
        v43 = v43 ^ (((unsigned long) v0) ^ 0xd4d2bad5581f6d30ul);
        v43 = v43 - (((unsigned long) v0) ^ 0x69c5acda82c0c30ul);
        v43 += ((const unsigned char *) v38)[5];
        v43 = (v43 << 30) | (v43 >> 34);
        v2 = v2 - ((unsigned long) v43);
      }
      if ((v2 & 0xff) == 190)
      {
        return 0;
      }
      v35 = 0;
      goto L2;
    }
  }
  {
    unsigned long v42 = ((unsigned long) v0) - 0xe7f91a3f7fad0b1ul;
    if (v42 & (((unsigned long) 1) << 33))
      v42 = v42 * 0xce5c70be09670f77ul;
    else
      v42 = v42 ^ 0xed444dd0472eb927ul;
    v42 = (v42 > ((unsigned long) ((unsigned long) v13))) ? (v42 - ((unsigned long) ((unsigned long) v13))) : (((unsigned long) ((unsigned long) v13)) - v42);
    if (v42 & (((unsigned long) 1) << 50))
      v42 = v42 * 0xc47bc0100708cde9ul;
    else
      v42 = v42 ^ 0x9cbc203eacca8cf7ul;
    v42 = (v42 << 3) | (v42 >> 61);
    v42 = v42 * 0x6bbc1b9edb9c2921ul;
    v42 = v42 ^ (((unsigned long) ((unsigned long) v13)) ^ 0xc8b50adbb276e80cul);
    v42 += ((const unsigned char *) v13)[12];
    v42 += ((const unsigned char *) v38)[7];
    v42 = (v42 << 12) | (v42 >> 52);
    v42 ^= v42 << 2;
    v1 = v1 + ((unsigned long) v42);
  }
  if ((v1 & 0xff) == 187)
  {
    return 0;
  }
  strcpy(v13 + strlen(v13), v38);
  {
    v35 = v13;
    goto L2;
  }
  L2:
  return v35;

}

