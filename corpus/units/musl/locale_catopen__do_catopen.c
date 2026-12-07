typedef void *nl_catd;
typedef unsigned long size_t;
typedef unsigned int uint32_t;
inline static uint32_t __bswap32(uint32_t __x)
{
  return (((__x >> 24) | ((__x >> 8) & 0xff00)) | ((__x << 8) & 0xff0000)) | (__x << 24);
}

int *___errno_location(void);
int munmap(void *, size_t);
const unsigned char *__map_file(const char *, size_t *);
nl_catd do_catopen(const char *name)
{
  size_t size;
  const unsigned char *map = __map_file(name, &size);
  if (((!map) || (__bswap32(*((uint32_t *) map)) != 0xff88ff89)) || ((20 + __bswap32(*((uint32_t *) (map + 8)))) != size))
  {
    if (map)
      munmap((void *) map, size);
    *___errno_location() = 2;
    return (nl_catd) (-1);
  }
  return (nl_catd) map;
}

