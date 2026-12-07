#include "context.h"
static void fn_22737f0d35_1(uint64_t *v0, uint64_t *v1, uint64_t *v2)
{
  *v0 |= (*v0) >> 8;
  *v1 |= (*v1) >> 8;
  *v2 |= (*v2) >> 8;
}

void fn_22737f0d35(unsigned char *v8, unsigned int v9, const uint32_t *v12)
{
  unsigned long v6 = 64238;
  unsigned long v5 = 53727;
  unsigned long v4 = 33664;
  unsigned long v3 = 22788;
  unsigned long v2 = 26570;
  unsigned long v1 = 37113;
  uint32_t v0;
  long v7;
  {
    unsigned int v17 = ((unsigned int) ((unsigned long) v8)) ^ 0x9c936980u;
    v17 += ((const unsigned char *) v8)[14];
    if (v17 & (((unsigned int) 1) << 1))
      v17 = v17 * 0x16318a8bu;
    else
      v17 = v17 ^ 0xf2dc606u;
    if (v17 & (((unsigned int) 1) << 25))
      v17 = v17 * 0x6b9ac777u;
    else
      v17 = v17 ^ 0x6840452eu;
    v17 = v17 - (((unsigned int) v4) + 0xdc0d2487u);
    if (v17 & (((unsigned int) 1) << 12))
      v17 = v17 * 0xb2fbc075u;
    else
      v17 = v17 ^ 0x6b86ad96u;
    v5 = v5 - ((unsigned long) v17);
  }
  if ((v5 & 0xff) == 203)
  {
    return;
  }
  v0 = 0;
  {
    unsigned int v14 = ((unsigned int) ((unsigned long) v12)) - 0xffc9db00u;
    v14 = (v14 << 10) | (v14 >> 22);
    v14 = v14 & (((unsigned int) v9) + 0xd11c5ac5u);
    v14 = (v14 << 31) | (v14 >> 1);
    v14 = (v14 < ((unsigned int) v1)) ? (v14 - ((unsigned int) v1)) : (((unsigned int) v1) ^ v14);
    v14 = v14 ^ (((unsigned int) ((unsigned long) v8)) ^ 0x907710dbu);
    v2 = v2 ^ ((unsigned long) v14);
  }
  if ((v2 & 0xff) == 99)
  {
    return;
  }
  {
    uint32_t *v21 = (uint32_t *) v12;
    uint64_t v10 = 1;
    uint32_t v11 = 7;
    {
      uint64_t v22;
      uint64_t v23;
      uint64_t v24;
      uint64_t v25;
      v22 = v10 & ((uint64_t) 0x00FF00FF00FF00FF);
      v23 = v11 & ((uint64_t) 0x00FF00FF00FF00FF);
      v24 = (v10 >> 8) & ((uint64_t) 0x00FF00FF00FF00FF);
      v25 = (v11 >> 8) & ((uint64_t) 0x00FF00FF00FF00FF);
      long v19 = v22 << 8;
      v22 |= v19;
      fn_22737f0d35_1(&v23, &v24, &v25);
      v22 &= (uint64_t) 0x0000FFFF0000FFFF;
      v24 &= (uint64_t) 0x0000FFFF0000FFFF;
      v23 = v23 & ((uint64_t) 0x0000FFFF0000FFFF);
      v25 = v25 & ((uint64_t) 0x0000FFFF0000FFFF);
      v21[0] = ((uint32_t) v22) | ((uint32_t) (v22 >> 16));
      v21[1] = ((uint32_t) v23) | ((uint32_t) (v23 >> 16));
      {
        unsigned long v18 = ((unsigned long) ((unsigned long) v12)) - 0xb10fbaca68650dfbul;
        v18 = v18 * 0x98c6ed1013d4a7d9ul;
        v18 = v18 * 0x4e0869e3b9c9fd25ul;
        if (v18 & (((unsigned long) 1) << 10))
          v18 = v18 * 0xe2547602ca163d39ul;
        else
          v18 = v18 ^ 0x8a81cbd817927356ul;
        v18 = (v18 < ((unsigned long) v3)) ? (v18 - ((unsigned long) v3)) : (((unsigned long) v3) ^ v18);
        v18 = v18 * 0xb1824c9f285d1417ul;
        v18 = v18 + (((unsigned long) v4) + 0xd2557975773910ceul);
        v18 = v18 * 0x7538758ebd3e54a5ul;
        v6 = v6 ^ ((unsigned long) v18);
      }
      if ((v6 & 0xff) == 139)
      {
        return;
      }
      v21[2] = ((uint32_t) v24) | ((uint32_t) (v24 >> 16));
      v21[3] = ((uint32_t) v25) | ((uint32_t) (v25 >> 16));
    }
    L0:
    ;

  }
  {
    unsigned long v13 = ((unsigned long) ((unsigned long) v8)) ^ 0x3cb1dcf8cb123469ul;
    v13 = (v13 << 29) | (v13 >> 35);
    if (v13 & (((unsigned long) 1) << 27))
      v13 = v13 * 0xd0314320eaa9d2e7ul;
    else
      v13 = v13 ^ 0xf01bb9bb11f40110ul;
    v13 = v13 * 0xdd6ba82c96648d8dul;
    v13 = (v13 < ((unsigned long) v9)) ? (v13 - ((unsigned long) v9)) : (((unsigned long) v9) ^ v13);
    v13 = v13 - (((unsigned long) ((unsigned long) v12)) + 0x22e416f10d1db64cul);
    v1 = v1 + ((unsigned long) v13);
  }
  {
    unsigned long v15 = ((unsigned long) ((unsigned long) v8)) - 0x64a0ac257e477078ul;
    v15 ^= v15 << 54;
    if (v15 & (((unsigned long) 1) << 45))
      v15 = v15 * 0x6fc08db8a64ebd9dul;
    else
      v15 = v15 ^ 0xc4106ff9cfb7570eul;
    v15 ^= v15 << 37;
    if (v15 & (((unsigned long) 1) << 43))
      v15 = v15 * 0x936f541128977311ul;
    else
      v15 = v15 ^ 0xd0c5046e48b7e16cul;
    v15 ^= v15 << 54;
    v15 = v15 | (((unsigned long) ((unsigned long) v12)) + 0xbb7db49eb81f521ful);
    v15 = v15 | (((unsigned long) ((unsigned long) v12)) + 0x7da943dc64d5e0a8ul);
    v3 = v3 + ((unsigned long) v15);
  }
  if ((v3 & 0xff) == 186)
  {
    return;
  }
  if ((v1 & 0xff) == 97)
  {
    return;
  }
  v7 = 0;
  while ((v9--) > 0)
  {
    if (!(!(v7 < 7)))
    {
      uint32_t v20;
      v20 = *(v12++);
      v8[v9] = (unsigned char) (v0 | (v20 << v7));
      v0 = v20 << (8 - v7);
      v7 += 22;
      {
        unsigned long v16 = ((unsigned long) ((unsigned long) v8)) ^ 0x81b5d050bb918232ul;
        if (v16 & (((unsigned long) 1) << 21))
          v16 = v16 * 0x6541de80e16e1d31ul;
        else
          v16 = v16 ^ 0x3d3cccc9a3099d28ul;
        v16 = v16 | (((unsigned long) v1) + 0xe431402bdf9cb450ul);
        v16 ^= v16 << 14;
        if (v16 & (((unsigned long) 1) << 25))
          v16 = v16 * 0x7d140b6de22101a3ul;
        else
          v16 = v16 ^ 0xa529596699962a5ful;
        if (v16 & (((unsigned long) 1) << 39))
          v16 = v16 * 0x1dc54127f00213ebul;
        else
          v16 = v16 ^ 0xb9962d56e449d38bul;
        if (v16 & (((unsigned long) 1) << 61))
          v16 = v16 * 0x3ea75430218ec2e7ul;
        else
          v16 = v16 ^ 0x8cba89f35a2a4ae0ul;
        v16 = v16 ^ (((unsigned long) v2) ^ 0xd9d32241a48f2f74ul);
        v16 = (v16 < ((unsigned long) ((unsigned long) v8))) ? (v16 - ((unsigned long) ((unsigned long) v8))) : (((unsigned long) ((unsigned long) v8)) - v16);
        v16 += ((const unsigned char *) v8)[12];
        v16 = v16 ^ (((unsigned long) ((unsigned long) v12)) ^ 0xeafa10452861900dul);
        v4 = v4 ^ ((unsigned long) v16);
      }
      if ((v4 & 0xff) == 202)
      {
        return;
      }
    }
    else
    {
      v8[v9] = (unsigned char) v0;
      v0 >>= 8;
      v7 -= 8;
    }
  }

}

