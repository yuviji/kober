typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef int int32_t;
typedef long int64_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t NEQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return (q | (-q)) >> 31;
}

void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
static uint32_t be8_to_le30(uint32_t *dst, const unsigned char *src, size_t len)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    uint32_t b;
    b = src[len];
    if (acc_len < 22)
    {
      acc |= b << acc_len;
      acc_len += 8;
    }
    else
    {
      *(dst++) = (acc | (b << acc_len)) & 0x3FFFFFFF;
      acc = b >> (30 - acc_len);
      acc_len -= 22;
    }
  }

  return acc;
}

static void le30_to_be8(unsigned char *dst, size_t len, const uint32_t *src)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    if (acc_len < 8)
    {
      uint32_t w;
      w = *(src++);
      dst[len] = (unsigned char) (acc | (w << acc_len));
      acc = w >> (8 - acc_len);
      acc_len += 22;
    }
    else
    {
      dst[len] = (unsigned char) acc;
      acc >>= 8;
      acc_len -= 8;
    }
  }

}

static void mul9(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint64_t t[17];
  uint64_t cc;
  int i;
  t[0] = ((uint64_t) a[0]) * ((uint64_t) b[0]);
  t[1] = (((uint64_t) a[0]) * ((uint64_t) b[1])) + (((uint64_t) a[1]) * ((uint64_t) b[0]));
  t[2] = ((((uint64_t) a[0]) * ((uint64_t) b[2])) + (((uint64_t) a[1]) * ((uint64_t) b[1]))) + (((uint64_t) a[2]) * ((uint64_t) b[0]));
  t[3] = (((((uint64_t) a[0]) * ((uint64_t) b[3])) + (((uint64_t) a[1]) * ((uint64_t) b[2]))) + (((uint64_t) a[2]) * ((uint64_t) b[1]))) + (((uint64_t) a[3]) * ((uint64_t) b[0]));
  t[4] = ((((((uint64_t) a[0]) * ((uint64_t) b[4])) + (((uint64_t) a[1]) * ((uint64_t) b[3]))) + (((uint64_t) a[2]) * ((uint64_t) b[2]))) + (((uint64_t) a[3]) * ((uint64_t) b[1]))) + (((uint64_t) a[4]) * ((uint64_t) b[0]));
  t[5] = (((((((uint64_t) a[0]) * ((uint64_t) b[5])) + (((uint64_t) a[1]) * ((uint64_t) b[4]))) + (((uint64_t) a[2]) * ((uint64_t) b[3]))) + (((uint64_t) a[3]) * ((uint64_t) b[2]))) + (((uint64_t) a[4]) * ((uint64_t) b[1]))) + (((uint64_t) a[5]) * ((uint64_t) b[0]));
  t[6] = ((((((((uint64_t) a[0]) * ((uint64_t) b[6])) + (((uint64_t) a[1]) * ((uint64_t) b[5]))) + (((uint64_t) a[2]) * ((uint64_t) b[4]))) + (((uint64_t) a[3]) * ((uint64_t) b[3]))) + (((uint64_t) a[4]) * ((uint64_t) b[2]))) + (((uint64_t) a[5]) * ((uint64_t) b[1]))) + (((uint64_t) a[6]) * ((uint64_t) b[0]));
  t[7] = (((((((((uint64_t) a[0]) * ((uint64_t) b[7])) + (((uint64_t) a[1]) * ((uint64_t) b[6]))) + (((uint64_t) a[2]) * ((uint64_t) b[5]))) + (((uint64_t) a[3]) * ((uint64_t) b[4]))) + (((uint64_t) a[4]) * ((uint64_t) b[3]))) + (((uint64_t) a[5]) * ((uint64_t) b[2]))) + (((uint64_t) a[6]) * ((uint64_t) b[1]))) + (((uint64_t) a[7]) * ((uint64_t) b[0]));
  t[8] = ((((((((((uint64_t) a[0]) * ((uint64_t) b[8])) + (((uint64_t) a[1]) * ((uint64_t) b[7]))) + (((uint64_t) a[2]) * ((uint64_t) b[6]))) + (((uint64_t) a[3]) * ((uint64_t) b[5]))) + (((uint64_t) a[4]) * ((uint64_t) b[4]))) + (((uint64_t) a[5]) * ((uint64_t) b[3]))) + (((uint64_t) a[6]) * ((uint64_t) b[2]))) + (((uint64_t) a[7]) * ((uint64_t) b[1]))) + (((uint64_t) a[8]) * ((uint64_t) b[0]));
  t[9] = (((((((((uint64_t) a[1]) * ((uint64_t) b[8])) + (((uint64_t) a[2]) * ((uint64_t) b[7]))) + (((uint64_t) a[3]) * ((uint64_t) b[6]))) + (((uint64_t) a[4]) * ((uint64_t) b[5]))) + (((uint64_t) a[5]) * ((uint64_t) b[4]))) + (((uint64_t) a[6]) * ((uint64_t) b[3]))) + (((uint64_t) a[7]) * ((uint64_t) b[2]))) + (((uint64_t) a[8]) * ((uint64_t) b[1]));
  t[10] = ((((((((uint64_t) a[2]) * ((uint64_t) b[8])) + (((uint64_t) a[3]) * ((uint64_t) b[7]))) + (((uint64_t) a[4]) * ((uint64_t) b[6]))) + (((uint64_t) a[5]) * ((uint64_t) b[5]))) + (((uint64_t) a[6]) * ((uint64_t) b[4]))) + (((uint64_t) a[7]) * ((uint64_t) b[3]))) + (((uint64_t) a[8]) * ((uint64_t) b[2]));
  t[11] = (((((((uint64_t) a[3]) * ((uint64_t) b[8])) + (((uint64_t) a[4]) * ((uint64_t) b[7]))) + (((uint64_t) a[5]) * ((uint64_t) b[6]))) + (((uint64_t) a[6]) * ((uint64_t) b[5]))) + (((uint64_t) a[7]) * ((uint64_t) b[4]))) + (((uint64_t) a[8]) * ((uint64_t) b[3]));
  t[12] = ((((((uint64_t) a[4]) * ((uint64_t) b[8])) + (((uint64_t) a[5]) * ((uint64_t) b[7]))) + (((uint64_t) a[6]) * ((uint64_t) b[6]))) + (((uint64_t) a[7]) * ((uint64_t) b[5]))) + (((uint64_t) a[8]) * ((uint64_t) b[4]));
  t[13] = (((((uint64_t) a[5]) * ((uint64_t) b[8])) + (((uint64_t) a[6]) * ((uint64_t) b[7]))) + (((uint64_t) a[7]) * ((uint64_t) b[6]))) + (((uint64_t) a[8]) * ((uint64_t) b[5]));
  t[14] = ((((uint64_t) a[6]) * ((uint64_t) b[8])) + (((uint64_t) a[7]) * ((uint64_t) b[7]))) + (((uint64_t) a[8]) * ((uint64_t) b[6]));
  t[15] = (((uint64_t) a[7]) * ((uint64_t) b[8])) + (((uint64_t) a[8]) * ((uint64_t) b[7]));
  t[16] = ((uint64_t) a[8]) * ((uint64_t) b[8]);
  cc = 0;
  for (i = 0; i < 17; i++)
  {
    uint64_t w;
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  d[17] = (uint32_t) cc;
}

static void square9(uint32_t *d, const uint32_t *a)
{
  uint64_t t[17];
  uint64_t cc;
  int i;
  t[0] = ((uint64_t) a[0]) * ((uint64_t) a[0]);
  t[1] = (((uint64_t) a[0]) * ((uint64_t) a[1])) << 1;
  t[2] = (((uint64_t) a[1]) * ((uint64_t) a[1])) + ((((uint64_t) a[0]) * ((uint64_t) a[2])) << 1);
  t[3] = ((((uint64_t) a[0]) * ((uint64_t) a[3])) + (((uint64_t) a[1]) * ((uint64_t) a[2]))) << 1;
  t[4] = (((uint64_t) a[2]) * ((uint64_t) a[2])) + (((((uint64_t) a[0]) * ((uint64_t) a[4])) + (((uint64_t) a[1]) * ((uint64_t) a[3]))) << 1);
  t[5] = (((((uint64_t) a[0]) * ((uint64_t) a[5])) + (((uint64_t) a[1]) * ((uint64_t) a[4]))) + (((uint64_t) a[2]) * ((uint64_t) a[3]))) << 1;
  t[6] = (((uint64_t) a[3]) * ((uint64_t) a[3])) + ((((((uint64_t) a[0]) * ((uint64_t) a[6])) + (((uint64_t) a[1]) * ((uint64_t) a[5]))) + (((uint64_t) a[2]) * ((uint64_t) a[4]))) << 1);
  t[7] = ((((((uint64_t) a[0]) * ((uint64_t) a[7])) + (((uint64_t) a[1]) * ((uint64_t) a[6]))) + (((uint64_t) a[2]) * ((uint64_t) a[5]))) + (((uint64_t) a[3]) * ((uint64_t) a[4]))) << 1;
  t[8] = (((uint64_t) a[4]) * ((uint64_t) a[4])) + (((((((uint64_t) a[0]) * ((uint64_t) a[8])) + (((uint64_t) a[1]) * ((uint64_t) a[7]))) + (((uint64_t) a[2]) * ((uint64_t) a[6]))) + (((uint64_t) a[3]) * ((uint64_t) a[5]))) << 1);
  t[9] = ((((((uint64_t) a[1]) * ((uint64_t) a[8])) + (((uint64_t) a[2]) * ((uint64_t) a[7]))) + (((uint64_t) a[3]) * ((uint64_t) a[6]))) + (((uint64_t) a[4]) * ((uint64_t) a[5]))) << 1;
  t[10] = (((uint64_t) a[5]) * ((uint64_t) a[5])) + ((((((uint64_t) a[2]) * ((uint64_t) a[8])) + (((uint64_t) a[3]) * ((uint64_t) a[7]))) + (((uint64_t) a[4]) * ((uint64_t) a[6]))) << 1);
  t[11] = (((((uint64_t) a[3]) * ((uint64_t) a[8])) + (((uint64_t) a[4]) * ((uint64_t) a[7]))) + (((uint64_t) a[5]) * ((uint64_t) a[6]))) << 1;
  t[12] = (((uint64_t) a[6]) * ((uint64_t) a[6])) + (((((uint64_t) a[4]) * ((uint64_t) a[8])) + (((uint64_t) a[5]) * ((uint64_t) a[7]))) << 1);
  t[13] = ((((uint64_t) a[5]) * ((uint64_t) a[8])) + (((uint64_t) a[6]) * ((uint64_t) a[7]))) << 1;
  t[14] = (((uint64_t) a[7]) * ((uint64_t) a[7])) + ((((uint64_t) a[6]) * ((uint64_t) a[8])) << 1);
  t[15] = (((uint64_t) a[7]) * ((uint64_t) a[8])) << 1;
  t[16] = ((uint64_t) a[8]) * ((uint64_t) a[8]);
  cc = 0;
  for (i = 0; i < 17; i++)
  {
    uint64_t w;
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  d[17] = (uint32_t) cc;
}

static const uint32_t F256[] = {0x3FFFFFFF, 0x3FFFFFFF, 0x3FFFFFFF, 0x0000003F, 0x00000000, 0x00000000, 0x00001000, 0x3FFFC000, 0x0000FFFF};
static const uint32_t P256_B[] = {0x27D2604B, 0x2F38F0F8, 0x053B0F63, 0x0741AC33, 0x1886BC65, 0x2EF555DA, 0x293E7B3E, 0x0D762A8E, 0x00005AC6};
static void add_f256(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t w;
  uint32_t cc;
  int i;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    w = (a[i] + b[i]) + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

  w >>= 16;
  d[8] &= 0xFFFF;
  d[3] -= w << 6;
  d[6] -= w << 12;
  d[7] += w << 14;
  cc = w;
  for (i = 0; i < 9; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = (*((int32_t *) (&w))) >> 30;
  }

}

static void sub_f256(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t w;
  uint32_t cc;
  int i;
  w = (a[0] - b[0]) - 0x00002;
  d[0] = w & 0x3FFFFFFF;
  w = (a[1] - b[1]) + ((*((int32_t *) (&w))) >> 30);
  d[1] = w & 0x3FFFFFFF;
  w = (a[2] - b[2]) + ((*((int32_t *) (&w))) >> 30);
  d[2] = w & 0x3FFFFFFF;
  w = ((a[3] - b[3]) + ((*((int32_t *) (&w))) >> 30)) + 0x00080;
  d[3] = w & 0x3FFFFFFF;
  w = (a[4] - b[4]) + ((*((int32_t *) (&w))) >> 30);
  d[4] = w & 0x3FFFFFFF;
  w = (a[5] - b[5]) + ((*((int32_t *) (&w))) >> 30);
  d[5] = w & 0x3FFFFFFF;
  w = ((a[6] - b[6]) + ((*((int32_t *) (&w))) >> 30)) + 0x02000;
  d[6] = w & 0x3FFFFFFF;
  w = ((a[7] - b[7]) + ((*((int32_t *) (&w))) >> 30)) - 0x08000;
  d[7] = w & 0x3FFFFFFF;
  w = ((a[8] - b[8]) + ((*((int32_t *) (&w))) >> 30)) + 0x20000;
  d[8] = w & 0xFFFF;
  w >>= 16;
  d[8] &= 0xFFFF;
  d[3] -= w << 6;
  d[6] -= w << 12;
  d[7] += w << 14;
  cc = w;
  for (i = 0; i < 9; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = (*((int32_t *) (&w))) >> 30;
  }

}

static void mul_f256(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[18];
  uint64_t s[18];
  uint64_t cc;
  uint64_t x;
  uint32_t z;
  uint32_t c;
  int i;
  mul9(t, a, b);
  for (i = 0; i < 18; i++)
  {
    s[i] = t[i];
  }

  for (i = 17; i >= 9; i--)
  {
    uint64_t y;
    y = s[i];
    s[i - 1] += (*((int64_t *) (&y))) >> 2;
    s[i - 2] += (y << 28) & 0x3FFFFFFF;
    s[i - 2] -= (*((int64_t *) (&y))) >> 4;
    s[i - 3] -= (y << 26) & 0x3FFFFFFF;
    s[i - 5] -= (*((int64_t *) (&y))) >> 10;
    s[i - 6] -= (y << 20) & 0x3FFFFFFF;
    s[i - 8] += (*((int64_t *) (&y))) >> 16;
    s[i - 9] += (y << 14) & 0x3FFFFFFF;
  }

  cc = 0;
  for (i = 0; i < 9; i++)
  {
    x = s[i] + cc;
    d[i] = ((uint32_t) x) & 0x3FFFFFFF;
    cc = (*((int64_t *) (&x))) >> 30;
  }

  cc = (*((int64_t *) (&x))) >> 16;
  d[8] &= 0xFFFF;
  z = (uint32_t) cc;
  d[3] -= z << 6;
  d[6] -= (z << 12) & 0x3FFFFFFF;
  d[7] -= (*((int32_t *) (&z))) >> 18;
  d[7] += (z << 14) & 0x3FFFFFFF;
  d[8] += (*((int32_t *) (&z))) >> 16;
  c = z >> 31;
  d[0] -= c;
  d[3] += c << 6;
  d[6] += c << 12;
  d[7] -= c << 14;
  d[8] += c << 16;
  for (i = 0; i < 9; i++)
  {
    uint32_t w;
    w = d[i] + z;
    d[i] = w & 0x3FFFFFFF;
    z = (*((int32_t *) (&w))) >> 30;
  }

}

static void square_f256(uint32_t *d, const uint32_t *a)
{
  uint32_t t[18];
  uint64_t s[18];
  uint64_t cc;
  uint64_t x;
  uint32_t z;
  uint32_t c;
  int i;
  square9(t, a);
  for (i = 0; i < 18; i++)
  {
    s[i] = t[i];
  }

  for (i = 17; i >= 9; i--)
  {
    uint64_t y;
    y = s[i];
    s[i - 1] += (*((int64_t *) (&y))) >> 2;
    s[i - 2] += (y << 28) & 0x3FFFFFFF;
    s[i - 2] -= (*((int64_t *) (&y))) >> 4;
    s[i - 3] -= (y << 26) & 0x3FFFFFFF;
    s[i - 5] -= (*((int64_t *) (&y))) >> 10;
    s[i - 6] -= (y << 20) & 0x3FFFFFFF;
    s[i - 8] += (*((int64_t *) (&y))) >> 16;
    s[i - 9] += (y << 14) & 0x3FFFFFFF;
  }

  cc = 0;
  for (i = 0; i < 9; i++)
  {
    x = s[i] + cc;
    d[i] = ((uint32_t) x) & 0x3FFFFFFF;
    cc = (*((int64_t *) (&x))) >> 30;
  }

  cc = (*((int64_t *) (&x))) >> 16;
  d[8] &= 0xFFFF;
  z = (uint32_t) cc;
  d[3] -= z << 6;
  d[6] -= (z << 12) & 0x3FFFFFFF;
  d[7] -= (*((int32_t *) (&z))) >> 18;
  d[7] += (z << 14) & 0x3FFFFFFF;
  d[8] += (*((int32_t *) (&z))) >> 16;
  c = z >> 31;
  d[0] -= c;
  d[3] += c << 6;
  d[6] += c << 12;
  d[7] -= c << 14;
  d[8] += c << 16;
  for (i = 0; i < 9; i++)
  {
    uint32_t w;
    w = d[i] + z;
    d[i] = w & 0x3FFFFFFF;
    z = (*((int32_t *) (&w))) >> 30;
  }

}

static uint32_t reduce_final_f256(uint32_t *d)
{
  uint32_t t[9];
  uint32_t cc;
  int i;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    uint32_t w;
    w = (d[i] - F256[i]) - cc;
    cc = w >> 31;
    t[i] = w & 0x3FFFFFFF;
  }

  cc ^= 1;
  br_ccopy(cc, d, t, sizeof(t));
  return cc;
}

typedef struct 
{
  uint32_t x[9];
  uint32_t y[9];
  uint32_t z[9];
} p256_jacobian;
static void p256_to_affine(p256_jacobian *P)
{
  uint32_t t1[9];
  uint32_t t2[9];
  int i;
  memcpy(t1, P->z, sizeof(P->z));
  for (i = 0; i < 30; i++)
  {
    square_f256(t1, t1);
    mul_f256(t1, t1, P->z);
  }

  memcpy(t2, P->z, sizeof(P->z));
  for (i = 1; i < 256; i++)
  {
    square_f256(t2, t2);
    switch (i)
    {
      case 31:

      case 190:

      case 221:

      case 252:
        mul_f256(t2, t2, t1);
        break;

      case 63:

      case 253:

      case 255:
        mul_f256(t2, t2, P->z);
        break;

    }

  }

  mul_f256(t1, t2, t2);
  mul_f256(P->x, t1, P->x);
  mul_f256(t1, t1, t2);
  mul_f256(P->y, t1, P->y);
  reduce_final_f256(P->x);
  reduce_final_f256(P->y);
  mul_f256(P->z, P->z, t2);
  reduce_final_f256(P->z);
}

static void p256_double(p256_jacobian *Q)
{
  uint32_t t1[9];
  uint32_t t2[9];
  uint32_t t3[9];
  uint32_t t4[9];
  square_f256(t1, Q->z);
  add_f256(t2, Q->x, t1);
  sub_f256(t1, Q->x, t1);
  mul_f256(t3, t1, t2);
  add_f256(t1, t3, t3);
  add_f256(t1, t3, t1);
  square_f256(t3, Q->y);
  add_f256(t3, t3, t3);
  mul_f256(t2, Q->x, t3);
  add_f256(t2, t2, t2);
  square_f256(Q->x, t1);
  sub_f256(Q->x, Q->x, t2);
  sub_f256(Q->x, Q->x, t2);
  mul_f256(t4, Q->y, Q->z);
  add_f256(Q->z, t4, t4);
  sub_f256(t2, t2, Q->x);
  mul_f256(Q->y, t1, t2);
  square_f256(t4, t3);
  add_f256(t4, t4, t4);
  sub_f256(Q->y, Q->y, t4);
}

static uint32_t p256_add(p256_jacobian *P1, const p256_jacobian *P2)
{
  uint32_t t1[9];
  uint32_t t2[9];
  uint32_t t3[9];
  uint32_t t4[9];
  uint32_t t5[9];
  uint32_t t6[9];
  uint32_t t7[9];
  uint32_t ret;
  int i;
  square_f256(t3, P2->z);
  mul_f256(t1, P1->x, t3);
  mul_f256(t4, P2->z, t3);
  mul_f256(t3, P1->y, t4);
  square_f256(t4, P1->z);
  mul_f256(t2, P2->x, t4);
  mul_f256(t5, P1->z, t4);
  mul_f256(t4, P2->y, t5);
  sub_f256(t2, t2, t1);
  sub_f256(t4, t4, t3);
  reduce_final_f256(t4);
  ret = 0;
  for (i = 0; i < 9; i++)
  {
    ret |= t4[i];
  }

  ret = (ret | (-ret)) >> 31;
  square_f256(t7, t2);
  mul_f256(t6, t1, t7);
  mul_f256(t5, t7, t2);
  square_f256(P1->x, t4);
  sub_f256(P1->x, P1->x, t5);
  sub_f256(P1->x, P1->x, t6);
  sub_f256(P1->x, P1->x, t6);
  sub_f256(t6, t6, P1->x);
  mul_f256(P1->y, t4, t6);
  mul_f256(t1, t5, t3);
  sub_f256(P1->y, P1->y, t1);
  mul_f256(t1, P1->z, P2->z);
  mul_f256(P1->z, t1, t2);
  return ret;
}

static uint32_t p256_decode(p256_jacobian *P, const void *src, size_t len)
{
  const unsigned char *buf;
  uint32_t tx[9];
  uint32_t ty[9];
  uint32_t t1[9];
  uint32_t t2[9];
  uint32_t bad;
  int i;
  if (len != 65)
  {
    return 0;
  }
  buf = src;
  bad = NEQ(buf[0], 0x04);
  tx[8] = be8_to_le30(tx, buf + 1, 32);
  ty[8] = be8_to_le30(ty, buf + 33, 32);
  bad |= reduce_final_f256(tx);
  bad |= reduce_final_f256(ty);
  square_f256(t1, tx);
  mul_f256(t1, tx, t1);
  square_f256(t2, ty);
  sub_f256(t1, t1, tx);
  sub_f256(t1, t1, tx);
  sub_f256(t1, t1, tx);
  add_f256(t1, t1, P256_B);
  sub_f256(t1, t1, t2);
  reduce_final_f256(t1);
  for (i = 0; i < 9; i++)
  {
    bad |= t1[i];
  }

  memcpy(P->x, tx, sizeof(tx));
  memcpy(P->y, ty, sizeof(ty));
  memset(P->z, 0, sizeof(P->z));
  P->z[0] = 1;
  return NEQ(bad, 0) ^ 1;
}

static void p256_encode(void *dst, const p256_jacobian *P)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = 0x04;
  le30_to_be8(buf + 1, 32, P->x);
  le30_to_be8(buf + 33, 32, P->y);
}

