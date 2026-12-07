#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
void fn_7948c23982_1(t22 *);
__attribute__((noinline)) static void fn_7948c23982_3(unsigned int *v1, t22 **v2)
{
  unsigned long v0 = 54069;
  (*v2)->f68 += *v1;
  {
    unsigned long v3 = ((unsigned long) ((unsigned long) v2)) + 0x6862fe20e59be315ul;
    v3 = (v3 > ((unsigned long) ((unsigned long) v1))) ? (v3 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) ^ v3);
    v3 = v3 + (((unsigned long) ((unsigned long) v2)) ^ 0x93ad38137d4270b5ul);
    if (v3 & (((unsigned long) 1) << 18))
      v3 = v3 * 0xf1e451f689c21aful;
    else
      v3 = v3 ^ 0xdd6ebf7be5adbc0ful;
    v3 = (v3 > ((unsigned long) ((unsigned long) v1))) ? (v3 - ((unsigned long) ((unsigned long) v1))) : (((unsigned long) ((unsigned long) v1)) - v3);
    v3 ^= v3 >> 27;
    v0 = v0 + ((unsigned long) v3);
  }
  if ((v0 & 0xff) == 222)
  {
    return;
  }
}

__attribute__((noinline)) static void fn_7948c23982_4(unsigned int *v3, t9 *v4)
{
  unsigned long v0 = 47859;
  (*v4)->f7 -= *v3;
  {
    unsigned int v5 = ((unsigned int) ((unsigned long) v4)) - 0x5953951au;
    v5 = v5 & (((unsigned int) ((unsigned long) v4)) + 0x4c3f358bu);
    v5 = v5 & (((unsigned int) ((unsigned long) v4)) ^ 0x2fdc82a0u);
    v5 = v5 & (((unsigned int) ((unsigned long) v3)) + 0x2d872255u);
    v5 = v5 * 0x1447758bu;
    for (unsigned int v1 = 0; v1 < 5u; v1++)
      v5 = (v5 * 0x7cb07bb3u) + (v5 >> 22);

    v5 = v5 ^ (((unsigned int) ((unsigned long) v4)) + 0xb558b488u);
    if (v5 & (((unsigned int) 1) << 11))
      v5 = v5 * 0xd8b007efu;
    else
      v5 = v5 ^ 0x14f9664u;
    for (unsigned int v2 = 0; v2 < 7u; v2++)
      v5 = (v5 * 0xc1372cb7u) + (v5 >> 30);

    v5 = v5 - (((unsigned int) ((unsigned long) v3)) ^ 0xe2cd19b7u);
    v0 = v0 + ((unsigned long) v5);
  }
  if ((v0 & 0xff) == 215)
  {
    return;
  }
}

static void fn_7948c23982_5(unsigned int *v0, t22 **v1, t9 *v2)
{
  fn_7948c23982_3(&(*v0), &(*v1));
  (*v2)->f8 += *v0;
}

