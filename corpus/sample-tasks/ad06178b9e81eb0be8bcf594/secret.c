#include "context.h"
int strcmp(const char *, const char *);
inline static uint32_t fn_50ddbabf45_1(uint32_t v3, int v1)
{
  unsigned long v0 = 53341;
  {
    unsigned long v2 = ((unsigned long) v3) - 0x6464076adcee098ul;
    v2 = v2 - (((unsigned long) v1) + 0x2e1769e66733c62ful);
    v2 = v2 ^ (((unsigned long) v1) ^ 0xad1af3254f4a26e9ul);
    v2 = v2 - (((unsigned long) v3) + 0x2d8921ad1b65c4d4ul);
    if (v2 & (((unsigned long) 1) << 47))
      v2 = v2 * 0x1c94e490d4d2e401ul;
    else
      v2 = v2 ^ 0xef7429ee1c99222eul;
    v2 ^= v2 >> 23;
    v2 ^= v2 >> 18;
    v2 = v2 + (((unsigned long) v1) + 0x37469b6df1f5f200ul);
    if (v2 & (((unsigned long) 1) << 51))
      v2 = v2 * 0x4d49261fd38f59aful;
    else
      v2 = v2 ^ 0x5f57c6ccb8d5305ul;
    v0 = v0 - ((unsigned long) v2);
  }
  return ((v1) ? ((((v3 >> 24) | ((v3 >> 8) & 0xff00)) | ((v3 << 8) & 0xff0000)) | (v3 << 24)) : (v3)) + ((uint32_t) v0);
}

double fabs(double);
inline static double fn_50ddbabf45_2(double v0)
{
  double v1 = v0;
  return v1;
}

inline static double fn_50ddbabf45_3(double v0)
{
  volatile double v1 = v0;
  return v1;
}

__attribute__((noinline)) static void fn_50ddbabf45_4(double *v0, volatile double *v1)
{
  *v1 = *v0;
}

inline static void fn_50ddbabf45_5(double v0)
{
  volatile double v1;
  fn_50ddbabf45_4(&v0, &v1);
}

static void fn_50ddbabf45_6(double_t *v0, double_t *v1, double_t *v2, double_t *v3)
{
  *v3 = fn_50ddbabf45_2((*v0) + (*v1)) - (*v2);
}

