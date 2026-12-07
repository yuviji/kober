typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned char uint8_t;
void crypto_wipe(void *secret, size_t size);
typedef uint8_t u8;
typedef int32_t i32;
typedef i32 fe[10];
static void fe_0(fe h)
{
  for (size_t _i_ = 0; _i_ < 10; _i_++)
    h[_i_] = 0;

}

static void fe_neg(fe h, const fe f)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = -f[i];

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

void select_lop(fe out, const fe x, const fe k, u8 cofactor)
{
  fe tmp;
  fe_0(out);
  fe_ccopy(out, k, (cofactor >> 1) & 1);
  fe_ccopy(out, x, (cofactor >> 0) & 1);
  fe_neg(tmp, out);
  fe_ccopy(out, tmp, (cofactor >> 2) & 1);
  crypto_wipe(tmp, sizeof(tmp));
}

