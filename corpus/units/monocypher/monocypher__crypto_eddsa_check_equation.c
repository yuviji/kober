typedef unsigned long size_t;
typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long int64_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
int crypto_verify32(const uint8_t a[32], const uint8_t b[32]);
void crypto_wipe(void *secret, size_t size);
typedef int8_t i8;
typedef uint8_t u8;
typedef int16_t i16;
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

typedef i32 fe[10];
static const fe sqrtm1 = {-32595792, -7943725, 9377950, 3500415, 12389472, -272473, -25146209, -2005654, 326686, 11406482};
static const fe d = {-10913610, 13857413, -15372611, 6949391, 114729, -8787816, -6275908, -3247719, -18696448, -12055116};
static const fe D2 = {-21827239, -5839606, -30745221, 13898782, 229458, 15978800, -12551817, -6495438, 29715968, 9444199};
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

static int fe_isodd(const fe f)
{
  u8 s[32];
  fe_tobytes(s, f);
  u8 isodd = s[0] & 1;
  crypto_wipe(s, sizeof(s));
  return isodd;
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

static const u32 L[8] = {0x5cf5d3ed, 0x5812631a, 0xa2f79cd6, 0x14def9de, 0x00000000, 0x00000000, 0x00000000, 0x10000000};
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

typedef struct 
{
  fe X;
  fe Y;
  fe Z;
  fe T;
} ge;
typedef struct 
{
  fe Yp;
  fe Ym;
  fe Z;
  fe T2;
} ge_cached;
typedef struct 
{
  fe Yp;
  fe Ym;
  fe T2;
} ge_precomp;
static void ge_zero(ge *p)
{
  fe_0(p->X);
  fe_1(p->Y);
  fe_1(p->Z);
  fe_0(p->T);
}

static void ge_tobytes(u8 s[32], const ge *h)
{
  fe recip;
  fe x;
  fe y;
  fe_invert(recip, h->Z);
  fe_mul(x, h->X, recip);
  fe_mul(y, h->Y, recip);
  fe_tobytes(s, y);
  s[31] ^= fe_isodd(x) << 7;
  crypto_wipe(recip, sizeof(recip));
  crypto_wipe(x, sizeof(x));
  crypto_wipe(y, sizeof(y));
}

static int ge_frombytes_neg_vartime(ge *h, const u8 s[32])
{
  fe_frombytes(h->Y, s);
  fe_1(h->Z);
  fe_sq(h->T, h->Y);
  fe_mul(h->X, h->T, d);
  fe_sub(h->T, h->T, h->Z);
  fe_add(h->X, h->X, h->Z);
  fe_mul(h->X, h->T, h->X);
  int is_square = invsqrt(h->X, h->X);
  if (!is_square)
  {
    return -1;
  }
  fe_mul(h->X, h->T, h->X);
  if (fe_isodd(h->X) == (s[31] >> 7))
  {
    fe_neg(h->X, h->X);
  }
  fe_mul(h->T, h->X, h->Y);
  return 0;
}

static void ge_cache(ge_cached *c, const ge *p)
{
  fe_add(c->Yp, p->Y, p->X);
  fe_sub(c->Ym, p->Y, p->X);
  fe_copy(c->Z, p->Z);
  fe_mul(c->T2, p->T, D2);
}

static void ge_add(ge *s, const ge *p, const ge_cached *q)
{
  fe a;
  fe b;
  fe_add(a, p->Y, p->X);
  fe_sub(b, p->Y, p->X);
  fe_mul(a, a, q->Yp);
  fe_mul(b, b, q->Ym);
  fe_add(s->Y, a, b);
  fe_sub(s->X, a, b);
  fe_add(s->Z, p->Z, p->Z);
  fe_mul(s->Z, s->Z, q->Z);
  fe_mul(s->T, p->T, q->T2);
  fe_add(a, s->Z, s->T);
  fe_sub(b, s->Z, s->T);
  fe_mul(s->T, s->X, s->Y);
  fe_mul(s->X, s->X, b);
  fe_mul(s->Y, s->Y, a);
  fe_mul(s->Z, a, b);
}

static void ge_sub(ge *s, const ge *p, const ge_cached *q)
{
  ge_cached neg;
  fe_copy(neg.Ym, q->Yp);
  fe_copy(neg.Yp, q->Ym);
  fe_copy(neg.Z, q->Z);
  fe_neg(neg.T2, q->T2);
  ge_add(s, p, &neg);
}

static void ge_madd(ge *s, const ge *p, const ge_precomp *q, fe a, fe b)
{
  fe_add(a, p->Y, p->X);
  fe_sub(b, p->Y, p->X);
  fe_mul(a, a, q->Yp);
  fe_mul(b, b, q->Ym);
  fe_add(s->Y, a, b);
  fe_sub(s->X, a, b);
  fe_add(s->Z, p->Z, p->Z);
  fe_mul(s->T, p->T, q->T2);
  fe_add(a, s->Z, s->T);
  fe_sub(b, s->Z, s->T);
  fe_mul(s->T, s->X, s->Y);
  fe_mul(s->X, s->X, b);
  fe_mul(s->Y, s->Y, a);
  fe_mul(s->Z, a, b);
}

static void ge_msub(ge *s, const ge *p, const ge_precomp *q, fe a, fe b)
{
  ge_precomp neg;
  fe_copy(neg.Ym, q->Yp);
  fe_copy(neg.Yp, q->Ym);
  fe_neg(neg.T2, q->T2);
  ge_madd(s, p, &neg, a, b);
}

static void ge_double(ge *s, const ge *p, ge *q)
{
  fe_sq(q->X, p->X);
  fe_sq(q->Y, p->Y);
  fe_sq(q->Z, p->Z);
  fe_mul_small(q->Z, q->Z, 2);
  fe_add(q->T, p->X, p->Y);
  fe_sq(s->T, q->T);
  fe_add(q->T, q->Y, q->X);
  fe_sub(q->Y, q->Y, q->X);
  fe_sub(q->X, s->T, q->T);
  fe_sub(q->Z, q->Z, q->Y);
  fe_mul(s->X, q->X, q->Z);
  fe_mul(s->Y, q->T, q->Y);
  fe_mul(s->Z, q->Y, q->Z);
  fe_mul(s->T, q->X, q->T);
}

static const ge_precomp b_window[8] = {{{25967493, -14356035, 29566456, 3660896, -12694345, 4014787, 27544626, -11754271, -6079156, 2047605}, {-12545711, 934262, -2722910, 3049990, -727428, 9406986, 12720692, 5043384, 19500929, -15469378}, {-8738181, 4489570, 9688441, -14785194, 10184609, -12363380, 29287919, 11864899, -24514362, -4438546}}, {{15636291, -9688557, 24204773, -7912398, 616977, -16685262, 27787600, -14772189, 28944400, -1550024}, {16568933, 4717097, -11556148, -1102322, 15682896, -11807043, 16354577, -11775962, 7689662, 11199574}, {30464156, -5976125, -11779434, -15670865, 23220365, 15915852, 7512774, 10017326, -17749093, -9920357}}, {{10861363, 11473154, 27284546, 1981175, -30064349, 12577861, 32867885, 14515107, -15438304, 10819380}, {4708026, 6336745, 20377586, 9066809, -11272109, 6594696, -25653668, 12483688, -12668491, 5581306}, {19563160, 16186464, -29386857, 4097519, 10237984, -4348115, 28542350, 13850243, -23678021, -15815942}}, {{5153746, 9909285, 1723747, -2777874, 30523605, 5516873, 19480852, 5230134, -23952439, -15175766}, {-30269007, -3463509, 7665486, 10083793, 28475525, 1649722, 20654025, 16520125, 30598449, 7715701}, {28881845, 14381568, 9657904, 3680757, -20181635, 7843316, -31400660, 1370708, 29794553, -1409300}}, {{-22518993, -6692182, 14201702, -8745502, -23510406, 8844726, 18474211, -1361450, -13062696, 13821877}, {-6455177, -7839871, 3374702, -4740862, -27098617, -10571707, 31655028, -7212327, 18853322, -14220951}, {4566830, -12963868, -28974889, -12240689, -7602672, -2830569, -8514358, -10431137, 2207753, -3209784}}, {{-25154831, -4185821, 29681144, 7868801, -6854661, -9423865, -12437364, -663000, -31111463, -16132436}, {25576264, -2703214, 7349804, -11814844, 16472782, 9300885, 3844789, 15725684, 171356, 6466918}, {23103977, 13316479, 9739013, -16149481, 817875, -15038942, 8965339, -14088058, -30714912, 16193877}}, {{-33521811, 3180713, -2394130, 14003687, -16903474, -16270840, 17238398, 4729455, -18074513, 9256800}, {-25182317, -4174131, 32336398, 5036987, -21236817, 11360617, 22616405, 9761698, -19827198, 630305}, {-13720693, 2639453, -24237460, -7406481, 9494427, -5774029, -6554551, -15960994, -2449256, -14291300}}, {{-3151181, -5046075, 9282714, 6866145, -31907062, -863023, -18940575, 15033784, 25105118, -7894876}, {-24326370, 15950226, -31801215, -14592823, -11662737, -5090925, 1573892, -2625887, 2198790, -15804619}, {-3099351, 10324967, -2241613, 7453183, -5446979, -2735503, -13812022, -16236442, -32461234, -12290683}}};
typedef struct 
{
  i16 next_index;
  i8 next_digit;
  u8 next_check;
} slide_ctx;
static void slide_init(slide_ctx *ctx, const u8 scalar[32])
{
  int i = 252;
  while ((i > 0) && (scalar_bit(scalar, i) == 0))
  {
    i--;
  }

  ctx->next_check = (u8) (i + 1);
  ctx->next_index = -1;
  ctx->next_digit = -1;
}

static int slide_step(slide_ctx *ctx, int width, int i, const u8 scalar[32])
{
  if (i == ctx->next_check)
  {
    if (scalar_bit(scalar, i) == scalar_bit(scalar, i - 1))
    {
      ctx->next_check--;
    }
    else
    {
      int w = (width <= (i + 1)) ? (width) : (i + 1);
      int v = -(scalar_bit(scalar, i) << (w - 1));
      for (int j = 0; j < (w - 1); j++)
      {
        v += scalar_bit(scalar, (i - (w - 1)) + j) << j;
      }

      v += scalar_bit(scalar, i - w);
      int lsb = v & ((~v) + 1);
      int s = ((((lsb & 0xAA) != 0) << 0) | (((lsb & 0xCC) != 0) << 1)) | (((lsb & 0xF0) != 0) << 2);
      ctx->next_index = (i16) ((i - (w - 1)) + s);
      ctx->next_digit = (i8) (v >> s);
      ctx->next_check -= (u8) w;
    }
  }
  return (i == ctx->next_index) ? (ctx->next_digit) : (0);
}

int crypto_eddsa_check_equation(const u8 signature[64], const u8 public_key[32], const u8 h[32])
{
  ge minus_A;
  ge minus_R;
  const u8 *s = signature + 32;
  {
    u32 s32[8];
    load32_le_buf(s32, s, 8);
    if ((ge_frombytes_neg_vartime(&minus_A, public_key) || ge_frombytes_neg_vartime(&minus_R, signature)) || is_above_l(s32))
    {
      return -1;
    }
  }
  ge_cached lutA[1 << (3 - 2)];
  {
    ge minus_A2;
    ge tmp;
    ge_double(&minus_A2, &minus_A, &tmp);
    ge_cache(&lutA[0], &minus_A);
    for (size_t i = 1; i < (1 << (3 - 2)); i++)
    {
      ge_add(&tmp, &minus_A2, &lutA[i - 1]);
      ge_cache(&lutA[i], &tmp);
    }

  }
  slide_ctx h_slide;
  slide_init(&h_slide, h);
  slide_ctx s_slide;
  slide_init(&s_slide, s);
  int i = (h_slide.next_check >= s_slide.next_check) ? (h_slide.next_check) : (s_slide.next_check);
  ge *sum = &minus_A;
  ge_zero(sum);
  while (i >= 0)
  {
    ge tmp;
    ge_double(sum, sum, &tmp);
    int h_digit = slide_step(&h_slide, 3, i, h);
    int s_digit = slide_step(&s_slide, 5, i, s);
    if (h_digit > 0)
    {
      ge_add(sum, sum, &lutA[h_digit / 2]);
    }
    if (h_digit < 0)
    {
      ge_sub(sum, sum, &lutA[(-h_digit) / 2]);
    }
    fe t1;
    fe t2;
    if (s_digit > 0)
    {
      ge_madd(sum, sum, b_window + (s_digit / 2), t1, t2);
    }
    if (s_digit < 0)
    {
      ge_msub(sum, sum, b_window + ((-s_digit) / 2), t1, t2);
    }
    i--;
  }

  ge_cached cached;
  u8 check[32];
  static const u8 zero_point[32] = {1};
  ge_cache(&cached, &minus_R);
  ge_add(sum, sum, &cached);
  ge_double(sum, sum, &minus_R);
  ge_double(sum, sum, &minus_R);
  ge_double(sum, sum, &minus_R);
  ge_tobytes(check, sum);
  return crypto_verify32(check, zero_point);
}

