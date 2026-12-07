#include "context.h"
extern const struct s1
{
  double f9[8 - 1];
  struct 
  {
    double f4;
    double f6;
    double f7;
    double f3;
  } f8[1 << 7];
  double f2;
  double f1;
} d_12b75d0577_1;
__attribute__((noinline)) static void fn_12b75d0577_1(double_t *v1, double_t *v2, double_t *v3, double_t *v4, double_t *v5, double_t *v6, double_t *v7, double_t *v8)
{
  unsigned long v0 = 48738;
  *v6 = (((*v2) + (*v3)) + (*v4)) + (*v5);
  {
    unsigned int v9 = ((unsigned int) ((unsigned long) v6)) ^ 0x74859652u;
    v9 += ((const unsigned char *) v7)[14];
    v9 = (v9 > ((unsigned int) ((unsigned long) v5))) ? (v9 - ((unsigned int) ((unsigned long) v5))) : (((unsigned int) ((unsigned long) v5)) ^ v9);
    if (v9 & (((unsigned int) 1) << 16))
      v9 = v9 * 0x8da2fb43u;
    else
      v9 = v9 ^ 0xccb8eaa9u;
    v9 ^= v9 >> 25;
    v0 = v0 - ((unsigned long) v9);
  }
  if ((v0 & 0xff) == 81)
  {
    return;
  }
  *v6 += *v7;
  *v8 = (*v1) + (*v6);
}

