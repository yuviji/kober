typedef void *nl_catd;
typedef unsigned int uint32_t;
inline static uint32_t __bswap32(uint32_t __x)
{
  return (((__x >> 24) | ((__x >> 8) & 0xff00)) | ((__x << 8) & 0xff0000)) | (__x << 24);
}

typedef unsigned long size_t;
void *bsearch(const void *, const void *, size_t, size_t, int (*)(const void *, const void *));
int *___errno_location(void);
static int cmp(const void *a, const void *b)
{
  uint32_t x = __bswap32(*((uint32_t *) a));
  uint32_t y = __bswap32(*((uint32_t *) b));
  return (x < y) ? (-1) : ((x > y) ? (1) : (0));
}

char *catgets(nl_catd catd, int set_id, int msg_id, const char *s)
{
  const char *map = (const char *) catd;
  uint32_t nsets = __bswap32(*((uint32_t *) (map + 4)));
  const char *sets = map + 20;
  const char *msgs = (map + 20) + __bswap32(*((uint32_t *) (map + 12)));
  const char *strings = (map + 20) + __bswap32(*((uint32_t *) (map + 16)));
  uint32_t set_id_be = __bswap32(set_id);
  uint32_t msg_id_be = __bswap32(msg_id);
  const char *set = bsearch(&set_id_be, sets, nsets, 12, cmp);
  if (!set)
  {
    *___errno_location() = 42;
    return (char *) s;
  }
  uint32_t nmsgs = __bswap32(*((uint32_t *) (set + 4)));
  msgs += 12 * __bswap32(*((uint32_t *) (set + 8)));
  const char *msg = bsearch(&msg_id_be, msgs, nmsgs, 12, cmp);
  if (!msg)
  {
    *___errno_location() = 42;
    return (char *) s;
  }
  return (char *) (strings + __bswap32(*((uint32_t *) (msg + 8))));
}

