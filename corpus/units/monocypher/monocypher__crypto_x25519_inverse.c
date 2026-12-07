typedef unsigned long size_t;
typedef int int32_t;
typedef long int64_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
int crypto_verify32(const uint8_t a[32], const uint8_t b[32]);
void crypto_wipe(void *secret, size_t size);
void crypto_eddsa_trim_scalar(uint8_t out[32], const uint8_t in[32]);
typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t i32;
typedef int64_t i64;
typedef uint64_t u64;
static u32 load24_le(const u8 s[3])
{
  return ((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16);
}

static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

static void store32_le(u8 out[4], u32 in)
{
  out[0] = in & 0xff;
  out[1] = (in >> 8) & 0xff;
  out[2] = (in >> 16) & 0xff;
  out[3] = (in >> 24) & 0xff;
}

static void load32_le_buf(u32 *dst, const u8 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    dst[i] = load32_le(src + (i * 4));
  }

}

static void store32_le_buf(u8 *dst, const u32 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    store32_le(dst + (i * 4), src[i]);
  }

}

typedef i32 fe[10];
static const fe sqrtm1 = {-32595792, -7943725, 9377950, 3500415, 12389472, -272473, -25146209, -2005654, 326686, 11406482};
static void fe_0(fe h)
{
  for (size_t _i_ = 0; _i_ < 10; _i_++)
    h[_i_] = 0;

}

static void fe_1(fe h)
{
  h[0] = 1;
  for (size_t _i_ = 0; _i_ < 9; _i_++)
    (h + 1)[_i_] = 0;

}

static void fe_copy(fe h, const fe f)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = f[i];

}

static void fe_neg(fe h, const fe f)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = -f[i];

}

static void fe_add(fe h, const fe f, const fe g)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = f[i] + g[i];

}

static void fe_sub(fe h, const fe f, const fe g)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = f[i] - g[i];

}

static void fe_cswap(fe f, fe g, int b)
{
  i32 mask = -b;
  for (size_t i = 0; i < 10; i++)
  {
    i32 x = (f[i] ^ g[i]) & mask;
    f[i] = f[i] ^ x;
    g[i] = g[i] ^ x;
  }

}

static void fe_ccopy(fe f, const fe g, int b)
{
  i32 mask = -b;
  for (size_t i = 0; i < 10; i++)
  {
    i32 x = (f[i] ^ g[i]) & mask;
    f[i] = f[i] ^ x;
  }

}

static void fe_frombytes_mask(fe h, const u8 s[32], unsigned int nb_mask)
{
  u32 mask = 0xffffff >> nb_mask;
  i64 t0 = load32_le(s);
  i64 t1 = load24_le(s + 4) << 6;
  i64 t2 = load24_le(s + 7) << 5;
  i64 t3 = load24_le(s + 10) << 3;
  i64 t4 = load24_le(s + 13) << 2;
  i64 t5 = load32_le(s + 16);
  i64 t6 = load24_le(s + 20) << 7;
  i64 t7 = load24_le(s + 23) << 5;
  i64 t8 = load24_le(s + 26) << 4;
  i64 t9 = (load24_le(s + 29) & mask) << 2;
  i64 c;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t1 + (((i64) 1) << 24)) >> 25;
  t1 -= c * (((i64) 1) << 25);
  t2 += c;
  c = (t5 + (((i64) 1) << 24)) >> 25;
  t5 -= c * (((i64) 1) << 25);
  t6 += c;
  c = (t2 + (((i64) 1) << 25)) >> 26;
  t2 -= c * (((i64) 1) << 26);
  t3 += c;
  c = (t6 + (((i64) 1) << 25)) >> 26;
  t6 -= c * (((i64) 1) << 26);
  t7 += c;
  c = (t3 + (((i64) 1) << 24)) >> 25;
  t3 -= c * (((i64) 1) << 25);
  t4 += c;
  c = (t7 + (((i64) 1) << 24)) >> 25;
  t7 -= c * (((i64) 1) << 25);
  t8 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t8 + (((i64) 1) << 25)) >> 26;
  t8 -= c * (((i64) 1) << 26);
  t9 += c;
  c = (t9 + (((i64) 1) << 24)) >> 25;
  t9 -= c * (((i64) 1) << 25);
  t0 += c * 19;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  h[0] = (i32) t0;
  h[1] = (i32) t1;
  h[2] = (i32) t2;
  h[3] = (i32) t3;
  h[4] = (i32) t4;
  h[5] = (i32) t5;
  h[6] = (i32) t6;
  h[7] = (i32) t7;
  h[8] = (i32) t8;
  h[9] = (i32) t9;
}

