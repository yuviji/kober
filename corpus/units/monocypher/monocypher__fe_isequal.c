typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
int crypto_verify32(const uint8_t a[32], const uint8_t b[32]);
void crypto_wipe(void *secret, size_t size);
typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t i32;
static void store32_le(u8 out[4], u32 in)
{
  out[0] = in & 0xff;
  out[1] = (in >> 8) & 0xff;
  out[2] = (in >> 16) & 0xff;
  out[3] = (in >> 24) & 0xff;
}

typedef i32 fe[10];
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

int fe_isequal(const fe f, const fe g)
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