static void p256_mul(p256_jacobian *P, const unsigned char *x, size_t xlen)
{
  uint32_t qz;
  p256_jacobian P2;
  p256_jacobian P3;
  p256_jacobian Q;
  p256_jacobian T;
  p256_jacobian U;
  P2 = *P;
  p256_double(&P2);
  P3 = *P;
  p256_add(&P3, &P2);
  memset(&Q, 0, sizeof(Q));
  qz = 1;
  while ((xlen--) > 0)
  {
    int k;
    for (k = 6; k >= 0; k -= 2)
    {
      uint32_t bits;
      uint32_t bnz;
      p256_double(&Q);
      p256_double(&Q);
      T = *P;
      U = Q;
      bits = ((*x) >> k) & ((uint32_t) 3);
      bnz = NEQ(bits, 0);
      br_ccopy(EQ(bits, 2), &T, &P2, sizeof(T));
      br_ccopy(EQ(bits, 3), &T, &P3, sizeof(T));
      p256_add(&U, &T);
      br_ccopy(bnz & qz, &Q, &T, sizeof(Q));
      br_ccopy(bnz & (~qz), &Q, &U, sizeof(Q));
      qz &= ~bnz;
    }

    x++;
  }

  *P = Q;
}

uint32_t api_mul(unsigned char *G, size_t Glen, const unsigned char *x, size_t xlen, int curve)
{
  uint32_t r;
  p256_jacobian P;
  (void) curve;
  r = p256_decode(&P, G, Glen);
  p256_mul(&P, x, xlen);
  if (Glen >= 65)
  {
    p256_to_affine(&P);
    p256_encode(G, &P);
  }
  return r;
}

