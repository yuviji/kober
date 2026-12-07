char *strchr(const char *, int);
typedef int int32_t;
typedef unsigned int uint32_t;
static const char digits[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
long a64l(const char *s)
{
  int e;
  uint32_t x = 0;
  for (e = 0; (e < 36) && (*s); e += 6, s++)
  {
    const char *d = strchr(digits, *s);
    if (!d)
      break;
    x |= ((uint32_t) (d - digits)) << e;
  }

  return (int32_t) x;
}

