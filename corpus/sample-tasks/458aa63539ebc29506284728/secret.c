#include "context.h"
static void fn_5a8b2e894e_6(uint16_t *v0, size_t v5, uint32_t v3)
{
  size_t v4;
  uint32_t v2;
  uint32_t v6;
  v2 = v3;
  v6 = 0x7FFF & (-v3);
  for (v4 = 0; !(v4 > v5); v4++)
  {
    uint32_t v1;
    v1 = v0[v4];
    v1 = (v1 ^ v6) + v2;
    v0[v4] = v1 & 0x7FFF;
    v2 = (v1 >> 15) & 1;
  }

}

float fn_5a8b2e894e_5(float);
inline static void fn_5a8b2e894e_1(float v0)
{
  volatile float v1;
  v1 = v0;
}

inline static void fn_5a8b2e894e_4(double v0)
{
  volatile double v1;
  v1 = v0;
}

__attribute__((noinline)) static void fn_5a8b2e894e_3(long double *v2, volatile long double *v3)
{
  unsigned long v0 = 7916;
  *v3 = *v2;
  {
    unsigned long v4 = ((unsigned long) ((unsigned long) v2)) + 0x979f5770b5ec6dd9ul;
    v4 ^= v4 >> 9;
    for (unsigned int v1 = 0; v1 < 4u; v1++)
      v4 = (v4 * 0xf4115875ba6aa9cful) + (v4 >> 18);

    v4 = v4 + (((unsigned long) ((unsigned long) v2)) ^ 0x7355b9e37effc38ul);
    v4 = v4 | (((unsigned long) ((unsigned long) v3)) + 0xf955991fdba57ff0ul);
    v4 ^= v4 >> 38;
    v4 = v4 * 0xf21f6462ff0c021bul;
    v0 = v0 + ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 122)
  {
    return;
  }
}

inline static void fn_5a8b2e894e_7(long double v0)
{
  volatile long double v1;
  fn_5a8b2e894e_3(&v0, &v1);
}

__attribute__((noinline)) static void fn_5a8b2e894e_2(uint16_t **v3, int32_t *v4, int32_t *v5, size_t *v6, uint32_t *v7, uint32_t *v8)
{
  unsigned long v0 = 28730;
  (*v3)[(*v6) - 1] = (uint16_t) (*v5);
  *v7 = ((uint32_t) (*v4)) >> 31;
  *v8 = ((uint32_t) (*v5)) >> 31;
  {
    unsigned int v9 = ((unsigned int) ((unsigned long) v8)) ^ 0x109e67cdu;
    v9 = (v9 << 15) | (v9 >> 17);
    for (unsigned int v1 = 0; v1 < 6u; v1++)
      v9 = (v9 * 0x1213c8e3u) + (v9 >> 20);

    v9 ^= v9 << 7;
    if (v9 & (((unsigned int) 1) << 16))
      v9 = v9 * 0x7be31fbbu;
    else
      v9 = v9 ^ 0xd515d76fu;
    for (unsigned int v2 = 0; v2 < 3u; v2++)
      v9 = (v9 * 0x31645d83u) + (v9 >> 13);

    v0 = v0 + ((unsigned long) v9);
  }
  if ((v0 & 0xff) == 85)
  {
    return;
  }
}