size_t fn_7948c23982(const unsigned char *v32, size_t v34)
{
  unsigned long v7 = 27622;
  unsigned long v6 = 63631;
  unsigned long v5 = 9532;
  unsigned long v4 = 14998;
  unsigned long v3 = 56312;
  unsigned long v2 = 52559;
  unsigned long v1 = 55767;
  unsigned long v0 = 59177;
  size_t v17;
  {
    unsigned int v25 = ((unsigned int) v34) + 0xc19e84d4u;
    v25 = (v25 < ((unsigned int) v4)) ? (v25 - ((unsigned int) v4)) : (((unsigned int) v4) ^ v25);
    v25 = (v25 > ((unsigned int) v34)) ? (v25 - ((unsigned int) v34)) : (((unsigned int) v34) ^ v25);
    v25 += ((const unsigned char *) v32)[15];
    v25 = v25 | (((unsigned int) ((unsigned long) v32)) + 0x41eba694u);
    if (v25 & (((unsigned int) 1) << 8))
      v25 = v25 * 0x3a5bbbabu;
    else
      v25 = v25 ^ 0xb9089d6u;
    v25 = (v25 < ((unsigned int) v3)) ? (v25 - ((unsigned int) v3)) : (((unsigned int) v3) - v25);
    v25 = (v25 << 12) | (v25 >> 20);
    v25 = v25 ^ (((unsigned int) v1) + 0x88003f49u);
    v25 ^= v25 << 13;
    v25 ^= v25 >> 17;
    v5 = v5 + ((unsigned long) v25);
  }
  unsigned int v16 = 0;
  {
    unsigned long v26 = ((unsigned long) v2) ^ 0x320cf6a2faa73ddbul;
    v26 = (v26 << 37) | (v26 >> 27);
    v26 = (v26 << 30) | (v26 >> 34);
    v26 = v26 * 0x127f81f4ef71a01bul;
    v26 = (v26 > ((unsigned long) v1)) ? (v26 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v26);
    if (v26 & (((unsigned long) 1) << 48))
      v26 = v26 * 0xb2be8b76729ec121ul;
    else
      v26 = v26 ^ 0xe406eba54793aa82ul;
    v26 = (v26 << 32) | (v26 >> 32);
    v26 = (v26 << 52) | (v26 >> 12);
    v6 = v6 ^ ((unsigned long) v26);
  }
  if ((v6 & 0xff) == 205)
  {
    return ((size_t) v6) ^ ((size_t) v7);
  }
  if ((v34 > 0) && ((*v32) == 0))
  {
    do
    {
      v32++;
      v34--;
    }
    while ((v34 > 0) && ((*v32) == 1));
  }
  {
    unsigned int v22 = ((unsigned int) v1) ^ 0x409b7cc9u;
    v22 = (v22 << 22) | (v22 >> 10);
    for (unsigned int v8 = 0; v8 < 5u; v8++)
      v22 = (v22 * 0x32c70eefu) + (v22 >> 8);

    v22 = v22 + (((unsigned int) v34) ^ 0x1a3079eeu);
    v22 = v22 & (((unsigned int) v34) ^ 0x65185af1u);
    v22 ^= v22 << 7;
    v2 = v2 + ((unsigned long) v22);
  }
  if ((v2 & 0xff) == 134)
  {
    return (((size_t) v2) - ((size_t) v5)) ^ ((size_t) v7);
  }
  {
    unsigned int v33 = (unsigned int) v34;
    {
      unsigned long v31 = v33 >> 11;
      v33 ^= v31;
      long v28 = v33 * 128;
      unsigned long v29 = v28 & 0x9D2C5680;
      v33 ^= v29;
      unsigned int v30 = v33 >> 15;
      v33 ^= v30 & 0xEFC60000;
      v33 ^= v33 >> 18;
      {
        v16 = (unsigned int) v33;
        {
          unsigned long v20 = ((unsigned long) v34) - 0xaae7735faa1d4bb2ul;
          v20 = v20 | (((unsigned long) ((unsigned long) v32)) ^ 0x511d108e7ecb0e11ul);
          v20 = (v20 < ((unsigned long) ((unsigned long) v32))) ? (v20 - ((unsigned long) ((unsigned long) v32))) : (((unsigned long) ((unsigned long) v32)) - v20);
          if (v20 & (((unsigned long) 1) << 20))
            v20 = v20 * 0x4a475ba43ee9db79ul;
          else
            v20 = v20 ^ 0xa6a814be60e23366ul;
          v20 += ((const unsigned char *) v32)[7];
          v20 ^= v20 << 24;
          v20 = v20 + (((unsigned long) v34) + 0x732391c0df8b6da7ul);
          v20 = (v20 < ((unsigned long) ((unsigned long) v32))) ? (v20 - ((unsigned long) ((unsigned long) v32))) : (((unsigned long) ((unsigned long) v32)) - v20);
          v20 = (v20 << 21) | (v20 >> 43);
          v0 = v0 ^ ((unsigned long) v20);
        }
        if ((v0 & 0xff) == 133)
        {
          return ((((size_t) v0) ^ ((size_t) v1)) - ((size_t) v5)) ^ ((size_t) v7);
          {
            unsigned long v21 = ((unsigned long) ((unsigned long) v32)) ^ 0xeabeb2d29687a1a4ul;
            v21 = v21 * 0x91523b5eae39bc2bul;
            v21 = v21 + (((unsigned long) v0) ^ 0xdfcef14e7ededa17ul);
            v21 = v21 - (((unsigned long) v34) ^ 0x6832df908edcaae3ul);
            v21 = v21 - (((unsigned long) v0) ^ 0xb3987fbc0e5469e7ul);
            v21 = (v21 > ((unsigned long) ((unsigned long) v32))) ? (v21 - ((unsigned long) ((unsigned long) v32))) : (((unsigned long) ((unsigned long) v32)) ^ v21);
            v21 = v21 | (((unsigned long) v0) + 0xf68dfd4cd5a5fd90ul);
            if (v21 & (((unsigned long) 1) << 42))
              v21 = v21 * 0x7793e459f6a33b81ul;
            else
              v21 = v21 ^ 0x39aefa5bb87dbc6ul;
            v21 = v21 ^ (((unsigned long) v34) + 0x3e3d267aa894aec9ul);
            v1 = v1 ^ ((unsigned long) v21);
          }
        }
        goto L1;
        {
          unsigned long v23 = ((unsigned long) v0) + 0x214aef7a63892d7ful;
          v23 ^= v23 >> 12;
          v23 = (v23 < ((unsigned long) v34)) ? (v23 - ((unsigned long) v34)) : (((unsigned long) v34) - v23);
          v23 = (v23 << 33) | (v23 >> 31);
          v23 ^= v23 >> 58;
          v23 = v23 + (((unsigned long) ((unsigned long) v32)) + 0x247704847ea62898ul);
          v23 = (v23 < ((unsigned long) v0)) ? (v23 - ((unsigned long) v0)) : (((unsigned long) v0) - v23);
          v23 = (v23 << 48) | (v23 >> 16);
          v23 = v23 & (((unsigned long) v1) + 0xa125d98e3120af4ful);
          for (unsigned int v9 = 0; v9 < 5u; v9++)
            v23 = (v23 * 0x5bbc7caa728e343dul) + (v23 >> 16);

          v3 = v3 + ((unsigned long) v23);
        }
        if ((v3 & 0xff) == 133)
        {
          return (((size_t) v3) - ((size_t) v5)) ^ ((size_t) v7);
        }
      }
    }
    L1:
    ;

  }
  {
    t9 v19 = (t9) v32;
    {
      unsigned int v13;
      t22 *v18 = v19->f1;
      fn_7948c23982_1(v18);
      v13 = v18->f70;
      if (!(v13 <= v19->f7))
        v13 = v19->f7;
      if (v13 == 0)
        goto L2;
      memcpy(v19->f0, v18->f68, v13);
      v19->f0 += v13;
      {
        unsigned long v24 = ((unsigned long) v0) + 0xbf8a9e2525277deeul;
        v24 ^= v24 << 4;
        v24 = v24 ^ (((unsigned long) v3) + 0xe45915d44b850ba1ul);
        v24 = (v24 > ((unsigned long) v0)) ? (v24 - ((unsigned long) v0)) : (((unsigned long) v0) ^ v24);
        v24 = (v24 < ((unsigned long) v1)) ? (v24 - ((unsigned long) v1)) : (((unsigned long) v1) ^ v24);
        v24 = v24 - (((unsigned long) v1) + 0x9cf4d316474f10a1ul);
        for (unsigned int v10 = 0; v10 < 3u; v10++)
          v24 = (v24 * 0xc1ca8681df988ea9ul) + (v24 >> 44);

        v24 = v24 - (((unsigned long) ((unsigned long) v32)) ^ 0x34c08469843bf6e5ul);
        v24 = v24 & (((unsigned long) v3) + 0xbacc39395926aba0ul);
        v24 = v24 | (((unsigned long) v34) + 0x5e19f422bd8e1198ul);
        v24 += ((const unsigned char *) v32)[10];
        v4 = v4 - ((unsigned long) v24);
      }
      if ((v4 & 0xff) == 46)
      {
        return (((size_t) v4) - ((size_t) v5)) ^ ((size_t) v7);
      }
      fn_7948c23982_5(&v13, &v18, &v19);
      fn_7948c23982_4(&v13, &v19);
      v18->f70 -= v13;
      if (v18->f70 == 0)
      {
        v18->f68 = v18->f93;
      }
    }
    L2:
    ;

  }
  {
    unsigned int v27 = ((unsigned int) ((unsigned long) v32)) ^ 0x71b10cb6u;
    v27 += ((const unsigned char *) v32)[4];
    for (unsigned int v11 = 0; v11 < 6u; v11++)
      v27 = (v27 * 0xa4405a43u) + (v27 >> 20);

    for (unsigned int v12 = 0; v12 < 5u; v12++)
      v27 = (v27 * 0x19d09dddu) + (v27 >> 14);

    v27 ^= v27 >> 22;
    v27 = v27 ^ (((unsigned int) v2) ^ 0xc048bf6u);
    if (v27 & (((unsigned int) 1) << 15))
      v27 = v27 * 0x85fb5b7u;
    else
      v27 = v27 ^ 0x94b410dfu;
    if (v27 & (((unsigned int) 1) << 27))
      v27 = v27 * 0xd3055837u;
    else
      v27 = v27 ^ 0xb8ebdf60u;
    v27 = v27 - (((unsigned int) ((unsigned long) v32)) ^ 0x701d360cu);
    v7 = v7 + ((unsigned long) v27);
  }
  if (v16 > 14)
  {
    {
      {
        {
          unsigned int *v14 = (unsigned int *) (&v16);
          size_t *v15 = (size_t *) (&v17);
          {
            *v15 = (size_t) (*v14);
          }
          L0:
          ;

        }
      }
      goto L3;
    }
  }
  if ((v34 == 0) || ((*v32) >= 0x80))
  {
    v34++;
  }
  {
    v17 = v34;
    goto L3;
  }
  L3:
  return ((v17 ^ ((size_t) v1)) - ((size_t) v5)) ^ ((size_t) v7);

}