static void fe_frombytes(fe h, const u8 s[32])
{
  fe_frombytes_mask(h, s, 1);
}

static void fe_tobytes(u8 s[32], const fe h)
{
  i32 t[10];
  for (size_t _i_ = 0; _i_ < 10; _i_++)
    t[_i_] = h[_i_];

  i32 q = ((19 * t[9]) + (((i32) 1) << 24)) >> 25;
  for (size_t i = 0; i < 5; i++)
  {
    q += t[2 * i];
    q >>= 26;
    q += t[(2 * i) + 1];
    q >>= 25;
  }

  q *= 19;
  for (size_t i = 0; i < 5; i++)
  {
    t[i * 2] += q;
    q = t[i * 2] >> 26;
    t[i * 2] -= q * (((i32) 1) << 26);
    t[(i * 2) + 1] += q;
    q = t[(i * 2) + 1] >> 25;
    t[(i * 2) + 1] -= q * (((i32) 1) << 25);
  }

  store32_le(s + 0, (((u32) t[0]) >> 0) | (((u32) t[1]) << 26));
  store32_le(s + 4, (((u32) t[1]) >> 6) | (((u32) t[2]) << 19));
  store32_le(s + 8, (((u32) t[2]) >> 13) | (((u32) t[3]) << 13));
  store32_le(s + 12, (((u32) t[3]) >> 19) | (((u32) t[4]) << 6));
  store32_le(s + 16, (((u32) t[5]) >> 0) | (((u32) t[6]) << 25));
  store32_le(s + 20, (((u32) t[6]) >> 7) | (((u32) t[7]) << 19));
  store32_le(s + 24, (((u32) t[7]) >> 13) | (((u32) t[8]) << 12));
  store32_le(s + 28, (((u32) t[8]) >> 20) | (((u32) t[9]) << 6));
  crypto_wipe(t, sizeof(t));
}

static void fe_mul_small(fe h, const fe f, i32 g)
{
  i64 t0 = f[0] * ((i64) g);
  i64 t1 = f[1] * ((i64) g);
  i64 t2 = f[2] * ((i64) g);
  i64 t3 = f[3] * ((i64) g);
  i64 t4 = f[4] * ((i64) g);
  i64 t5 = f[5] * ((i64) g);
  i64 t6 = f[6] * ((i64) g);
  i64 t7 = f[7] * ((i64) g);
  i64 t8 = f[8] * ((i64) g);
  i64 t9 = f[9] * ((i64) g);
  i64 c;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t1 + (((i64) 1) << 24)) >> 25;
  t1 -= c * (((i64) 1) << 25);
  t2 += c;
  c = (t5 + (((i64) 1) << 24)) >> 25;
  t5 -= c * (((i64) 1) << 25);
  t6 += c;
  c = (t2 + (((i64) 1) << 25)) >> 26;
  t2 -= c * (((i64) 1) << 26);
  t3 += c;
  c = (t6 + (((i64) 1) << 25)) >> 26;
  t6 -= c * (((i64) 1) << 26);
  t7 += c;
  c = (t3 + (((i64) 1) << 24)) >> 25;
  t3 -= c * (((i64) 1) << 25);
  t4 += c;
  c = (t7 + (((i64) 1) << 24)) >> 25;
  t7 -= c * (((i64) 1) << 25);
  t8 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t8 + (((i64) 1) << 25)) >> 26;
  t8 -= c * (((i64) 1) << 26);
  t9 += c;
  c = (t9 + (((i64) 1) << 24)) >> 25;
  t9 -= c * (((i64) 1) << 25);
  t0 += c * 19;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  h[0] = (i32) t0;
  h[1] = (i32) t1;
  h[2] = (i32) t2;
  h[3] = (i32) t3;
  h[4] = (i32) t4;
  h[5] = (i32) t5;
  h[6] = (i32) t6;
  h[7] = (i32) t7;
  h[8] = (i32) t8;
  h[9] = (i32) t9;
}

