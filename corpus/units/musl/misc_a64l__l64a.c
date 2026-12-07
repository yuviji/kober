typedef unsigned int uint32_t;
static const char digits[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
char *l64a(long x0)
{
  static char s[7];
  char *p;
  uint32_t x = x0;
  for (p = s; x; p++, x >>= 6)
    *p = digits[x & 63];

  *p = 0;
  return s;
}

