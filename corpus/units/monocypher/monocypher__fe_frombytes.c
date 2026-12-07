typedef int int32_t;
typedef long int64_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t i32;
typedef int64_t i64;
static u32 load24_le(const u8 s[3])
{
  return ((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16);
}

static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

typedef i32 fe[10];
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

void fe_frombytes(fe h, const u8 s[32])
{
  fe_frombytes_mask(h, s, 1);
}