static void fe_mul(fe h, const fe f, const fe g)
{
  i32 f0 = f[0];
  i32 f1 = f[1];
  i32 f2 = f[2];
  i32 f3 = f[3];
  i32 f4 = f[4];
  i32 f5 = f[5];
  i32 f6 = f[6];
  i32 f7 = f[7];
  i32 f8 = f[8];
  i32 f9 = f[9];
  i32 g0 = g[0];
  i32 g1 = g[1];
  i32 g2 = g[2];
  i32 g3 = g[3];
  i32 g4 = g[4];
  i32 g5 = g[5];
  i32 g6 = g[6];
  i32 g7 = g[7];
  i32 g8 = g[8];
  i32 g9 = g[9];
  i32 F1 = f1 * 2;
  i32 F3 = f3 * 2;
  i32 F5 = f5 * 2;
  i32 F7 = f7 * 2;
  i32 F9 = f9 * 2;
  i32 G1 = g1 * 19;
  i32 G2 = g2 * 19;
  i32 G3 = g3 * 19;
  i32 G4 = g4 * 19;
  i32 G5 = g5 * 19;
  i32 G6 = g6 * 19;
  i32 G7 = g7 * 19;
  i32 G8 = g8 * 19;
  i32 G9 = g9 * 19;
  i64 t0 = (((((((((f0 * ((i64) g0)) + (F1 * ((i64) G9))) + (f2 * ((i64) G8))) + (F3 * ((i64) G7))) + (f4 * ((i64) G6))) + (F5 * ((i64) G5))) + (f6 * ((i64) G4))) + (F7 * ((i64) G3))) + (f8 * ((i64) G2))) + (F9 * ((i64) G1));
  i64 t1 = (((((((((f0 * ((i64) g1)) + (f1 * ((i64) g0))) + (f2 * ((i64) G9))) + (f3 * ((i64) G8))) + (f4 * ((i64) G7))) + (f5 * ((i64) G6))) + (f6 * ((i64) G5))) + (f7 * ((i64) G4))) + (f8 * ((i64) G3))) + (f9 * ((i64) G2));
  i64 t2 = (((((((((f0 * ((i64) g2)) + (F1 * ((i64) g1))) + (f2 * ((i64) g0))) + (F3 * ((i64) G9))) + (f4 * ((i64) G8))) + (F5 * ((i64) G7))) + (f6 * ((i64) G6))) + (F7 * ((i64) G5))) + (f8 * ((i64) G4))) + (F9 * ((i64) G3));
  i64 t3 = (((((((((f0 * ((i64) g3)) + (f1 * ((i64) g2))) + (f2 * ((i64) g1))) + (f3 * ((i64) g0))) + (f4 * ((i64) G9))) + (f5 * ((i64) G8))) + (f6 * ((i64) G7))) + (f7 * ((i64) G6))) + (f8 * ((i64) G5))) + (f9 * ((i64) G4));
  i64 t4 = (((((((((f0 * ((i64) g4)) + (F1 * ((i64) g3))) + (f2 * ((i64) g2))) + (F3 * ((i64) g1))) + (f4 * ((i64) g0))) + (F5 * ((i64) G9))) + (f6 * ((i64) G8))) + (F7 * ((i64) G7))) + (f8 * ((i64) G6))) + (F9 * ((i64) G5));
  i64 t5 = (((((((((f0 * ((i64) g5)) + (f1 * ((i64) g4))) + (f2 * ((i64) g3))) + (f3 * ((i64) g2))) + (f4 * ((i64) g1))) + (f5 * ((i64) g0))) + (f6 * ((i64) G9))) + (f7 * ((i64) G8))) + (f8 * ((i64) G7))) + (f9 * ((i64) G6));
  i64 t6 = (((((((((f0 * ((i64) g6)) + (F1 * ((i64) g5))) + (f2 * ((i64) g4))) + (F3 * ((i64) g3))) + (f4 * ((i64) g2))) + (F5 * ((i64) g1))) + (f6 * ((i64) g0))) + (F7 * ((i64) G9))) + (f8 * ((i64) G8))) + (F9 * ((i64) G7));
  i64 t7 = (((((((((f0 * ((i64) g7)) + (f1 * ((i64) g6))) + (f2 * ((i64) g5))) + (f3 * ((i64) g4))) + (f4 * ((i64) g3))) + (f5 * ((i64) g2))) + (f6 * ((i64) g1))) + (f7 * ((i64) g0))) + (f8 * ((i64) G9))) + (f9 * ((i64) G8));
  i64 t8 = (((((((((f0 * ((i64) g8)) + (F1 * ((i64) g7))) + (f2 * ((i64) g6))) + (F3 * ((i64) g5))) + (f4 * ((i64) g4))) + (F5 * ((i64) g3))) + (f6 * ((i64) g2))) + (F7 * ((i64) g1))) + (f8 * ((i64) g0))) + (F9 * ((i64) G9));
  i64 t9 = (((((((((f0 * ((i64) g9)) + (f1 * ((i64) g8))) + (f2 * ((i64) g7))) + (f3 * ((i64) g6))) + (f4 * ((i64) g5))) + (f5 * ((i64) g4))) + (f6 * ((i64) g3))) + (f7 * ((i64) g2))) + (f8 * ((i64) g1))) + (f9 * ((i64) g0));
  i64 c;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t1 + (((i64) 1) << 24)) >> 25;
  t1 -= c * (((i64) 1) << 25);
  t2 += c;
  c = (t5 + (((i64) 1) << 24)) >> 25;
  t5 -= c * (((i64) 1) << 25);
  t6 += c;
  c = (t2 + (((i64) 1) << 25)) >> 26;
  t2 -= c * (((i64) 1) << 26);
  t3 += c;
  c = (t6 + (((i64) 1) << 25)) >> 26;
  t6 -= c * (((i64) 1) << 26);
  t7 += c;
  c = (t3 + (((i64) 1) << 24)) >> 25;
  t3 -= c * (((i64) 1) << 25);
  t4 += c;
  c = (t7 + (((i64) 1) << 24)) >> 25;
  t7 -= c * (((i64) 1) << 25);
  t8 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t8 + (((i64) 1) << 25)) >> 26;
  t8 -= c * (((i64) 1) << 26);
  t9 += c;
  c = (t9 + (((i64) 1) << 24)) >> 25;
  t9 -= c * (((i64) 1) << 25);
  t0 += c * 19;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  h[0] = (i32) t0;
  h[1] = (i32) t1;
  h[2] = (i32) t2;
  h[3] = (i32) t3;
  h[4] = (i32) t4;
  h[5] = (i32) t5;
  h[6] = (i32) t6;
  h[7] = (i32) t7;
  h[8] = (i32) t8;
  h[9] = (i32) t9;
}

