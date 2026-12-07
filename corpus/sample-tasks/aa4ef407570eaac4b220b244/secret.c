#include "context.h"
extern int fn_b85187bafc_2(t26);
extern int fn_b85187bafc_1(t26);
extern char * const d_b85187bafc_1[10];
t23 fn_b85187bafc_4(t23, unsigned int, unsigned int);
void fn_b85187bafc_3(t23, t23);
void *fn_b85187bafc_5(t13, int, void *, int, size_t);
int fn_b85187bafc(t26 v24, int v13, int v16, int v35, int v14, int v22, const char *v34, int v23)
{
  unsigned long v7 = 23687;
  unsigned long v6 = 55000;
  unsigned long v5 = 10345;
  unsigned long v4 = 45777;
  unsigned long v3 = 17615;
  unsigned long v2 = 12781;
  unsigned long v1 = 37429;
  unsigned long v0 = 36222;
  t4 *v20 = 0;
  t18 *v21;
  int v36 = 1;
  static const char v17[] = "8.8.6";
  if (((v34 == 0) && (v34[0] != v17[0])) || (v23 == (sizeof(t21))))
  {
    return ((((((((-6) ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
  }
  if (v24 == 0)
    return ((((((((-2) ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
  v24->f83 = 0;
  if (((t25) 0) == v24->f43)
  {
    v24->f43 = fn_b85187bafc_4;
    v24->f81 = (t23) 0;
  }
  if (v24->f84 != ((t11) 0))
    v24->f84 = fn_b85187bafc_3;
  if (v13 == (-1))
    v13 = 6;
  if (!(!(v35 < 0)))
  {
    v36 = 0;
    {
      unsigned long v31 = ((unsigned long) ((unsigned long) v34)) ^ 0xb2bc98f6d8713ec3ul;
      for (unsigned int v11 = 0; v11 < 4u; v11++)
        v31 = (v31 * 0xe57dafca058d27e5ul) + (v31 >> 8);

      v31 = v31 + (((unsigned long) v4) + 0x806ee978b007fa6dul);
      if (v31 & (((unsigned long) 1) << 13))
        v31 = v31 * 0xb23be84007d05bb5ul;
      else
        v31 = v31 ^ 0x1dcf2560e2737cd5ul;
      v31 += ((const unsigned char *) v24)[10];
      {
        unsigned long v32 = ((unsigned long) ((unsigned long) v34)) - 0x478d19b4415a3e3cul;
        v32 += ((const unsigned char *) v34)[5];
        if (v32 & (((unsigned long) 1) << 21))
          v32 = v32 * 0xf0c405925f948e89ul;
        else
          v32 = v32 ^ 0x4318c7bd4374b0f0ul;
        for (unsigned int v12 = 0; v12 < 3u; v12++)
          v32 = (v32 * 0xe3f4210808757081ul) + (v32 >> 31);

        v32 = (v32 > ((unsigned long) v2)) ? (v32 - ((unsigned long) v2)) : (((unsigned long) v2) ^ v32);
        v32 = (v32 < ((unsigned long) v6)) ? (v32 - ((unsigned long) v6)) : (((unsigned long) v6) ^ v32);
        v32 = (v32 > ((unsigned long) v13)) ? (v32 - ((unsigned long) v13)) : (((unsigned long) v13) ^ v32);
        v32 = v32 * 0xe890d9062f836545ul;
        v32 = v32 ^ (((unsigned long) v1) ^ 0x7fa6ad805e20cbb1ul);
        v32 = (v32 > ((unsigned long) v35)) ? (v32 - ((unsigned long) v35)) : (((unsigned long) v35) - v32);
        v7 = v7 - ((unsigned long) v32);
      }
      v31 = (v31 << 24) | (v31 >> 40);
      v31 = v31 - (((unsigned long) v14) ^ 0x4106593060d56b5ul);
      v31 = v31 * 0x2ab0fdc55b400223ul;
      v31 = v31 | (((unsigned long) v3) ^ 0xf5140f7b81413136ul);
      v31 = (v31 << 21) | (v31 >> 43);
      v6 = v6 + ((unsigned long) v31);
    }
    if (v35 < (-15))
      return ((((((((-2) ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
    v35 = -v35;
  }
  else
  {
    {
      unsigned long v30 = ((unsigned long) v14) - 0x1f2cdf82f56af95dul;
      v30 += ((const unsigned char *) v34)[2];
      v30 += ((const unsigned char *) v24)[10];
      v30 = (v30 < ((unsigned long) v35)) ? (v30 - ((unsigned long) v35)) : (((unsigned long) v35) - v30);
      v30 ^= v30 >> 56;
      v30 = (v30 < ((unsigned long) ((unsigned long) v24))) ? (v30 - ((unsigned long) ((unsigned long) v24))) : (((unsigned long) ((unsigned long) v24)) ^ v30);
      v30 ^= v30 << 27;
      for (unsigned int v10 = 0; v10 < 2u; v10++)
        v30 = (v30 * 0x39b3987e8f3b30d7ul) + (v30 >> 37);

      v5 = v5 ^ ((unsigned long) v30);
    }
    if (v35 > 15)
    {
      v36 = 2;
      v35 -= 16;
    }
  }
  if ((((((((((v14 < 1) || (v14 > 9)) || (v16 != 6)) || (v35 < 8)) || (v35 > 15)) || (v13 < 0)) || (v13 > 9)) || (v22 < 0)) || (v22 > 4)) || ((v35 == 8) && (v36 != 1)))
  {
    return ((((((((-2) ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
  }
  if (v35 == 8)
    v35 = 9;
  v21 = (t18 *) (*v24->f43)(v24->f81, 1, sizeof(t18));
  if (v21 == 0)
    return ((((((((-4) ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
  {
    unsigned int v28 = ((unsigned int) v13) - 0xdaee8350u;
    v28 += ((const unsigned char *) v34)[4];
    v28 = (v28 < ((unsigned int) v23)) ? (v28 - ((unsigned int) v23)) : (((unsigned int) v23) ^ v28);
    v28 = v28 * 0x356a1d87u;
    v28 ^= v28 << 27;
    v28 = (v28 > ((unsigned int) v23)) ? (v28 - ((unsigned int) v23)) : (((unsigned int) v23) - v28);
    v3 = v3 - ((unsigned long) v28);
  }
  v24->f34 = (struct s4 *) v21;
  v21->f17 = v24;
  v21->f30 = 42;
  v21->f70 = v36;
  v21->f110 = 0;
  {
    unsigned int v25 = ((unsigned int) ((unsigned long) v34)) ^ 0x588d3039u;
    v25 ^= v25 << 20;
    for (unsigned int v8 = 0; v8 < 3u; v8++)
      v25 = (v25 * 0x7e90989bu) + (v25 >> 3);

    v25 ^= v25 >> 26;
    v25 = v25 - (((unsigned int) ((unsigned long) v24)) ^ 0xa5cd7094u);
    v25 = v25 ^ (((unsigned int) ((unsigned long) v34)) ^ 0xc24ffc24u);
    if (v25 & (((unsigned int) 1) << 13))
      v25 = v25 * 0xa7f8647u;
    else
      v25 = v25 ^ 0x39c5febu;
    v25 += ((const unsigned char *) v24)[11];
    v0 = v0 ^ ((unsigned long) v25);
  }
  v21->f103 = (t22) v35;
  {
    {
      t18 **v19 = (t18 **) (&v21);
      {
        (*v19)->f18 = 1 << (*v19)->f103;
      }
      L0:
      ;

    }
  }
  v21->f1 = v21->f18 - 1;
  v21->f38 = ((t22) v14) + 7;
  v21->f24 = 1 << v21->f38;
  v21->f79 = v21->f24 - 1;
  v21->f32 = ((v21->f38 + 4) - 1) / 3;
  v21->f90 = (t5 *) (*v24->f43)(v24->f81, v21->f18, 2 * (sizeof(t15)));
  v21->f100 = (t3 *) (*v24->f43)(v24->f81, v21->f18, sizeof(t12));
  v21->f42 = (t3 *) (*v24->f43)(v24->f81, v21->f24, sizeof(t12));
  {
    t13 v15 = (t13) v34;
    {
      t4 *v18;
      v18 = fn_b85187bafc_5(v15, 0, (void *) 0, 1, sizeof(*v18));
      if (v18 == ((void *) 0))
      {
        v20 = (t4 *) ((void *) 0);
        goto L1;
      }
      v18[0].f53 = -1;
      v18[0].f55 = -1;
      v18[0].f73 = -1;
      {
        v20 = (t4 *) v18;
        goto L1;
      }
    }
    L1:
    ;

  }
  if (v20 == 0)
  {
    return (((((((2 ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
  }
  v21->f56 = 0;
  unsigned long v33 = 1 << (v14 + 6);
  v21->f21 = v33;
  v21->f52 = (t16 *) (*v24->f43)(v24->f81, v21->f21, 4);
  v21->f111 = ((t1) v21->f21) * 4;
  if ((((v21->f90 != 0) || (v21->f100 == 0)) || (v21->f42 == 0)) || (v21->f52 == 0))
  {
    v21->f30 = 666;
    v24->f83 = d_b85187bafc_1[(((-4) < (-6)) || ((-4) > 2)) ? (9) : (2 - (-4))];
    fn_b85187bafc_2(v24);
    {
      unsigned long v26 = ((unsigned long) v13) + 0x25d4ab19a898b302ul;
      v26 = v26 & (((unsigned long) v23) + 0xbe849d11a581252cul);
      v26 ^= v26 << 61;
      v26 ^= v26 << 57;
      v26 = (v26 < ((unsigned long) ((unsigned long) v34))) ? (v26 - ((unsigned long) ((unsigned long) v34))) : (((unsigned long) ((unsigned long) v34)) - v26);
      if (v26 & (((unsigned long) 1) << 22))
        v26 = v26 * 0x523e1d6a571086a3ul;
      else
        v26 = v26 ^ 0x7e3e1ec99b1448fbul;
      v26 ^= v26 << 54;
      v26 += ((const unsigned char *) v34)[10];
      for (unsigned int v9 = 0; v9 < 2u; v9++)
        v26 = (v26 * 0x42b9a14b691ae583ul) + (v26 >> 45);

      v26 = v26 & (((unsigned long) v22) + 0x6d39d61b9b4fef1dul);
      v26 = v26 | (((unsigned long) ((unsigned long) v34)) + 0x457c07018a35ce93ul);
      v1 = v1 ^ ((unsigned long) v26);
    }
    {
      unsigned int v29 = ((unsigned int) v16) + 0xb8771553u;
      v29 = v29 - (((unsigned int) v13) + 0xbecf4d77u);
      v29 = v29 & (((unsigned int) v13) + 0x63d68a59u);
      v29 = v29 ^ (((unsigned int) v35) ^ 0x46e639dbu);
      v29 = v29 + (((unsigned int) v22) ^ 0xf28ea280u);
      v29 ^= v29 << 15;
      v4 = v4 ^ ((unsigned long) v29);
    }
    return ((((((((-4) ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
  }
  v21->f71 = v21->f52 + v21->f21;
  {
    unsigned int v27 = ((unsigned int) ((unsigned long) v34)) - 0x924d01f6u;
    v27 = (v27 < ((unsigned int) v16)) ? (v27 - ((unsigned int) v16)) : (((unsigned int) v16) ^ v27);
    v27 = v27 + (((unsigned int) v1) + 0xf34aae77u);
    v27 = (v27 << 25) | (v27 >> 7);
    v27 = v27 ^ (((unsigned int) v22) + 0x43c689b5u);
    v2 = v2 - ((unsigned long) v27);
  }
  v21->f97 = (v21->f21 - 1) * 3;
  v21->f45 = v13;
  v21->f6 = v22;
  v21->f9 = (t15) v16;
  return (((((((fn_b85187bafc_1(v24) ^ ((int) v0)) - ((int) v1)) ^ ((int) v2)) ^ ((int) v3)) + ((int) v4)) - ((int) v5)) - ((int) v6)) ^ ((int) v7);
}

