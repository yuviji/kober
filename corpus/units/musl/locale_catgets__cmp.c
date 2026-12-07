typedef unsigned int uint32_t;
inline static uint32_t __bswap32(uint32_t __x)
{
  return (((__x >> 24) | ((__x >> 8) & 0xff00)) | ((__x << 8) & 0xff0000)) | (__x << 24);
}

int cmp(const void *a, const void *b)
{
  uint32_t x = __bswap32(*((uint32_t *) a));
  uint32_t y = __bswap32(*((uint32_t *) b));
  return (x < y) ? (-1) : ((x > y) ? (1) : (0));
}