static void fe_sq(fe h, const fe f)
{
  i32 f0 = f[0];
  i32 f1 = f[1];
  i32 f2 = f[2];
  i32 f3 = f[3];
  i32 f4 = f[4];
  i32 f5 = f[5];
  i32 f6 = f[6];
  i32 f7 = f[7];
  i32 f8 = f[8];
  i32 f9 = f[9];
  i32 f0_2 = f0 * 2;
  i32 f1_2 = f1 * 2;
  i32 f2_2 = f2 * 2;
  i32 f3_2 = f3 * 2;
  i32 f4_2 = f4 * 2;
  i32 f5_2 = f5 * 2;
  i32 f6_2 = f6 * 2;
  i32 f7_2 = f7 * 2;
  i32 f5_38 = f5 * 38;
  i32 f6_19 = f6 * 19;
  i32 f7_38 = f7 * 38;
  i32 f8_19 = f8 * 19;
  i32 f9_38 = f9 * 38;
  i64 t0 = (((((f0 * ((i64) f0)) + (f1_2 * ((i64) f9_38))) + (f2_2 * ((i64) f8_19))) + (f3_2 * ((i64) f7_38))) + (f4_2 * ((i64) f6_19))) + (f5 * ((i64) f5_38));
  i64 t1 = ((((f0_2 * ((i64) f1)) + (f2 * ((i64) f9_38))) + (f3_2 * ((i64) f8_19))) + (f4 * ((i64) f7_38))) + (f5_2 * ((i64) f6_19));
  i64 t2 = (((((f0_2 * ((i64) f2)) + (f1_2 * ((i64) f1))) + (f3_2 * ((i64) f9_38))) + (f4_2 * ((i64) f8_19))) + (f5_2 * ((i64) f7_38))) + (f6 * ((i64) f6_19));
  i64 t3 = ((((f0_2 * ((i64) f3)) + (f1_2 * ((i64) f2))) + (f4 * ((i64) f9_38))) + (f5_2 * ((i64) f8_19))) + (f6 * ((i64) f7_38));
  i64 t4 = (((((f0_2 * ((i64) f4)) + (f1_2 * ((i64) f3_2))) + (f2 * ((i64) f2))) + (f5_2 * ((i64) f9_38))) + (f6_2 * ((i64) f8_19))) + (f7 * ((i64) f7_38));
  i64 t5 = ((((f0_2 * ((i64) f5)) + (f1_2 * ((i64) f4))) + (f2_2 * ((i64) f3))) + (f6 * ((i64) f9_38))) + (f7_2 * ((i64) f8_19));
  i64 t6 = (((((f0_2 * ((i64) f6)) + (f1_2 * ((i64) f5_2))) + (f2_2 * ((i64) f4))) + (f3_2 * ((i64) f3))) + (f7_2 * ((i64) f9_38))) + (f8 * ((i64) f8_19));
  i64 t7 = ((((f0_2 * ((i64) f7)) + (f1_2 * ((i64) f6))) + (f2_2 * ((i64) f5))) + (f3_2 * ((i64) f4))) + (f8 * ((i64) f9_38));
  i64 t8 = (((((f0_2 * ((i64) f8)) + (f1_2 * ((i64) f7_2))) + (f2_2 * ((i64) f6))) + (f3_2 * ((i64) f5_2))) + (f4 * ((i64) f4))) + (f9 * ((i64) f9_38));
  i64 t9 = ((((f0_2 * ((i64) f9)) + (f1_2 * ((i64) f8))) + (f2_2 * ((i64) f7))) + (f3_2 * ((i64) f6))) + (f4 * ((i64) f5_2));
  i64 c;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t1 + (((i64) 1) << 24)) >> 25;
  t1 -= c * (((i64) 1) << 25);
  t2 += c;
  c = (t5 + (((i64) 1) << 24)) >> 25;
  t5 -= c * (((i64) 1) << 25);
  t6 += c;
  c = (t2 + (((i64) 1) << 25)) >> 26;
  t2 -= c * (((i64) 1) << 26);
  t3 += c;
  c = (t6 + (((i64) 1) << 25)) >> 26;
  t6 -= c * (((i64) 1) << 26);
  t7 += c;
  c = (t3 + (((i64) 1) << 24)) >> 25;
  t3 -= c * (((i64) 1) << 25);
  t4 += c;
  c = (t7 + (((i64) 1) << 24)) >> 25;
  t7 -= c * (((i64) 1) << 25);
  t8 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t8 + (((i64) 1) << 25)) >> 26;
  t8 -= c * (((i64) 1) << 26);
  t9 += c;
  c = (t9 + (((i64) 1) << 24)) >> 25;
  t9 -= c * (((i64) 1) << 25);
  t0 += c * 19;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  h[0] = (i32) t0;
  h[1] = (i32) t1;
  h[2] = (i32) t2;
  h[3] = (i32) t3;
  h[4] = (i32) t4;
  h[5] = (i32) t5;
  h[6] = (i32) t6;
  h[7] = (i32) t7;
  h[8] = (i32) t8;
  h[9] = (i32) t9;
}