uint64_t fn_12b75d0577(uint64_t v0, uint64_t v16)
{
  unsigned long v8 = 64280;
  unsigned long v7 = 14828;
  unsigned long v6 = 58218;
  unsigned long v5 = 5389;
  unsigned long v4 = 61870;
  unsigned long v3 = 10587;
  unsigned long v2 = 33177;
  unsigned long v1 = 45976;
  {
    unsigned int v50 = ((unsigned int) v3) ^ 0x3f18782du;
    v50 = v50 * 0x6dd315bu;
    v50 = v50 & (((unsigned int) v3) + 0x53fe8e2cu);
    for (unsigned int v29 = 0; v29 < 6u; v29++)
      v50 = (v50 * 0xa0a8553bu) + (v50 >> 14);

    if (v50 & (((unsigned int) 1) << 19))
      v50 = v50 * 0xc0b3f89bu;
    else
      v50 = v50 ^ 0xc705be04u;
    v50 = (v50 << 23) | (v50 >> 9);
    v50 ^= v50 >> 8;
    v50 = (v50 << 28) | (v50 >> 4);
    v4 = v4 - ((unsigned long) v50);
  }
  double_t v42 = 0;
  uint64_t v9 = v0 << 32;
  uint64_t v10 = v0 & 0xffffffff;
  {
    long v19[64] = {0};
    uint64_t v23 = 37;
    double_t *v55 = (double_t *) v19;
    {
      double_t v61;
      double_t v41;
      double_t v60;
      double_t v22;
      double_t v38;
      double_t v39;
      double_t v32;
      double_t v20;
      double_t v46;
      double_t v47;
      double_t v37;
      double_t v33;
      double_t v34;
      double_t v40;
      uint64_t v24;
      uint64_t v59;
      unsigned int v31;
      int v21;
      v59 = v23 - 0x3fe6955500000000;
      v21 = (v59 >> (52 - 7)) % (1 * 128);
      v31 = ((int64_t) v59) >> 52;
      unsigned long v58 = v23 - (v59 & (0xfffULL << 52));
      v24 = v58;
      v61 = ((union 
      {
        uint64_t f5;
        double f10;
      }){v24}).f10;
      v32 = (double_t) v31;
      v22 = d_12b75d0577_1.f8[v21].f4;
      v38 = d_12b75d0577_1.f8[v21].f7;
      v39 = d_12b75d0577_1.f8[v21].f3;
      double_t v62 = ((union 
      {
        uint64_t f5;
        double f10;
      }){(v24 + (1ULL << 31)) & ((-1ULL) << 32)}).f10;
      double_t v63 = v61 - v62;
      double_t v43 = (v62 * v22) - 1.0;
      {
        unsigned int v45 = ((unsigned int) v16) + 0xd94e4623u;
        v45 = (v45 << 4) | (v45 >> 28);
        v45 ^= v45 << 21;
        v45 = (v45 < ((unsigned int) v0)) ? (v45 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v45);
        for (unsigned int v25 = 0; v25 < 5u; v25++)
          v45 = (v45 * 0xd4d4cea9u) + (v45 >> 6);

        v45 = v45 * 0xe5519fafu;
        v45 = v45 + (((unsigned int) v0) + 0xf3db837du);
        v45 ^= v45 << 17;
        v45 = v45 - (((unsigned int) v0) + 0xd8cdb6a3u);
        v45 = (v45 > ((unsigned int) v16)) ? (v45 - ((unsigned int) v16)) : (((unsigned int) v16) - v45);
        v45 = v45 * 0x196e79d7u;
        v1 = v1 - ((unsigned long) v45);
      }
      double_t v44 = v63 * v22;
      v41 = v43 + v44;
      v46 = (v32 * d_12b75d0577_1.f2) + v38;
      v47 = v46 + v41;
      v33 = (v32 * d_12b75d0577_1.f1) + v39;
      v34 = (v46 - v47) + v41;
      double_t v13;
      double_t v11;
      double_t v12;
      double_t v35;
      double_t v36;
      v13 = d_12b75d0577_1.f9[0] * v41;
      v11 = v41 * v13;
      v12 = v41 * v11;
      double_t v15 = d_12b75d0577_1.f9[0] * v43;
      double_t v14 = v43 * v15;
      v20 = v47 + v14;
      v35 = v44 * (v13 + v15);
      v36 = (v47 - v20) + v14;
      v40 = v12 * ((d_12b75d0577_1.f9[1] + (v41 * d_12b75d0577_1.f9[2])) + (v11 * ((d_12b75d0577_1.f9[3] + (v41 * d_12b75d0577_1.f9[4])) + (v11 * (d_12b75d0577_1.f9[5] + (v41 * d_12b75d0577_1.f9[6]))))));
      fn_12b75d0577_1(&v20, &v33, &v34, &v35, &v36, &v37, &v40, &v60);
      *v55 = (v20 - v60) + v37;
      {
        v42 = (double_t) v60;
        {
          unsigned long v51 = ((unsigned long) v4) + 0xafd71c70f1732050ul;
          v51 = (v51 << 34) | (v51 >> 30);
          v51 = v51 * 0x7d17a6af833d05a3ul;
          v51 ^= v51 >> 1;
          v51 = v51 ^ (((unsigned long) v3) ^ 0x49530409b1b39d03ul);
          v51 = v51 * 0x239f6266fc985399ul;
          v51 = v51 & (((unsigned long) v0) + 0x3f6f4c3c11d3c2f2ul);
          v51 = v51 | (((unsigned long) v3) + 0x723b4a83ab86b004ul);
          v51 = (v51 > ((unsigned long) v0)) ? (v51 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v51);
          v51 = (v51 > ((unsigned long) v4)) ? (v51 - ((unsigned long) v4)) : (((unsigned long) v4) - v51);
          if (v51 & (((unsigned long) 1) << 37))
            v51 = v51 * 0x85a4259c6453f6d3ul;
          else
            v51 = v51 ^ 0x7a1d56d06f2eb5d2ul;
          v5 = v5 + ((unsigned long) v51);
        }
        {
          unsigned int v52 = ((unsigned int) v1) + 0x50ed17dfu;
          v52 = v52 - (((unsigned int) v3) ^ 0x9cd08335u);
          v52 = v52 * 0x3c31f93bu;
          v52 ^= v52 << 22;
          v52 = v52 + (((unsigned int) v2) + 0x6c066e2du);
          v6 = v6 - ((unsigned long) v52);
        }
        if ((v5 & 0xff) == 217)
        {
          {
            unsigned int v54 = ((unsigned int) v0) + 0xe5ec98c4u;
            v54 = v54 + (((unsigned int) v5) ^ 0xd9777330u);
            v54 ^= v54 << 4;
            v54 = v54 ^ (((unsigned int) v1) + 0x74895d82u);
            v54 = v54 | (((unsigned int) v0) ^ 0xd37fcb81u);
            v54 = v54 * 0xff88aa0du;
            v54 = v54 * 0xd9a6dc93u;
            if (v54 & (((unsigned int) 1) << 17))
              v54 = v54 * 0x370cae8bu;
            else
              v54 = v54 ^ 0xb090593u;
            v54 = (v54 > ((unsigned int) v0)) ? (v54 - ((unsigned int) v0)) : (((unsigned int) v0) - v54);
            v8 = v8 + ((unsigned long) v54);
          }
          return ((((uint64_t) v5) - ((uint64_t) v6)) + ((uint64_t) v7)) ^ ((uint64_t) v8);
        }
        goto L0;
      }
    }
    L0:
    ;

  }
  {
    unsigned int v49 = ((unsigned int) v16) + 0x484e4b28u;
    v49 = (v49 > ((unsigned int) v2)) ? (v49 - ((unsigned int) v2)) : (((unsigned int) v2) - v49);
    v49 = v49 ^ (((unsigned int) v1) + 0xd893bcd8u);
    for (unsigned int v27 = 0; v27 < 2u; v27++)
      v49 = (v49 * 0xafddbebbu) + (v49 >> 13);

    for (unsigned int v28 = 0; v28 < 2u; v28++)
      v49 = (v49 * 0x39997c5fu) + (v49 >> 21);

    v49 = (v49 < ((unsigned int) v0)) ? (v49 - ((unsigned int) v0)) : (((unsigned int) v0) ^ v49);
    v49 = (v49 << 19) | (v49 >> 13);
    v49 = v49 | (((unsigned int) v1) + 0x4feae650u);
    if (v49 & (((unsigned int) 1) << 25))
      v49 = v49 * 0xd706cc55u;
    else
      v49 = v49 ^ 0xb6a5ae8fu;
    if (v49 & (((unsigned int) 1) << 20))
      v49 = v49 * 0xb591b92bu;
    else
      v49 = v49 ^ 0x3488f554u;
    v49 ^= v49 >> 15;
    v3 = v3 - ((unsigned long) v49);
  }
  if ((v3 & 0xff) == 21)
  {
    return (((((uint64_t) v3) ^ ((uint64_t) v4)) - ((uint64_t) v6)) + ((uint64_t) v7)) ^ ((uint64_t) v8);
  }
  {
    unsigned int v48 = ((unsigned int) v1) ^ 0xad40439u;
    v48 = (v48 > ((unsigned int) v16)) ? (v48 - ((unsigned int) v16)) : (((unsigned int) v16) ^ v48);
    for (unsigned int v26 = 0; v26 < 5u; v26++)
      v48 = (v48 * 0x56019571u) + (v48 >> 28);

    v48 = (v48 > ((unsigned int) v16)) ? (v48 - ((unsigned int) v16)) : (((unsigned int) v16) ^ v48);
    v48 = v48 & (((unsigned int) v16) + 0xa4ad2b0fu);
    v48 ^= v48 >> 13;
    v48 = (v48 < ((unsigned int) v16)) ? (v48 - ((unsigned int) v16)) : (((unsigned int) v16) - v48);
    v48 = v48 * 0xf5a526efu;
    v48 = v48 ^ (((unsigned int) v1) + 0x11d80d9cu);
    v48 = v48 * 0xf3b9bf17u;
    v2 = v2 - ((unsigned long) v48);
  }
  ;
  uint64_t v17 = v16 >> 32;
  uint64_t v18 = v16 & 0xffffffff;
  unsigned int v56 = (v9 * v17) + ((v9 * v18) >> 32);
  {
    unsigned int v53 = ((unsigned int) v6) - 0x32d9d404u;
    v53 = v53 * 0x16ff7061u;
    for (unsigned int v30 = 0; v30 < 7u; v30++)
      v53 = (v53 * 0x19ac9673u) + (v53 >> 19);

    v53 = (v53 > ((unsigned int) v5)) ? (v53 - ((unsigned int) v5)) : (((unsigned int) v5) ^ v53);
    v53 = v53 ^ (((unsigned int) v5) ^ 0xbf79727du);
    v53 = (v53 < ((unsigned int) v2)) ? (v53 - ((unsigned int) v2)) : (((unsigned int) v2) ^ v53);
    v53 = v53 | (((unsigned int) v4) ^ 0x8307b00du);
    v53 ^= v53 >> 10;
    v53 = (v53 << 9) | (v53 >> 23);
    v7 = v7 ^ ((unsigned long) v53);
  }
  unsigned long v57 = v10 * v17;
  return (((((((v56 + (v57 >> 32)) + ((uint64_t) v42)) + ((uint64_t) v1)) - ((uint64_t) v2)) ^ ((uint64_t) v4)) - ((uint64_t) v6)) + ((uint64_t) v7)) ^ ((uint64_t) v8);
}

