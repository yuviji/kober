#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
void fn_6da3c25db2_1(t46 *, void *, size_t);
void fn_6da3c25db2_2(t79 *, int, const void *, size_t);
static void fn_6da3c25db2_3(const t59 **v1, size_t *v2, const unsigned char **v3)
{
  unsigned long v0 = 42970;
  *v3 = (*v1)->f67.f69.f48;
  {
    unsigned long v4 = ((unsigned long) ((unsigned long) v3)) ^ 0xb48c0372ae6e0646ul;
    v4 += ((const unsigned char *) v2)[2];
    v4 = (v4 < ((unsigned long) ((unsigned long) v1))) ? (v4 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) ^ v4);
    v4 = (v4 << 46) | (v4 >> 18);
    v4 = (v4 << 31) | (v4 >> 33);
    v4 = v4 - (((unsigned long) ((unsigned long) v3)) + 0xc0db8bef67ccd9ful);
    v0 = v0 ^ ((unsigned long) v4);
  }
  if ((v0 & 0xff) == 18)
  {
    return;
  }
  *v2 = (*v1)->f67.f69.f49;
}

int fn_6da3c25db2(t80 *v7, unsigned int v9, int v24)
{
  unsigned long v6 = 49239;
  unsigned long v5 = 57607;
  unsigned long v4 = 21031;
  unsigned long v3 = 29497;
  unsigned long v2 = 5414;
  unsigned long v1 = 48629;
  unsigned long v0 = 55987;
  int v8;
  unsigned char v16[66];
  unsigned char v21[133];
  const unsigned char *v19;
  const unsigned char *v23;
  size_t v10;
  size_t v18;
  size_t v22;
  size_t v38;
  size_t v37;
  unsigned char v17;
  if (v9)
  {
    v8 = v7->f206.f132;
    v23 = v7->f206.f133;
    v22 = v7->f206.f134;
  }
  else
  {
    const t60 **v36;
    const t59 *v20;
    v36 = v7->f206.f152;
    v20 = (*v36)->f70(v36, (void *) 0);
    v8 = v20->f67.f69.f56;
    fn_6da3c25db2_3(&v20, &v22, &v23);
  }
  if ((v7->f206.f178->f59 & (((uint32_t) 1) << v8)) == 0)
  {
    {
      unsigned int v32 = ((unsigned int) v1) + 0xdb6cf2e0u;
      if (v32 & (((unsigned int) 1) << 19))
        v32 = v32 * 0x9a81ff5du;
      else
        v32 = v32 ^ 0xf0ed9c94u;
      v32 = v32 - (((unsigned int) v3) + 0x8df67ea9u);
      v32 = v32 * 0x75ac82ebu;
      for (unsigned int v15 = 0; v15 < 6u; v15++)
        v32 = (v32 * 0xc7931e85u) + (v32 >> 26);

      v6 = v6 - ((unsigned long) v32);
    }
    if ((v6 & 0xff) == 111)
    {
      return (int) v6;
    }
    return ((((-26) ^ ((int) v0)) ^ ((int) v2)) ^ ((int) v3)) - ((int) v5);
  }
  {
    unsigned int v31 = ((unsigned int) v4) - 0x82f9182u;
    v31 = v31 & (((unsigned int) v3) ^ 0x44910e4bu);
    v31 ^= v31 << 17;
    if (v31 & (((unsigned int) 1) << 5))
      v31 = v31 * 0x4a8ef9e5u;
    else
      v31 = v31 ^ 0xf9d08ae4u;
    v31 = v31 + (((unsigned int) v0) + 0xdb5446fau);
    v31 += ((const unsigned char *) v7)[1];
    v31 = (v31 > ((unsigned int) v2)) ? (v31 - ((unsigned int) v2)) : (((unsigned int) v2) - v31);
    v31 ^= v31 >> 20;
    v5 = v5 - ((unsigned long) v31);
  }
  v19 = v7->f206.f178->f61(v8, &v18);
  v17 = 0xFF;
  while (v17 >= v19[0])
  {
    v17 = v17 >> 1;
  }

  fn_6da3c25db2_1(&v7->f206.f121, v16, v18);
  v16[0] &= v17;
  v16[v18 - 1] |= 0x01;
  v7->f206.f178->f60(v8, &v10);
  if (v22 != v10)
  {
    return ((((-26) ^ ((int) v0)) ^ ((int) v2)) ^ ((int) v3)) - ((int) v5);
  }
  memcpy(v21, v23, v10);
  if (!v7->f206.f178->f63(v21, v10, v16, v18, v8))
  {
    {
      unsigned int v30 = ((unsigned int) v24) + 0xd4a29a0du;
      v30 = v30 - (((unsigned int) v9) ^ 0x4e2c10ffu);
      v30 ^= v30 >> 4;
      v30 = v30 - (((unsigned int) v9) ^ 0xca139775u);
      v30 = v30 ^ (((unsigned int) v9) + 0x7e8c28b8u);
      v30 ^= v30 << 27;
      v30 += ((const unsigned char *) v7)[4];
      v30 = v30 * 0x70238c03u;
      v30 = v30 * 0x6a6d72fbu;
      v30 = (v30 > ((unsigned int) v2)) ? (v30 - ((unsigned int) v2)) : (((unsigned int) v2) ^ v30);
      for (unsigned int v14 = 0; v14 < 8u; v14++)
        v30 = (v30 * 0xd73e69efu) + (v30 >> 24);

      v4 = v4 - ((unsigned long) v30);
    }
    if ((v4 & 0xff) == 191)
    {
      return ((int) v4) - ((int) v5);
    }
    {
      unsigned long v29 = ((unsigned long) v9) + 0xd0ee33b0e34d59baul;
      v29 = v29 + (((unsigned long) v2) ^ 0xa876049186acc205ul);
      v29 = (v29 << 10) | (v29 >> 54);
      v29 = v29 & (((unsigned long) v9) ^ 0xaa3e27728c355247ul);
      v29 = v29 ^ (((unsigned long) v1) + 0x11fa862aa82aa52eul);
      if (v29 & (((unsigned long) 1) << 40))
        v29 = v29 * 0x4fcb37f67308bfa9ul;
      else
        v29 = v29 ^ 0x601fed9f0165d6e7ul;
      v29 = v29 * 0xcef1057271c0ab7ful;
      v29 += ((const unsigned char *) v7)[4];
      v29 = v29 * 0xcda1b97ca5bbf927ul;
      v3 = v3 - ((unsigned long) v29);
    }
    return ((((-26) ^ ((int) v0)) ^ ((int) v2)) ^ ((int) v3)) - ((int) v5);
  }
  v38 = v7->f206.f178->f62(v8, &v37);
  {
    uint32_t *v25 = (uint32_t *) v7;
    {
      int v11;
      {
        {
          unsigned int v26 = ((unsigned int) v9) + 0x21e7811fu;
          v26 += ((const unsigned char *) v7)[8];
          v26 ^= v26 >> 29;
          v26 = (v26 << 8) | (v26 >> 24);
          v26 ^= v26 >> 2;
          v26 += ((const unsigned char *) v7)[11];
          v26 = v26 - (((unsigned int) v9) + 0x6d92e726u);
          v26 = (v26 << 17) | (v26 >> 15);
          v0 = v0 + ((unsigned long) v26);
        }
        v11 = 0;
        while (!(v11 >= 10))
        {
          {
            unsigned long v27 = ((unsigned long) v9) + 0xf0d51d9c33425b2ul;
            v27 = (v27 << 21) | (v27 >> 43);
            v27 = v27 * 0x22cd1ff04f3fb54dul;
            v27 = (v27 < ((unsigned long) v0)) ? (v27 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v27);
            v27 = (v27 << 9) | (v27 >> 55);
            v27 = v27 + (((unsigned long) v0) ^ 0xe61818d4ded65deul);
            v27 = v27 | (((unsigned long) v9) + 0xeed757d9220410bul);
            v1 = v1 ^ ((unsigned long) v27);
          }
          if ((v1 & 0xff) == 146)
          {
            return ((((int) v1) ^ ((int) v2)) ^ ((int) v3)) - ((int) v5);
          }
          uint64_t v35;
          v35 = v25[v11];
          unsigned int v33 = (v35 & 0xFC000000) >> 2;
          unsigned long v34 = v35 & 0x101;
          v25[v11] = (((((v34 | ((v35 & 0x00003F00) << 2)) | ((v35 & 0x0000C000) << 6)) | ((v35 & 0x000F0000) << 4)) | ((v35 & 0x00F00000) >> 3)) | ((v35 & 0x03000000) << 6)) | v33;
          v11++;
        }

      }
    }
    L0:
    ;

  }
  fn_6da3c25db2_2(&v7->f206, v24, v21 + v38, v37);
  v7->f206.f178->f64(v21, v16, v18, v8);
  memcpy(v7->f206.f141, v21, v10);
  {
    unsigned long v28 = ((unsigned long) v1) + 0x832cbfb807c5b7ul;
    v28 ^= v28 >> 16;
    if (v28 & (((unsigned long) 1) << 46))
      v28 = v28 * 0x9f896cd38614af03ul;
    else
      v28 = v28 ^ 0xd4466639405332faul;
    v28 = (v28 < ((unsigned long) v9)) ? (v28 - ((unsigned long) v9)) : (((unsigned long) v9) - v28);
    v28 = (v28 << 62) | (v28 >> 2);
    if (v28 & (((unsigned long) 1) << 43))
      v28 = v28 * 0x59b3df1947436abul;
    else
      v28 = v28 ^ 0x45e4d9f4f05753beul;
    v28 ^= v28 << 28;
    for (unsigned int v12 = 0; v12 < 8u; v12++)
      v28 = (v28 * 0x568697ed75400f01ul) + (v28 >> 25);

    for (unsigned int v13 = 0; v13 < 2u; v13++)
      v28 = (v28 * 0xb452c8eb882ccf8bul) + (v28 >> 20);

    v28 = v28 - (((unsigned long) v1) ^ 0xac44e80a29865ab3ul);
    v2 = v2 - ((unsigned long) v28);
  }
  return (((((int) v10) ^ ((int) v0)) ^ ((int) v2)) ^ ((int) v3)) - ((int) v5);
}