static int fe_isequal(const fe f, const fe g)
{
  u8 fs[32];
  u8 gs[32];
  fe_tobytes(fs, f);
  fe_tobytes(gs, g);
  int isdifferent = crypto_verify32(fs, gs);
  crypto_wipe(fs, sizeof(fs));
  crypto_wipe(gs, sizeof(gs));
  return 1 + isdifferent;
}

static int invsqrt(fe isr, const fe x)
{
  fe t0;
  fe t1;
  fe t2;
  fe_sq(t0, x);
  fe_sq(t1, t0);
  fe_sq(t1, t1);
  fe_mul(t1, x, t1);
  fe_mul(t0, t0, t1);
  fe_sq(t0, t0);
  fe_mul(t0, t1, t0);
  fe_sq(t1, t0);
  for (size_t i = 1; i < 5; i++)
  {
    fe_sq(t1, t1);
  }

  fe_mul(t0, t1, t0);
  fe_sq(t1, t0);
  for (size_t i = 1; i < 10; i++)
  {
    fe_sq(t1, t1);
  }

  fe_mul(t1, t1, t0);
  fe_sq(t2, t1);
  for (size_t i = 1; i < 20; i++)
  {
    fe_sq(t2, t2);
  }

  fe_mul(t1, t2, t1);
  fe_sq(t1, t1);
  for (size_t i = 1; i < 10; i++)
  {
    fe_sq(t1, t1);
  }

  fe_mul(t0, t1, t0);
  fe_sq(t1, t0);
  for (size_t i = 1; i < 50; i++)
  {
    fe_sq(t1, t1);
  }

  fe_mul(t1, t1, t0);
  fe_sq(t2, t1);
  for (size_t i = 1; i < 100; i++)
  {
    fe_sq(t2, t2);
  }

  fe_mul(t1, t2, t1);
  fe_sq(t1, t1);
  for (size_t i = 1; i < 50; i++)
  {
    fe_sq(t1, t1);
  }

  fe_mul(t0, t1, t0);
  fe_sq(t0, t0);
  for (size_t i = 1; i < 2; i++)
  {
    fe_sq(t0, t0);
  }

  fe_mul(t0, t0, x);
  i32 *quartic = t1;
  fe_sq(quartic, t0);
  fe_mul(quartic, quartic, x);
  i32 *check = t2;
  fe_0(check);
  int z0 = fe_isequal(x, check);
  fe_1(check);
  int p1 = fe_isequal(quartic, check);
  fe_neg(check, check);
  int m1 = fe_isequal(quartic, check);
  fe_neg(check, sqrtm1);
  int ms = fe_isequal(quartic, check);
  fe_mul(isr, t0, sqrtm1);
  fe_ccopy(isr, t0, 1 - (m1 | ms));
  crypto_wipe(t0, sizeof(t0));
  crypto_wipe(t1, sizeof(t1));
  crypto_wipe(t2, sizeof(t2));
  return (p1 | m1) | z0;
}

