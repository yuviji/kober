typedef unsigned long size_t;
typedef unsigned long uintptr_t;
typedef unsigned char uint8_t;
struct hostent
{
  char *h_name;
  char **h_aliases;
  int h_addrtype;
  int h_length;
  char **h_addr_list;
};
void *memcpy(void * restrict, const void * restrict, size_t);
char *strcpy(char * restrict, const char * restrict);
int strcmp(const char *, const char *);
size_t strlen(const char *);
int *___errno_location(void);
struct address
{
  int family;
  unsigned int scopeid;
  uint8_t addr[16];
  int sortkey;
};
int __lookup_name(struct address buf[static 48], char canon[static 256], const char *name, int family, int flags);
int gethostbyname2_r(const char *name, int af, struct hostent *h, char *buf, size_t buflen, struct hostent **res, int *err)
{
  struct address addrs[48];
  char canon[256];
  int i;
  int cnt;
  size_t align;
  size_t need;
  *res = 0;
  cnt = __lookup_name(addrs, canon, name, af, 0x02);
  if (cnt < 0)
    switch (cnt)
  {
    case -2:
      *err = 1;
      return 0;

    case -5:
      *err = 4;
      return 0;

    case -3:
      *err = 2;
      return 11;

    default:

    case -4:
      *err = 3;
      return 74;

    case -11:
      *err = 3;
      return *___errno_location();

  }

  h->h_addrtype = af;
  h->h_length = (af == 10) ? (16) : (4);
  align = (-((uintptr_t) buf)) & ((sizeof(char *)) - 1);
  need = 4 * (sizeof(char *));
  need += (cnt + 1) * ((sizeof(char *)) + h->h_length);
  need += strlen(name) + 1;
  need += strlen(canon) + 1;
  need += align;
  if (need > buflen)
    return 34;
  buf += align;
  h->h_aliases = (void *) buf;
  buf += 3 * (sizeof(char *));
  h->h_addr_list = (void *) buf;
  buf += (cnt + 1) * (sizeof(char *));
  for (i = 0; i < cnt; i++)
  {
    h->h_addr_list[i] = (void *) buf;
    buf += h->h_length;
    memcpy(h->h_addr_list[i], addrs[i].addr, h->h_length);
  }

  h->h_addr_list[i] = 0;
  h->h_name = (h->h_aliases[0] = buf);
  strcpy(h->h_name, canon);
  buf += strlen(h->h_name) + 1;
  if (strcmp(h->h_name, name))
  {
    h->h_aliases[1] = buf;
    strcpy(h->h_aliases[1], name);
    buf += strlen(h->h_aliases[1]) + 1;
  }
  else
    h->h_aliases[1] = 0;
  h->h_aliases[2] = 0;
  *res = h;
  return 0;
}

