typedef unsigned long size_t;
typedef int int32_t;
typedef int32_t i32;
typedef i32 fe[10];
void fe_cswap(fe f, fe g, int b)
{
  i32 mask = -b;
  for (size_t i = 0; i < 10; i++)
  {
    i32 x = (f[i] ^ g[i]) & mask;
    f[i] = f[i] ^ x;
    g[i] = g[i] ^ x;
  }

}