static void fe_invert(fe out, const fe x)
{
  fe tmp;
  fe_sq(tmp, x);
  invsqrt(tmp, tmp);
  fe_sq(tmp, tmp);
  fe_mul(out, tmp, x);
  crypto_wipe(tmp, sizeof(tmp));
}

static int scalar_bit(const u8 s[32], int i)
{
  if (i < 0)
  {
    return 0;
  }
  return (s[i >> 3] >> (i & 7)) & 1;
}

static void scalarmult(u8 q[32], const u8 scalar[32], const u8 p[32], int nb_bits)
{
  fe x1;
  fe_frombytes(x1, p);
  fe x2;
  fe z2;
  fe x3;
  fe z3;
  fe t0;
  fe t1;
  fe_1(x2);
  fe_0(z2);
  fe_copy(x3, x1);
  fe_1(z3);
  int swap = 0;
  for (int pos = nb_bits - 1; pos >= 0; --pos)
  {
    int b = scalar_bit(scalar, pos);
    swap ^= b;
    fe_cswap(x2, x3, swap);
    fe_cswap(z2, z3, swap);
    swap = b;
    fe_sub(t0, x3, z3);
    fe_sub(t1, x2, z2);
    fe_add(x2, x2, z2);
    fe_add(z2, x3, z3);
    fe_mul(z3, t0, x2);
    fe_mul(z2, z2, t1);
    fe_sq(t0, t1);
    fe_sq(t1, x2);
    fe_add(x3, z3, z2);
    fe_sub(z2, z3, z2);
    fe_mul(x2, t1, t0);
    fe_sub(t1, t1, t0);
    fe_sq(z2, z2);
    fe_mul_small(z3, t1, 121666);
    fe_sq(x3, x3);
    fe_add(t0, t0, z3);
    fe_mul(z3, x1, z2);
    fe_mul(z2, t1, t0);
  }

  fe_cswap(x2, x3, swap);
  fe_cswap(z2, z3, swap);
  fe_invert(z2, z2);
  fe_mul(x2, x2, z2);
  fe_tobytes(q, x2);
  crypto_wipe(x1, sizeof(x1));
  crypto_wipe(x2, sizeof(x2));
  crypto_wipe(z2, sizeof(z2));
  crypto_wipe(t0, sizeof(t0));
  crypto_wipe(x3, sizeof(x3));
  crypto_wipe(z3, sizeof(z3));
  crypto_wipe(t1, sizeof(t1));
}

