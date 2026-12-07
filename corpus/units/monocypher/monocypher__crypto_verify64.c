typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

static u64 load64_le(const u8 s[8])
{
  return load32_le(s) | (((u64) load32_le(s + 4)) << 32);
}

static int neq0(u64 diff)
{
  u64 half = (diff >> 32) | ((u32) diff);
  return (1 & ((half - 1) >> 32)) - 1;
}

static u64 x16(const u8 a[16], const u8 b[16])
{
  return (load64_le(a + 0) ^ load64_le(b + 0)) | (load64_le(a + 8) ^ load64_le(b + 8));
}

static u64 x32(const u8 a[32], const u8 b[32])
{
  return x16(a, b) | x16(a + 16, b + 16);
}

static u64 x64(const u8 a[64], const u8 b[64])
{
  return x32(a, b) | x32(a + 32, b + 32);
}

int crypto_verify64(const u8 a[64], const u8 b[64])
{
  return neq0(x64(a, b));
}

