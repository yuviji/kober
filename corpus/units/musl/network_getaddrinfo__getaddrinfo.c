typedef unsigned long size_t;
void *calloc(size_t, size_t);
typedef unsigned int socklen_t;
typedef unsigned short sa_family_t;
struct sockaddr
{
  sa_family_t sa_family;
  char sa_data[14];
};
int socket(int, int, int);
int connect(int, const struct sockaddr *, socklen_t);
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef uint16_t in_port_t;
typedef uint32_t in_addr_t;
struct in_addr
{
  in_addr_t s_addr;
};
struct sockaddr_in
{
  sa_family_t sin_family;
  in_port_t sin_port;
  struct in_addr sin_addr;
  uint8_t sin_zero[8];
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
struct sockaddr_in6
{
  sa_family_t sin6_family;
  in_port_t sin6_port;
  uint32_t sin6_flowinfo;
  struct in6_addr sin6_addr;
  uint32_t sin6_scope_id;
};
uint16_t htons(uint16_t);
struct addrinfo
{
  int ai_flags;
  int ai_family;
  int ai_socktype;
  int ai_protocol;
  socklen_t ai_addrlen;
  struct sockaddr *ai_addr;
  char *ai_canonname;
  struct addrinfo *ai_next;
};
void *memcpy(void * restrict, const void * restrict, size_t);
size_t strlen(const char *);
int pthread_setcancelstate(int, int *);
int close(int);
int *___errno_location(void);
struct aibuf
{
  struct addrinfo ai;
  union sa
  {
    struct sockaddr_in sin;
    struct sockaddr_in6 sin6;
  } sa;
  volatile int lock[1];
  short slot;
  short ref;
};
struct address
{
  int family;
  unsigned int scopeid;
  uint8_t addr[16];
  int sortkey;
};
struct service
{
  uint16_t port;
  unsigned char proto;
  unsigned char socktype;
};
int __lookup_serv(struct service buf[static 2], const char *name, int proto, int socktype, int flags);
int __lookup_name(struct address buf[static 48], char canon[static 256], const char *name, int family, int flags);
int getaddrinfo(const char * restrict host, const char * restrict serv, const struct addrinfo * restrict hint, struct addrinfo ** restrict res)
{
  struct service ports[2];
  struct address addrs[48];
  char canon[256];
  char *outcanon;
  int nservs;
  int naddrs;
  int nais;
  int canon_len;
  int i;
  int j;
  int k;
  int family = 0;
  int flags = 0;
  int proto = 0;
  int socktype = 0;
  int no_family = 0;
  struct aibuf *out;
  if ((!host) && (!serv))
    return -2;
  if (hint)
  {
    family = hint->ai_family;
    flags = hint->ai_flags;
    proto = hint->ai_protocol;
    socktype = hint->ai_socktype;
    const int mask = (((((0x01 | 0x02) | 0x04) | 0x08) | 0x10) | 0x20) | 0x400;
    if ((flags & mask) != flags)
      return -1;
    switch (family)
    {
      case 2:

      case 10:

      case 0:
        break;

      default:
        return -6;

    }

  }
  if (flags & 0x20)
  {
    static const struct sockaddr_in lo4 = {.sin_family = 2, .sin_port = 65535, .sin_addr.s_addr = (1234 == 4321) ? (0x7f000001) : (0x0100007f)};
    static const struct sockaddr_in6 lo6 = {.sin6_family = 10, .sin6_port = 65535, .sin6_addr = {{{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}}};
    int tf[2] = {2, 10};
    const void *ta[2] = {&lo4, &lo6};
    socklen_t tl[2] = {sizeof(lo4), sizeof(lo6)};
    for (i = 0; i < 2; i++)
    {
      if (family == tf[1 - i])
        continue;
      int s = socket(tf[i], 02000000 | 2, 17);
      if (s >= 0)
      {
        int cs;
        pthread_setcancelstate(1, &cs);
        int r = connect(s, ta[i], tl[i]);
        int saved_errno = *___errno_location();
        pthread_setcancelstate(cs, 0);
        close(s);
        if (!r)
          continue;
        *___errno_location() = saved_errno;
      }
      switch (*___errno_location())
      {
        case 99:

        case 97:

        case 113:

        case 100:

        case 101:
          break;

        default:
          return -11;

      }

      if (family == tf[i])
        no_family = 1;
      family = tf[1 - i];
    }

  }
  nservs = __lookup_serv(ports, serv, proto, socktype, flags);
  if (nservs < 0)
    return nservs;
  naddrs = __lookup_name(addrs, canon, host, family, flags);
  if (naddrs < 0)
    return naddrs;
  if (no_family)
    return -5;
  nais = nservs * naddrs;
  canon_len = strlen(canon);
  out = calloc(1, ((nais * (sizeof(*out))) + canon_len) + 1);
  if (!out)
    return -10;
  if (canon_len)
  {
    outcanon = (void *) (&out[nais]);
    memcpy(outcanon, canon, canon_len + 1);
  }
  else
  {
    outcanon = 0;
  }
  for (k = (i = 0); i < naddrs; i++)
    for (j = 0; j < nservs; j++, k++)
  {
    out[k].slot = k;
    out[k].ai = (struct addrinfo){.ai_family = addrs[i].family, .ai_socktype = ports[j].socktype, .ai_protocol = ports[j].proto, .ai_addrlen = (addrs[i].family == 2) ? (sizeof(struct sockaddr_in)) : (sizeof(struct sockaddr_in6)), .ai_addr = (void *) (&out[k].sa), .ai_canonname = outcanon};
    if (k)
      out[k - 1].ai.ai_next = &out[k].ai;
    switch (addrs[i].family)
    {
      case 2:
        out[k].sa.sin.sin_family = 2;
        out[k].sa.sin.sin_port = htons(ports[j].port);
        memcpy(&out[k].sa.sin.sin_addr, &addrs[i].addr, 4);
        break;

      case 10:
        out[k].sa.sin6.sin6_family = 10;
        out[k].sa.sin6.sin6_port = htons(ports[j].port);
        out[k].sa.sin6.sin6_scope_id = addrs[i].scopeid;
        memcpy(&out[k].sa.sin6.sin6_addr, &addrs[i].addr, 16);
        break;

    }

  }


  out[0].ref = nais;
  *res = &out->ai;
  return 0;
}