static const u32 L[8] = {0x5cf5d3ed, 0x5812631a, 0xa2f79cd6, 0x14def9de, 0x00000000, 0x00000000, 0x00000000, 0x10000000};
static void multiply(u32 p[16], const u32 a[8], const u32 b[8])
{
  for (size_t i = 0; i < 8; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < 8; j++)
    {
      carry += p[i + j] + (((u64) a[i]) * b[j]);
      p[i + j] = (u32) carry;
      carry >>= 32;
    }

    p[i + 8] = (u32) carry;
  }

}

static int is_above_l(const u32 x[8])
{
  u64 carry = 1;
  for (size_t i = 0; i < 8; i++)
  {
    carry += ((u64) x[i]) + ((~L[i]) & 0xffffffff);
    carry >>= 32;
  }

  return (int) carry;
}

static void remove_l(u32 r[8], const u32 x[8])
{
  u64 carry = (u64) is_above_l(x);
  u32 mask = (~((u32) carry)) + 1;
  for (size_t i = 0; i < 8; i++)
  {
    carry += ((u64) x[i]) + ((~L[i]) & mask);
    r[i] = (u32) carry;
    carry >>= 32;
  }

}

static void mod_l(u8 reduced[32], const u32 x[16])
{
  static const u32 r[9] = {0x0a2c131b, 0xed9ce5a3, 0x086329a7, 0x2106215d, 0xffffffeb, 0xffffffff, 0xffffffff, 0xffffffff, 0xf};
  u32 xr[25] = {0};
  for (size_t i = 0; i < 9; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < 16; j++)
    {
      carry += xr[i + j] + (((u64) r[i]) * x[j]);
      xr[i + j] = (u32) carry;
      carry >>= 32;
    }

    xr[i + 16] = (u32) carry;
  }

  for (size_t _i_ = 0; _i_ < 8; _i_++)
    xr[_i_] = 0;

  for (size_t i = 0; i < 8; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < (8 - i); j++)
    {
      carry += xr[i + j] + (((u64) xr[i + 16]) * L[j]);
      xr[i + j] = (u32) carry;
      carry >>= 32;
    }

  }

  u64 carry = 1;
  for (size_t i = 0; i < 8; i++)
  {
    carry += ((u64) x[i]) + ((~xr[i]) & 0xffffffff);
    xr[i] = (u32) carry;
    carry >>= 32;
  }

  remove_l(xr, xr);
  store32_le_buf(reduced, xr, 8);
  crypto_wipe(xr, sizeof(xr));
}

