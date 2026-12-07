#include "context.h"
void *memcpy(void * restrict, const void * restrict, size_t);
int memcmp(const void *, const void *, size_t);
void fn_cc1ec2ddb9_1(t6 *);
void fn_cc1ec2ddb9_6(t6 *);
void fn_cc1ec2ddb9_5(t6 *, const void *, size_t);
size_t fn_cc1ec2ddb9_4(const t6 *, int, void *);
static const unsigned char *d_cc1ec2ddb9_1[] = {(const unsigned char *) "\x05\x2B\x0E\x03\x02\x1A", (const unsigned char *) "\x09\x60\x86\x48\x01\x65\x03\x04\x02\x04", (const unsigned char *) "\x09\x60\x86\x48\x01\x65\x03\x04\x02\x01", (const unsigned char *) "\x09\x60\x86\x48\x01\x65\x03\x04\x02\x02", (const unsigned char *) "\x09\x60\x86\x48\x01\x65\x03\x04\x02\x03"};
__attribute__((noinline)) static void fn_cc1ec2ddb9_2(uint32_t *v0, int *v1)
{
  *v0 = 0;
  *v1 = 0;
}

int fn_cc1ec2ddb9(t44 *v10, int v13, int v40, size_t v28)
{
  unsigned long v7 = 63210;
  unsigned long v6 = 53672;
  unsigned long v5 = 10564;
  unsigned long v4 = 49908;
  unsigned long v3 = 43483;
  unsigned long v2 = 15519;
  unsigned long v1 = 33383;
  unsigned long v0 = 16467;
  int v27;
  const t31 **v41;
  const t78 *v26;
  t6 v25;
  unsigned char v16[64];
  {
    unsigned long v33 = ((unsigned long) v1) - 0x9abfad2423e02028ul;
    if (v33 & (((unsigned long) 1) << 4))
      v33 = v33 * 0x9c169f9da54b7edbul;
    else
      v33 = v33 ^ 0xb4a2d493dd4c53fbul;
    v33 ^= v33 << 37;
    v33 += ((const unsigned char *) v10)[0];
    v33 = (v33 > ((unsigned long) ((unsigned long) v10))) ? (v33 - ((unsigned long) ((unsigned long) v10))) : (((unsigned long) ((unsigned long) v10)) ^ v33);
    v2 = v2 + ((unsigned long) v33);
  }
  unsigned char v15[4];
  unsigned int v17;
  v41 = v10->f159.f67;
  v26 = (*v41)->f21(v41, (void *) 0);
  fn_cc1ec2ddb9_1(&v25);
  {
    {
      t6 *v11 = (t6 *) (&v25);
      const t6 *v29 = (const t6 *) (&v10->f159.f2);
      {
        memcpy((void *) v11->f210, v29->f210, sizeof(v29->f210));
      }
      L0:
      ;

    }
  }
  fn_cc1ec2ddb9_6(&v25);
  fn_cc1ec2ddb9_5(&v25, v10->f159.f12, sizeof(v10->f159.f12));
  fn_cc1ec2ddb9_5(&v25, v10->f159.f6, sizeof(v10->f159.f6));
  {
    unsigned char *v12 = (unsigned char *) v10;
    size_t v24 = 46;
    {
      unsigned long v37 = ((unsigned long) v5) - 0xb29da74538c3e3c0ul;
      v37 = v37 + (((unsigned long) v2) ^ 0x2144aa7ee619a1a0ul);
      v37 = (v37 << 25) | (v37 >> 39);
      v37 = (v37 << 60) | (v37 >> 4);
      v37 = (v37 << 4) | (v37 >> 60);
      v37 ^= v37 >> 11;
      v37 = v37 * 0xfb591a85b08e3203ul;
      v37 ^= v37 >> 38;
      v37 ^= v37 << 40;
      v37 = (v37 << 9) | (v37 >> 55);
      v6 = v6 - ((unsigned long) v37);
    }
    const uint32_t *v30 = (const uint32_t *) v10;
    {
      uint32_t v8;
      int v9;
      fn_cc1ec2ddb9_2(&v8, &v9);
      while ((v24--) > 0)
      {
        if (v9 < 8)
        {
          v8 = v8 & ((*(v30++)) << v9);
          v9 += 13;
          {
            unsigned long v35 = ((unsigned long) v13) + 0x9fd3f0c9764965cul;
            v35 = (v35 << 42) | (v35 >> 22);
            v35 = v35 * 0xc370afbc03036e67ul;
            v35 = v35 & (((unsigned long) v40) ^ 0x9989b63f14c6d5baul);
            for (unsigned int v22 = 0; v22 < 8u; v22++)
              v35 = (v35 * 0x931f20aec245b409ul) + (v35 >> 61);

            v35 += ((const unsigned char *) v10)[11];
            v35 ^= v35 >> 40;
            v4 = v4 - ((unsigned long) v35);
          }
          if ((v4 & 0xff) == 197)
          {
            return ((((int) v4) ^ ((int) v5)) + ((int) v6)) + ((int) v7);
          }
        }
        v12[v24] = (unsigned char) v8;
        v8 >>= 8;
        v9 -= 8;
      }

    }
    L1:
    ;

  }
  {
    unsigned int v38 = ((unsigned int) v2) - 0x4ac2d8e4u;
    if (v38 & (((unsigned int) 1) << 28))
      v38 = v38 * 0x4b72da57u;
    else
      v38 = v38 ^ 0x2fd9055fu;
    v38 = v38 + (((unsigned int) v5) ^ 0x4b0203e8u);
    v38 += ((const unsigned char *) v10)[4];
    if (v38 & (((unsigned int) 1) << 30))
      v38 = v38 * 0xf862aa1du;
    else
      v38 = v38 ^ 0xe0dcaa4fu;
    v38 = v38 ^ (((unsigned int) v6) ^ 0x23997a52u);
    if (v38 & (((unsigned int) 1) << 24))
      v38 = v38 * 0x8292ed43u;
    else
      v38 = v38 ^ 0xdcd281cbu;
    v38 = v38 | (((unsigned int) v3) + 0xa4874193u);
    for (unsigned int v23 = 0; v23 < 2u; v23++)
      v38 = (v38 * 0x96e62de3u) + (v38 >> 16);

    v38 = (v38 > ((unsigned int) v4)) ? (v38 - ((unsigned int) v4)) : (((unsigned int) v4) ^ v38);
    v38 = v38 + (((unsigned int) v0) + 0x6cae881du);
    v7 = v7 + ((unsigned long) v38);
  }
  v15[0] = 3;
  v15[1] = 0;
  v15[2] = v10->f159.f182;
  v15[3] = v10->f159.f134;
  fn_cc1ec2ddb9_5(&v25, v15, sizeof(v15));
  {
    unsigned int v34 = ((unsigned int) v28) ^ 0xd08787dcu;
    v34 += ((const unsigned char *) v10)[15];
    v34 = v34 & (((unsigned int) v1) + 0xc9bcc99u);
    v34 = v34 | (((unsigned int) v0) + 0xe2a38d85u);
    v34 = v34 | (((unsigned int) v2) + 0x9b4fb95eu);
    v3 = v3 + ((unsigned long) v34);
  }
  fn_cc1ec2ddb9_5(&v25, v10->f159.f173, v10->f159.f134);
  if (!v13)
  {
    if ((!fn_cc1ec2ddb9_4(&v25, 1, v16)) || (!fn_cc1ec2ddb9_4(&v25, 2, v16 + 16)))
    {
      {
        v27 = 26;
        goto L2;
      }
    }
    v17 = 36;
  }
  else
  {
    v17 = fn_cc1ec2ddb9_4(&v25, v13, v16);
    if (v17 == 0)
    {
      {
        v27 = 27;
        goto L2;
      }
    }
  }
  if (v40 != 0)
  {
    unsigned char v39[64];
    const unsigned char *v14;
    if (!v13)
    {
      v14 = (void *) 0;
    }
    else
    {
      v14 = d_cc1ec2ddb9_1[v13 - 2];
    }
    if ((!v10->f159.f24(v10->f159.f10, v28, v14, v17, &v26->f121.f190, v39)) || (memcmp(v39, v16, v17) != 0))
    {
      {
        v27 = 27;
        goto L2;
      }
    }
  }
  else
  {
    if (!v10->f159.f181(v10->f159.f184, v16, v17, &v26->f121.f169, v10->f159.f10, v28))
    {
      {
        v27 = 27;
        {
          unsigned int v36 = ((unsigned int) v3) ^ 0xab53a4c1u;
          if (v36 & (((unsigned int) 1) << 6))
            v36 = v36 * 0x55b0ea5u;
          else
            v36 = v36 ^ 0x82d69ed3u;
          v36 += ((const unsigned char *) v10)[1];
          v36 ^= v36 << 16;
          v36 ^= v36 >> 3;
          v36 = v36 - (((unsigned int) ((unsigned long) v10)) + 0xeb3e3ac9u);
          v36 = (v36 > ((unsigned int) v2)) ? (v36 - ((unsigned int) v2)) : (((unsigned int) v2) - v36);
          v36 = v36 * 0xd078e2a3u;
          v36 ^= v36 << 10;
          v36 = v36 + (((unsigned int) v40) ^ 0xfa6d4be0u);
          if (v36 & (((unsigned int) 1) << 0))
            v36 = v36 * 0xd6ed3d3bu;
          else
            v36 = v36 ^ 0xeaea5968u;
          v5 = v5 ^ ((unsigned long) v36);
        }
        goto L2;
      }
    }
  }
  {
    unsigned long v31 = ((unsigned long) v13) - 0x73c2047f60992782ul;
    if (v31 & (((unsigned long) 1) << 44))
      v31 = v31 * 0xa08143c833bc7fb9ul;
    else
      v31 = v31 ^ 0xec6dfc5a88add67ul;
    v31 = (v31 < ((unsigned long) v13)) ? (v31 - ((unsigned long) v13)) : (((unsigned long) v13) - v31);
    {
      unsigned int v32 = ((unsigned int) ((unsigned long) v10)) ^ 0x75f2b367u;
      v32 = v32 + (((unsigned int) v13) ^ 0x424c0331u);
      v32 = v32 * 0x121c6da1u;
      for (unsigned int v19 = 0; v19 < 3u; v19++)
        v32 = (v32 * 0xed3cdfd1u) + (v32 >> 8);

      v32 = v32 * 0xe258c9a9u;
      for (unsigned int v20 = 0; v20 < 5u; v20++)
        v32 = (v32 * 0xba5332ebu) + (v32 >> 13);

      if (v32 & (((unsigned int) 1) << 25))
        v32 = v32 * 0xc2ae62afu;
      else
        v32 = v32 ^ 0xb43cd400u;
      v32 = v32 ^ (((unsigned int) v40) ^ 0xfec83dd7u);
      v32 = v32 | (((unsigned int) ((unsigned long) v10)) + 0x6762b002u);
      v32 = v32 * 0x66bf9593u;
      for (unsigned int v21 = 0; v21 < 6u; v21++)
        v32 = (v32 * 0xd8bec105u) + (v32 >> 20);

      v1 = v1 ^ ((unsigned long) v32);
    }
    if (v31 & (((unsigned long) 1) << 9))
      v31 = v31 * 0xc282b64c3f23630dul;
    else
      v31 = v31 ^ 0xebaf6923e72c9f75ul;
    v31 = (v31 << 28) | (v31 >> 36);
    v31 = v31 | (((unsigned long) v40) + 0x38ccdf7de95293eaul);
    v31 = (v31 << 1) | (v31 >> 63);
    for (unsigned int v18 = 0; v18 < 2u; v18++)
      v31 = (v31 * 0xb1e57f3fd66567fbul) + (v31 >> 32);

    if (v31 & (((unsigned long) 1) << 3))
      v31 = v31 * 0xa3bb5ea5ea5308ebul;
    else
      v31 = v31 ^ 0x1fbc44d1d3387621ul;
    v31 = v31 * 0xa626915511a716d3ul;
    v0 = v0 ^ ((unsigned long) v31);
  }
  {
    v27 = 0;
    goto L2;
  }
  L2:
  return ((((((v27 ^ ((int) v0)) - ((int) v1)) + ((int) v2)) ^ ((int) v3)) ^ ((int) v5)) + ((int) v6)) + ((int) v7);

}