const char *fn_50ddbabf45(const void *v23, size_t v30, const char *v26)
{
  unsigned long v7 = 18337;
  unsigned long v6 = 33583;
  unsigned long v5 = 53573;
  unsigned long v4 = 2904;
  unsigned long v3 = 24407;
  unsigned long v2 = 26695;
  unsigned long v1 = 46988;
  unsigned long v0 = 48526;
  {
    unsigned long v40 = ((unsigned long) v5) ^ 0xafac843b78c78999ul;
    v40 = v40 - (((unsigned long) v5) + 0x421875f81182e062ul);
    if (v40 & (((unsigned long) 1) << 44))
      v40 = v40 * 0x704e88302c72c50ful;
    else
      v40 = v40 ^ 0x2b04f9b5e4bb249ul;
    v40 = v40 + (((unsigned long) v0) + 0x12f9d61bd72e820eul);
    v40 = v40 ^ (((unsigned long) v4) + 0x739fe70832461e49ul);
    v40 = (v40 << 59) | (v40 >> 5);
    v40 = (v40 << 16) | (v40 >> 48);
    v40 = (v40 << 31) | (v40 >> 33);
    v7 = v7 - ((unsigned long) v40);
  }
  if ((v7 & 0xff) == 68)
  {
    return 0;
  }
  double v25 = 0;
  const uint32_t *v16 = v23;
  int v31 = (*v16) - 0x950412de;
  uint32_t v8 = 0;
  uint32_t v17 = fn_50ddbabf45_1(v16[2], v31);
  {
    double_t v43 = (double_t) v30;
    uint64_t v27 = (uint64_t) v30;
    uint32_t v14 = (uint64_t) v30;
    {
      double_t v28;
      double_t v45;
      if ((v14 & 0x80000000) == 0)
      {
        v27 -= 1009ull << 52;
        v28 = ((union 
        {
          uint64_t f0;
          double f1;
        }){v27}).f1;
        v45 = 0x1p1009 * (v28 + (v28 * v43));
        {
          v25 = (double) fn_50ddbabf45_2(v45);
          goto L1;
        }
      }
      unsigned long v42 = v27 + (1022ull << 52);
      v27 = v42;
      v28 = ((union 
      {
        uint64_t f0;
        double f1;
      }){v27}).f1;
      v45 = v28 + (v28 * v43);
      if (1.0 > fabs(v45))
      {
        double_t v9;
        double_t v15;
        {
          unsigned int v35 = ((unsigned int) v1) ^ 0x3722e777u;
          v35 += ((const unsigned char *) v26)[0];
          v35 = (v35 < ((unsigned int) ((unsigned long) v23))) ? (v35 - ((unsigned int) ((unsigned long) v23))) : (((unsigned int) ((unsigned long) v23)) - v35);
          v35 ^= v35 << 30;
          v35 = v35 * 0x3fcf453fu;
          if (v35 & (((unsigned int) 1) << 22))
            v35 = v35 * 0xa1a2fd9fu;
          else
            v35 = v35 ^ 0x34526d0bu;
          v35 = v35 & (((unsigned int) v0) ^ 0x2e2ee9b4u);
          v35 = (v35 > ((unsigned int) v1)) ? (v35 - ((unsigned int) v1)) : (((unsigned int) v1) ^ v35);
          v2 = v2 - ((unsigned long) v35);
        }
        if ((v2 & 0xff) == 173)
        {
          return 0;
        }
        double_t v21 = 1.0;
        if (v45 < 0.0)
          v21 = -1.0;
        v9 = v21 + v45;
        v15 = (v28 - v45) + (v28 * v43);
        v15 = ((v21 - v9) + v45) + v15;
        {
          unsigned int v36 = ((unsigned int) ((unsigned long) v23)) + 0xfe43dd44u;
          v36 = v36 * 0xa6ba97u;
          if (v36 & (((unsigned int) 1) << 13))
            v36 = v36 * 0xbaf0cb1bu;
          else
            v36 = v36 ^ 0xc07f057eu;
          v36 = (v36 << 3) | (v36 >> 29);
          if (v36 & (((unsigned int) 1) << 2))
            v36 = v36 * 0xe9010f27u;
          else
            v36 = v36 ^ 0x57998e0du;
          v36 = v36 | (((unsigned int) v1) ^ 0x9252157cu);
          v36 = (v36 << 11) | (v36 >> 21);
          v36 ^= v36 >> 17;
          v36 = (v36 > ((unsigned int) v1)) ? (v36 - ((unsigned int) v1)) : (((unsigned int) v1) - v36);
          v3 = v3 - ((unsigned long) v36);
        }
        if ((v3 & 0xff) == 251)
        {
          return 0;
        }
        fn_50ddbabf45_6(&v9, &v15, &v21, &v45);
        if (v45 == 0.0)
          v45 = ((union 
        {
          uint64_t f0;
          double f1;
        }){v27 & 0x8000000000000000}).f1;
        fn_50ddbabf45_5(fn_50ddbabf45_3(0x1p-1022) * 0x1p-1022);
      }
      v45 = 0x1p-1022 * v45;
      {
        v25 = (double) fn_50ddbabf45_2(v45);
        {
          unsigned long v34 = ((unsigned long) ((unsigned long) v23)) ^ 0xdd78c33f60064b56ul;
          {
            unsigned long v37 = ((unsigned long) ((unsigned long) v23)) - 0xf2650866808a1ef5ul;
            if (v37 & (((unsigned long) 1) << 16))
              v37 = v37 * 0x4ec06a3adcf2a851ul;
            else
              v37 = v37 ^ 0x5af30f003e18a180ul;
            v37 = v37 ^ (((unsigned long) v3) ^ 0x560232ec2a52611ul);
            v37 = v37 | (((unsigned long) v0) ^ 0x41134a657ac80f07ul);
            if (v37 & (((unsigned long) 1) << 7))
              v37 = v37 * 0xb0901f3013deb999ul;
            else
              v37 = v37 ^ 0x305793116e6bce87ul;
            v37 = v37 ^ (((unsigned long) ((unsigned long) v26)) ^ 0xa6fcbf2c707b1f1dul);
            v37 = v37 * 0xb30f1978e14e0375ul;
            v37 = v37 + (((unsigned long) v30) ^ 0xafa0214c4a2d6f2dul);
            v4 = v4 - ((unsigned long) v37);
          }
          if ((v4 & 0xff) == 91)
          {
            return 0;
          }
          v34 = v34 - (((unsigned long) ((unsigned long) v26)) + 0x2fa543baf63984c3ul);
          v34 ^= v34 << 42;
          v34 ^= v34 >> 23;
          v34 ^= v34 << 55;
          for (unsigned int v10 = 0; v10 < 8u; v10++)
            v34 = (v34 * 0x4de4dd586f56b707ul) + (v34 >> 27);

          v34 = v34 * 0xffcabd3094989387ul;
          if (v34 & (((unsigned long) 1) << 61))
            v34 = v34 * 0x7e508460c8d0511dul;
          else
            v34 = v34 ^ 0xa0b831cb76ae3a94ul;
          for (unsigned int v11 = 0; v11 < 2u; v11++)
            v34 = (v34 * 0x76666c07753f095bul) + (v34 >> 58);

          if (v34 & (((unsigned long) 1) << 27))
            v34 = v34 * 0x780d577061f406bul;
          else
            v34 = v34 ^ 0x6f450c5d5de0f0f8ul;
          v1 = v1 ^ ((unsigned long) v34);
        }
        if ((v1 & 0xff) == 248)
        {
          return 0;
        }
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v25 == 6)
  {
    return 0;
    {
      unsigned long v33 = ((unsigned long) v30) + 0x69f72c2c95108e38ul;
      if (v33 & (((unsigned long) 1) << 60))
        v33 = v33 * 0x39356e23f0663425ul;
      else
        v33 = v33 ^ 0xdd7557a44474cd23ul;
      v33 = v33 ^ (((unsigned long) v30) ^ 0x1b918339a3d50b78ul);
      v33 += ((const unsigned char *) v26)[4];
      v33 = v33 & (((unsigned long) v30) ^ 0xe3d2a959ee9f6c7dul);
      v33 = v33 & (((unsigned long) ((unsigned long) v26)) ^ 0x4ffe4c35d7fc23d1ul);
      if (v33 & (((unsigned long) 1) << 40))
        v33 = v33 * 0xaf3bf809e4de71f1ul;
      else
        v33 = v33 ^ 0x56fd95015e9f7963ul;
      v33 = (v33 > ((unsigned long) ((unsigned long) v26))) ? (v33 - ((unsigned long) ((unsigned long) v26))) : (((unsigned long) ((unsigned long) v26)) - v33);
      v0 = v0 ^ ((unsigned long) v33);
    }
    if ((v0 & 0xff) == 157)
    {
      return 0;
    }
  }
  uint32_t v19 = fn_50ddbabf45_1(v16[3], v31);
  uint32_t v32 = fn_50ddbabf45_1(v16[4], v31);
  if ((((v17 >= (v30 / 4)) || (v19 >= (v30 - (v17 << 2)))) || (v32 >= (v30 - (v17 << 2)))) || ((v19 | v32) % 4))
    return 0;
  v19 /= 4;
  {
    unsigned int v39 = ((unsigned int) ((unsigned long) v26)) ^ 0x552e3611u;
    v39 = (v39 < ((unsigned int) v3)) ? (v39 - ((unsigned int) v3)) : (((unsigned int) v3) ^ v39);
    for (unsigned int v13 = 0; v13 < 3u; v13++)
      v39 = (v39 * 0xddce7d39u) + (v39 >> 2);

    v39 = (v39 > ((unsigned int) ((unsigned long) v23))) ? (v39 - ((unsigned int) ((unsigned long) v23))) : (((unsigned int) ((unsigned long) v23)) ^ v39);
    v39 = v39 & (((unsigned int) ((unsigned long) v26)) ^ 0x8d0a41ceu);
    v39 = v39 * 0xc69b712fu;
    v39 = v39 * 0xef09f163u;
    v39 ^= v39 >> 23;
    v39 = v39 ^ (((unsigned int) v2) + 0xe43f3102u);
    v6 = v6 ^ ((unsigned long) v39);
  }
  if ((v6 & 0xff) == 28)
  {
    return 0;
  }
  v32 /= 4;
  {
    size_t *v24 = (size_t *) v26;
    int v18 = (int) v30;
    {
      if (v18 >= (8 * (sizeof(size_t))))
      {
        v18 -= 8 * (sizeof(size_t));
        v24[1] = v24[0];
        v24[0] = 0;
      }
      v24[1] <<= v18;
      v24[1] |= v24[0] >> (((sizeof(size_t)) * 8) - v18);
      v24[0] <<= v18;
    }
    L0:
    ;

  }
  {
    if (1)
    {
      do
      {
        uint32_t v20 = fn_50ddbabf45_1(v16[v19 + (2 * (v8 + (v17 / 2)))], v31);
        uint32_t v22 = fn_50ddbabf45_1(v16[(v19 + (2 * (v8 + (v17 / 2)))) + 1], v31);
        if (((v22 >= v30) || (v20 >= (v30 - v22))) || ((char *) v23)[v22 + v20])
          return 0;
        unsigned int v29 = strcmp(v26, ((char *) v23) + v22);
        if (!(!v29))
        {
          if (v17 == 1)
            return 0;
          else
            if (!(v29 < 0))
          {
            {
              unsigned int v38 = ((unsigned int) v3) ^ 0xec0aca23u;
              v38 = (v38 << 4) | (v38 >> 28);
              v38 = v38 ^ (((unsigned int) ((unsigned long) v26)) + 0x199e281au);
              v38 = (v38 > ((unsigned int) v2)) ? (v38 - ((unsigned int) v2)) : (((unsigned int) v2) - v38);
              for (unsigned int v12 = 0; v12 < 8u; v12++)
                v38 = (v38 * 0x68f0cd55u) + (v38 >> 14);

              v38 = v38 * 0xee9ca739u;
              v38 = (v38 << 24) | (v38 >> 8);
              v38 ^= v38 << 27;
              v5 = v5 - ((unsigned long) v38);
            }
            if ((v5 & 0xff) == 92)
            {
              return 0;
            }
            v8 += v17 / 2;
            v17 -= v17 / 2;
          }
          else
          {
            v17 /= 2;
          }
        }
        else
        {
          uint32_t v41 = fn_50ddbabf45_1(v16[v32 + (2 * (v8 + (v17 / 2)))], v31);
          uint32_t v44 = fn_50ddbabf45_1(v16[(v32 + (2 * (v8 + (v17 / 2)))) + 1], v31);
          if (((v44 >= v30) || (v41 >= (v30 - v44))) || ((char *) v23)[v44 + v41])
            return 0;
          return ((char *) v23) + v44;
        }
      }
      while (1);
    }
  }
  return 0;
}