static void add_xl(u8 s[32], u8 x)
{
  u64 mod8 = x & 7;
  u64 carry = 0;
  for (size_t i = 0; i < 8; i++)
  {
    carry = (carry + load32_le(s + (4 * i))) + (L[i] * mod8);
    store32_le(s + (4 * i), (u32) carry);
    carry >>= 32;
  }

}

static void redc(u32 u[8], u32 x[16])
{
  static const u32 k[8] = {0x12547e1b, 0xd2b51da3, 0xfdba84ff, 0xb1a206f2, 0xffa36bea, 0x14e75438, 0x6fe91836, 0x9db6c6f2};
  u32 s[8] = {0};
  for (size_t i = 0; i < 8; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < (8 - i); j++)
    {
      carry += s[i + j] + (((u64) x[i]) * k[j]);
      s[i + j] = (u32) carry;
      carry >>= 32;
    }

  }

  u32 t[16] = {0};
  multiply(t, s, L);
  u64 carry = 0;
  for (size_t i = 0; i < 16; i++)
  {
    carry += ((u64) t[i]) + x[i];
    t[i] = (u32) carry;
    carry >>= 32;
  }

  remove_l(u, t + 8);
  crypto_wipe(s, sizeof(s));
  crypto_wipe(t, sizeof(t));
}

void crypto_x25519_inverse(u8 blind_salt[32], const u8 private_key[32], const u8 curve_point[32])
{
  static const u8 Lm2[32] = {0xeb, 0xd3, 0xf5, 0x5c, 0x1a, 0x63, 0x12, 0x58, 0xd6, 0x9c, 0xf7, 0xa2, 0xde, 0xf9, 0xde, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10};
  u32 m_inv[8] = {0x8d98951d, 0xd6ec3174, 0x737dcf70, 0xc6ef5bf4, 0xfffffffe, 0xffffffff, 0xffffffff, 0x0fffffff};
  u8 scalar[32];
  crypto_eddsa_trim_scalar(scalar, private_key);
  u32 m_scl[8];
  {
    u32 tmp[16];
    for (size_t _i_ = 0; _i_ < 8; _i_++)
      tmp[_i_] = 0;

    load32_le_buf(tmp + 8, scalar, 8);
    mod_l(scalar, tmp);
    load32_le_buf(m_scl, scalar, 8);
    crypto_wipe(tmp, sizeof(tmp));
  }
  u32 product[16];
  for (int i = 252; i >= 0; i--)
  {
    for (size_t _i_ = 0; _i_ < 16; _i_++)
      product[_i_] = 0;

    multiply(product, m_inv, m_inv);
    redc(m_inv, product);
    if (scalar_bit(Lm2, i))
    {
      for (size_t _i_ = 0; _i_ < 16; _i_++)
        product[_i_] = 0;

      multiply(product, m_inv, m_scl);
      redc(m_inv, product);
    }
  }

  for (size_t _i_ = 0; _i_ < 8; _i_++)
    product[_i_] = m_inv[_i_];

  for (size_t _i_ = 0; _i_ < 8; _i_++)
    (product + 8)[_i_] = 0;

  redc(m_inv, product);
  store32_le_buf(scalar, m_inv, 8);
  add_xl(scalar, scalar[0] * 3);
  scalarmult(blind_salt, scalar, curve_point, 256);
  crypto_wipe(scalar, sizeof(scalar));
  crypto_wipe(m_scl, sizeof(m_scl));
  crypto_wipe(product, sizeof(product));
  crypto_wipe(m_inv, sizeof(m_inv));
}