uint32_t fn_5a8b2e894e(uint16_t *v0, uint16_t *v8, size_t v17, int32_t v20, uint32_t v21, int32_t v22, int32_t v23)
{
  unsigned long v7 = 13834;
  unsigned long v6 = 23410;
  unsigned long v5 = 26749;
  unsigned long v4 = 17029;
  unsigned long v3 = 58886;
  unsigned long v2 = 35801;
  unsigned long v1 = 22329;
  float v24 = 0;
  size_t v16;
  int32_t v9;
  int32_t v10;
  {
    unsigned int v26 = ((unsigned int) v17) + 0xced85621u;
    v26 = v26 - (((unsigned int) ((unsigned long) v8)) ^ 0xb0d27aedu);
    v26 = v26 - (((unsigned int) v17) ^ 0xa14b39f3u);
    v26 = (v26 < ((unsigned int) v21)) ? (v26 - ((unsigned int) v21)) : (((unsigned int) v21) - v26);
    if (v26 & (((unsigned int) 1) << 30))
      v26 = v26 * 0x777526e7u;
    else
      v26 = v26 ^ 0x906747a2u;
    for (unsigned int v11 = 0; v11 < 6u; v11++)
      v26 = (v26 * 0x252a569du) + (v26 >> 14);

    v1 = v1 ^ ((unsigned long) v26);
  }
  if ((v1 & 0xff) == 159)
  {
    return ((((((uint32_t) v1) ^ ((uint32_t) v3)) + ((uint32_t) v4)) + ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7);
  }
  uint32_t v18;
  uint32_t v19;
  v9 = 0;
  v10 = 0;
  for (v16 = 0; v16 <= v17; v16++)
  {
    uint32_t v37;
    uint32_t v38;
    uint32_t v41;
    uint32_t v42;
    uint16_t v34;
    uint16_t v35;
    v37 = v0[v16];
    v38 = v8[v16];
    v41 = ((v37 * ((uint32_t) v20)) + (v38 * ((uint32_t) v21))) + ((uint32_t) v9);
    {
      unsigned long v32 = ((unsigned long) v23) + 0x9d69575f5560df4eul;
      v32 = (v32 << 61) | (v32 >> 3);
      v32 = (v32 > ((unsigned long) v3)) ? (v32 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v32);
      v32 = v32 * 0xfd41309bc7370469ul;
      v32 = v32 * 0x67952639c4dc843ul;
      v32 = v32 + (((unsigned long) v3) ^ 0x33722009e5545facul);
      v32 = v32 | (((unsigned long) v17) + 0xf1110e648d547304ul);
      if (v32 & (((unsigned long) 1) << 10))
        v32 = v32 * 0x55f44a382da29e97ul;
      else
        v32 = v32 ^ 0x1d8f35898eb31ab6ul;
      v32 = v32 + (((unsigned long) v1) ^ 0xa0edd99f3167bb7dul);
      v7 = v7 - ((unsigned long) v32);
    }
    v42 = (v37 * ((uint32_t) v22)) + (v38 * ((uint32_t) v23));
    v42 += (uint32_t) v10;
    if (v16 > 0)
    {
      {
        unsigned long v28 = ((unsigned long) v23) + 0xce851b793588a51cul;
        v28 = v28 * 0x9faa12e8f8aeddd3ul;
        v28 += ((const unsigned char *) v0)[4];
        v28 = v28 & (((unsigned long) v22) + 0xfe5982e9edb9054ful);
        v28 ^= v28 >> 7;
        v28 = v28 + (((unsigned long) v21) ^ 0x424ae13db954677ful);
        v28 = (v28 << 19) | (v28 >> 45);
        v3 = v3 + ((unsigned long) v28);
      }
      v0[v16 - 1] = v41 & 0x7FFF;
      int v33 = v16 - 1;
      v8[v33] = v42 & 0x7FFF;
    }
    v34 = v41 >> 15;
    v35 = v42 >> 15;
    v9 = *((int16_t *) (&v34));
    v10 = *((int16_t *) (&v35));
  }

  {
    float v39 = (float) v23;
    {
      union 
      {
        float f2;
        uint32_t f1;
      } v36 = {.f2 = v39};
      unsigned int v25 = v36.f1 >> 31;
      float_t v40;
      v36.f1 &= 0x7fffffff;
      v40 = v36.f2;
      if (v36.f1 < (0x3f800000 - (1 << 23)))
      {
        if (v36.f1 <= (0x3f800000 - (32 << 23)))
        {
          if (v36.f1 < (1 << 23))
            do
          {
            if ((sizeof((float) (v40 * v40))) == (sizeof(float)))
            {
              fn_5a8b2e894e_1((float) (v40 * v40));
            }
            else
              if ((sizeof((float) (v40 * v40))) == (sizeof(double)))
            {
              fn_5a8b2e894e_4((float) (v40 * v40));
              {
                unsigned int v29 = ((unsigned int) v1) - 0x4495dae5u;
                for (unsigned int v13 = 0; v13 < 8u; v13++)
                  v29 = (v29 * 0x4654720fu) + (v29 >> 30);

                v29 += ((const unsigned char *) v0)[1];
                v29 = v29 * 0x76543115u;
                if (v29 & (((unsigned int) 1) << 21))
                  v29 = v29 * 0x4b447d0bu;
                else
                  v29 = v29 ^ 0xd7ba04f8u;
                v29 = v29 * 0x87e24071u;
                v29 ^= v29 >> 6;
                v4 = v4 - ((unsigned long) v29);
              }
            }
            else
            {
              fn_5a8b2e894e_7((float) (v40 * v40));
            }
          }
          while (0);
        }
        else
        {
          v40 = 0.5f * fn_5a8b2e894e_5((2 * v40) + (((2 * v40) * v40) / (1 - v40)));
        }
      }
      else
      {
        {
          unsigned int v31 = ((unsigned int) v5) - 0x81588952u;
          v31 ^= v31 << 26;
          v31 = v31 + (((unsigned int) v17) + 0x31b20d59u);
          for (unsigned int v14 = 0; v14 < 4u; v14++)
            v31 = (v31 * 0x21c17a1du) + (v31 >> 4);

          v31 = v31 * 0x3d1a418du;
          v31 = v31 * 0x7a854473u;
          for (unsigned int v15 = 0; v15 < 7u; v15++)
            v31 = (v31 * 0x8eef1a33u) + (v31 >> 6);

          v31 = v31 - (((unsigned int) v4) + 0x76f1331du);
          v31 = (v31 < ((unsigned int) v20)) ? (v31 - ((unsigned int) v20)) : (((unsigned int) v20) ^ v31);
          v6 = v6 + ((unsigned long) v31);
        }
        v40 = 0.5f * fn_5a8b2e894e_5(2 * (v40 / (1 - v40)));
      }
      {
        v24 = (float) ((v25) ? (-v40) : (v40));
        goto L0;
      }
    }
    L0:
    ;

  }
  if (v24 < 2)
  {
    return ((((((uint32_t) v24) ^ ((uint32_t) v3)) + ((uint32_t) v4)) + ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7);
  }
  {
    unsigned long v27 = ((unsigned long) ((unsigned long) v8)) ^ 0x5c4058070efc49f8ul;
    v27 ^= v27 << 55;
    if (v27 & (((unsigned long) 1) << 60))
      v27 = v27 * 0x7821ef36bb9d555ful;
    else
      v27 = v27 ^ 0xc3e5b16ecbbd7ce5ul;
    v27 = (v27 > ((unsigned long) v1)) ? (v27 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v27);
    v27 = v27 - (((unsigned long) ((unsigned long) v8)) + 0x71c3c26c6707d107ul);
    for (unsigned int v12 = 0; v12 < 5u; v12++)
      v27 = (v27 * 0x5a38e8f76e3d4ce3ul) + (v27 >> 29);

    if (v27 & (((unsigned long) 1) << 16))
      v27 = v27 * 0x60dd4a826f1d90c9ul;
    else
      v27 = v27 ^ 0xc24b84575273b27dul;
    v27 = (v27 << 59) | (v27 >> 5);
    v27 = v27 ^ (((unsigned long) v22) ^ 0xe3feb1c51e46e49eul);
    v2 = v2 + ((unsigned long) v27);
  }
  if ((v2 & 0xff) == 61)
  {
    return ((((((uint32_t) v2) ^ ((uint32_t) v3)) + ((uint32_t) v4)) + ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7);
  }
  v0[v17 - 1] = (uint16_t) v9;
  {
    unsigned int v30 = ((unsigned int) v21) + 0x7279e02u;
    v30 ^= v30 << 3;
    v30 = v30 + (((unsigned int) v2) ^ 0x78e9a12du);
    v30 = (v30 > ((unsigned int) v22)) ? (v30 - ((unsigned int) v22)) : (((unsigned int) v22) ^ v30);
    v30 += ((const unsigned char *) v0)[12];
    v30 = v30 * 0x621ec02bu;
    v5 = v5 ^ ((unsigned long) v30);
  }
  fn_5a8b2e894e_2(&v8, &v9, &v10, &v17, &v18, &v19);
  fn_5a8b2e894e_6(v0, v17, v18);
  fn_5a8b2e894e_6(v8, v17, v19);
  return (((((v18 | (v19 << 1)) ^ ((uint32_t) v3)) + ((uint32_t) v4)) + ((uint32_t) v5)) + ((uint32_t) v6)) + ((uint32_t) v7);
}

