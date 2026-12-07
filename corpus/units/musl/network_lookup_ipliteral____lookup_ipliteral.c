typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef uint32_t in_addr_t;
struct in_addr
{
  in_addr_t s_addr;
};
struct in6_addr
{
  union 
  {
    uint8_t __s6_addr[16];
    uint16_t __s6_addr16[8];
    uint32_t __s6_addr32[4];
  } __in6_union;
};
unsigned int if_nametoindex(const char *);
int inet_pton(int, const char * restrict, void * restrict);
int __inet_aton(const char *, struct in_addr *);
unsigned long long strtoull(const char * restrict, char ** restrict, int);
void *memcpy(void * restrict, const void * restrict, size_t);
char *strchr(const char *, int);
int isdigit(int);
struct address
{
  int family;
  unsigned int scopeid;
  uint8_t addr[16];
  int sortkey;
};
int __lookup_ipliteral(struct address buf[static 1], const char *name, int family)
{
  struct in_addr a4;
  struct in6_addr a6;
  if (__inet_aton(name, &a4) > 0)
  {
    if (family == 10)
      return -5;
    memcpy(&buf[0].addr, &a4, sizeof(a4));
    buf[0].family = 2;
    buf[0].scopeid = 0;
    return 1;
  }
  char tmp[64];
  char *p = strchr(name, '%');
  char *z;
  unsigned long long scopeid = 0;
  if (p && ((p - name) < 64))
  {
    memcpy(tmp, name, p - name);
    tmp[p - name] = 0;
    name = tmp;
  }
  if (inet_pton(10, name, &a6) <= 0)
    return 0;
  if (family == 2)
    return -5;
  memcpy(&buf[0].addr, &a6, sizeof(a6));
  buf[0].family = 10;
  if (p)
  {
    if ((0) ? (isdigit(*(++p))) : ((((unsigned int) (*(++p))) - '0') < 10))
      scopeid = strtoull(p, &z, 10);
    else
      z = p - 1;
    if (*z)
    {
      if ((!((((uint8_t *) (&a6))[0] == 0xfe) && ((((uint8_t *) (&a6))[1] & 0xc0) == 0x80))) && (!((((uint8_t *) (&a6))[0] == 0xff) && ((((uint8_t *) (&a6))[1] & 0xf) == 0x2))))
        return -2;
      scopeid = if_nametoindex(p);
      if (!scopeid)
        return -2;
    }
    if (scopeid > 0xffffffffU)
      return -2;
  }
  buf[0].scopeid = scopeid;
  return 1;
}

