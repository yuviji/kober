typedef unsigned long size_t;
struct tm
{
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
  long __tm_gmtoff;
  const char *__tm_zone;
};
extern const char __utc[];
typedef unsigned long uintptr_t;
typedef unsigned int uint32_t;
char *getenv(const char *);
void *__libc_malloc(size_t);
void *memcpy(void * restrict, const void * restrict, size_t);
int memcmp(const void *, const void *, size_t);
int strcmp(const char *, const char *);
char *strchr(const char *, int);
size_t strlen(const char *);
int __munmap(void *, size_t);
const unsigned char *__map_file(const char *, size_t *);
int isdigit(int);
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
void __lock(volatile int *);
void __unlock(volatile int *);
long __timezone = 0;
int __daylight = 0;
char *__tzname[2] = {0, 0};
static char std_name[6 + 1];
static char dst_name[6 + 1];
const char __utc[] = "UTC";
static int dst_off;
static int r0[5];
static int r1[5];
static const unsigned char *zi;
static const unsigned char *trans;
static const unsigned char *index;
static const unsigned char *types;
static const unsigned char *abbrevs;
static const unsigned char *abbrevs_end;
static size_t map_size;
static char old_tz_buf[32];
static char *old_tz = old_tz_buf;
static size_t old_tz_size = sizeof(old_tz_buf);
static volatile int lock[1];
static int getint(const char **p)
{
  unsigned int x;
  for (x = 0; ((*(*p)) - '0') < 10U; (*p)++)
    x = ((*(*p)) - '0') + (10 * x);

  return x;
}

static int getoff(const char **p)
{
  int neg = 0;
  if ((*(*p)) == '-')
  {
    ++(*p);
    neg = 1;
  }
  else
    if ((*(*p)) == '+')
  {
    ++(*p);
  }
  int off = 3600 * getint(p);
  if ((*(*p)) == ':')
  {
    ++(*p);
    off += 60 * getint(p);
    if ((*(*p)) == ':')
    {
      ++(*p);
      off += getint(p);
    }
  }
  return (neg) ? (-off) : (off);
}

static void getrule(const char **p, int rule[5])
{
  int r = rule[0] = *(*p);
  if (r != 'M')
  {
    if (r == 'J')
      ++(*p);
    else
      rule[0] = 0;
    rule[1] = getint(p);
  }
  else
  {
    ++(*p);
    rule[1] = getint(p);
    ++(*p);
    rule[2] = getint(p);
    ++(*p);
    rule[3] = getint(p);
  }
  if ((*(*p)) == '/')
  {
    ++(*p);
    rule[4] = getoff(p);
  }
  else
  {
    rule[4] = 7200;
  }
}

static void getname(char *d, const char **p)
{
  int i;
  if ((*(*p)) == '<')
  {
    ++(*p);
    for (i = 0; (*p)[i] && ((*p)[i] != '>'); i++)
      if (i < 6)
      d[i] = (*p)[i];

    if ((*p)[i])
      ++(*p);
  }
  else
  {
    for (i = 0; (((*p)[i] | 32) - 'a') < 26U; i++)
      if (i < 6)
      d[i] = (*p)[i];

  }
  *p += i;
  d[(i < 6) ? (i) : (6)] = 0;
}

static uint32_t zi_read32(const unsigned char *z)
{
  return (((((unsigned int) z[0]) << 24) | (z[1] << 16)) | (z[2] << 8)) | z[3];
}

static size_t zi_dotprod(const unsigned char *z, const unsigned char *v, size_t n)
{
  size_t y;
  uint32_t x;
  for (y = 0; n; n--, z += 4, v++)
  {
    x = zi_read32(z);
    y += x * (*v);
  }

  return y;
}

