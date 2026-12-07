typedef int nl_item;
typedef void *nl_catd;
typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
char *strchr(const char *, int);
size_t strcspn(const char *, const char *);
size_t strlen(const char *);
char *__strchrnul(const char *, int);
typedef unsigned int uint32_t;
inline static uint32_t __bswap32(uint32_t __x)
{
  return (((__x >> 24) | ((__x >> 8) & 0xff00)) | ((__x << 8) & 0xff0000)) | (__x << 24);
}

int *___errno_location(void);
char *nl_langinfo(nl_item);
int munmap(void *, size_t);
const unsigned char *__map_file(const char *, size_t *);
char *getenv(const char *);
struct __locale_map;
struct __locale_struct
{
  const struct __locale_map *cat[6];
};
struct tls_module
{
  struct tls_module *next;
  void *image;
  size_t len;
  size_t size;
  size_t align;
  size_t offset;
};
struct __libc
{
  char can_do_threads;
  char threaded;
  char secure;
  volatile signed char need_locks;
  int threads_minus_1;
  size_t *auxv;
  struct tls_module *tls_head;
  size_t tls_size;
  size_t tls_align;
  size_t tls_cnt;
  size_t page_size;
  struct __locale_struct global_locale;
};
extern struct __libc __libc;
static nl_catd do_catopen(const char *name)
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

nl_catd catopen(const char *name, int oflag)
{
  nl_catd catd;
  if (strchr(name, '/'))
    return do_catopen(name);
  char buf[4096];
  size_t i;
  const char *path;
  const char *lang;
  const char *p;
  const char *z;
  if (__libc.secure || (!(path = getenv("NLSPATH"))))
  {
    *___errno_location() = 2;
    return (nl_catd) (-1);
  }
  lang = (oflag) ? (nl_langinfo((5 << 16) | 0xffff)) : (getenv("LANG"));
  if (!lang)
    lang = "";
  for (p = path; *p; p = z)
  {
    i = 0;
    z = __strchrnul(p, ':');
    for (; p < z; p++)
    {
      const char *v;
      size_t l;
      if ((*p) != '%')
        v = p, l = 1;
      else
        switch (*(++p))
      {
        case 'N':
          v = name;
          l = strlen(v);
          break;

        case 'L':
          v = lang;
          l = strlen(v);
          break;

        case 'l':
          v = lang;
          l = strcspn(v, "_.@");
          break;

        case 't':
          v = __strchrnul(lang, '_');
          if (*v)
          v++;
          l = strcspn(v, ".@");
          break;

        case 'c':
          v = "UTF-8";
          l = 5;
          break;

        case '%':
          v = "%";
          l = 1;
          break;

        default:
          v = 0;

      }

      if ((!v) || (l >= ((sizeof(buf)) - i)))
      {
        break;
      }
      memcpy(buf + i, v, l);
      i += l;
    }

    if ((!(*z)) && ((p < z) || (!i)))
      break;
    if (p < z)
      continue;
    if (*z)
      z++;
    buf[i] = 0;
    catd = do_catopen((i) ? (buf) : (name));
    if (catd != ((nl_catd) (-1)))
      return catd;
  }

  *___errno_location() = 2;
  return (nl_catd) (-1);
}