static void do_tzset()
{
  char buf[255 + 25];
  char *pathname = buf + 24;
  const char *try;
  const char *s;
  const char *p;
  const unsigned char *map = 0;
  size_t i;
  static const char search[] = "/usr/share/zoneinfo/\0/share/zoneinfo/\0/etc/zoneinfo/\0";
  s = getenv("TZ");
  if (!s)
    s = "/etc/localtime";
  if (!(*s))
    s = __utc;
  if (old_tz && (!strcmp(s, old_tz)))
    return;
  for (i = 0; i < 5; i++)
    r0[i] = (r1[i] = 0);

  if (zi)
    __munmap((void *) zi, map_size);
  i = strlen(s);
  if (i > (4096 + 1))
    s = __utc, i = 3;
  if (i >= old_tz_size)
  {
    old_tz_size *= 2;
    if (i >= old_tz_size)
      old_tz_size = i + 1;
    if (old_tz_size > (4096 + 2))
      old_tz_size = 4096 + 2;
    old_tz = __libc_malloc(old_tz_size);
  }
  if (old_tz)
    memcpy(old_tz, s, i + 1);
  int posix_form = 0;
  if ((*s) != ':')
  {
    p = s;
    char dummy_name[6 + 1];
    getname(dummy_name, &p);
    if ((p != s) && ((((((*p) == '+') || ((*p) == '-')) || ((0) ? (isdigit(*p)) : ((((unsigned int) (*p)) - '0') < 10))) || (!strcmp(dummy_name, "UTC"))) || (!strcmp(dummy_name, "GMT"))))
      posix_form = 1;
  }
  if (!posix_form)
  {
    if ((*s) == ':')
      s++;
    if (((*s) == '/') || ((*s) == '.'))
    {
      if ((!__libc.secure) || (!strcmp(s, "/etc/localtime")))
        map = __map_file(s, &map_size);
    }
    else
    {
      size_t l = strlen(s);
      if ((l <= 255) && (!strchr(s, '.')))
      {
        memcpy(pathname, s, l + 1);
        pathname[l] = 0;
        for (try = search; (!map) && (*try); try += l + 1)
        {
          l = strlen(try);
          memcpy(pathname - l, try, l);
          map = __map_file(pathname - l, &map_size);
        }

      }
    }
    if (!map)
      s = __utc;
  }
  if (map && ((map_size < 44) || memcmp(map, "TZif", 4)))
  {
    __munmap((void *) map, map_size);
    map = 0;
    s = __utc;
  }
  zi = map;
  if (map)
  {
    int scale = 2;
    if (map[4] != '1')
    {
      size_t skip = zi_dotprod(zi + 20, (const unsigned char []){1, 1, 8, 5, 6, 1}, 6);
      trans = ((zi + skip) + 44) + 44;
      scale++;
    }
    else
    {
      trans = zi + 44;
    }
    index = trans + (zi_read32(trans - 12) << scale);
    types = index + zi_read32(trans - 12);
    abbrevs = types + (6 * zi_read32(trans - 8));
    abbrevs_end = abbrevs + zi_read32(trans - 4);
    if (zi[map_size - 1] == '\n')
    {
      for (s = (((const char *) zi) + map_size) - 2; (*s) != '\n'; s--)
        ;

      s++;
    }
    else
    {
      const unsigned char *p;
      __tzname[0] = (__tzname[1] = 0);
      __daylight = (__timezone = (dst_off = 0));
      for (p = types; p < abbrevs; p += 6)
      {
        if ((!p[4]) && (!__tzname[0]))
        {
          __tzname[0] = ((char *) abbrevs) + p[5];
          __timezone = -zi_read32(p);
        }
        if (p[4] && (!__tzname[1]))
        {
          __tzname[1] = ((char *) abbrevs) + p[5];
          dst_off = -zi_read32(p);
          __daylight = 1;
        }
      }

      if (!__tzname[0])
        __tzname[0] = __tzname[1];
      if (!__tzname[0])
        __tzname[0] = (char *) __utc;
      if (!__daylight)
      {
        __tzname[1] = __tzname[0];
        dst_off = __timezone;
      }
      return;
    }
  }
  if (!s)
    s = __utc;
  getname(std_name, &s);
  __tzname[0] = std_name;
  __timezone = getoff(&s);
  getname(dst_name, &s);
  __tzname[1] = dst_name;
  if (dst_name[0])
  {
    __daylight = 1;
    if ((((*s) == '+') || ((*s) == '-')) || (((*s) - '0') < 10U))
      dst_off = getoff(&s);
    else
      dst_off = __timezone - 3600;
  }
  else
  {
    __daylight = 0;
    dst_off = __timezone;
  }
  if ((*s) == ',')
    s++, getrule(&s, r0);
  if ((*s) == ',')
    s++, getrule(&s, r1);
}

const char *__tm_to_tzname(const struct tm *tm)
{
  const void *p = tm->__tm_zone;
  __lock(lock);
  do_tzset();
  if ((((p != __utc) && (p != __tzname[0])) && (p != __tzname[1])) && ((!zi) || ((((uintptr_t) p) - ((uintptr_t) abbrevs)) >= (abbrevs_end - abbrevs))))
    p = "";
  __unlock(lock);
  return p;
}

