typedef unsigned long size_t;
typedef unsigned int socklen_t;
typedef unsigned short sa_family_t;
struct sockaddr
{
  sa_family_t sa_family;
  char sa_data[14];
};
typedef unsigned long uintptr_t;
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
int getnameinfo(const struct sockaddr * restrict, socklen_t, char * restrict, socklen_t, char * restrict, socklen_t, int);
struct hostent
{
  char *h_name;
  char **h_aliases;
  int h_addrtype;
  int h_length;
  char **h_addr_list;
};
void *memcpy(void * restrict, const void * restrict, size_t);
int *___errno_location(void);
int gethostbyaddr_r(const void *a, socklen_t l, int af, struct hostent *h, char *buf, size_t buflen, struct hostent **res, int *err)
{
  union 
  {
    struct sockaddr_in sin;
    struct sockaddr_in6 sin6;
  } sa = {.sin.sin_family = af};
  socklen_t sl = (af == 10) ? (sizeof(sa.sin6)) : (sizeof(sa.sin));
  int i;
  *res = 0;
  if ((af == 10) && (l == 16))
    memcpy(&sa.sin6.sin6_addr, a, 16);
  else
    if ((af == 2) && (l == 4))
    memcpy(&sa.sin.sin_addr, a, 4);
  else
  {
    *err = 3;
    return 22;
  }
  i = ((uintptr_t) buf) & ((sizeof(char *)) - 1);
  if (!i)
    i = sizeof(char *);
  if (buflen <= (((5 * (sizeof(char *))) - i) + l))
    return 34;
  buf += (sizeof(char *)) - i;
  buflen -= ((5 * (sizeof(char *))) - i) + l;
  h->h_addr_list = (void *) buf;
  buf += 2 * (sizeof(char *));
  h->h_aliases = (void *) buf;
  buf += 2 * (sizeof(char *));
  h->h_addr_list[0] = buf;
  memcpy(h->h_addr_list[0], a, l);
  buf += l;
  h->h_addr_list[1] = 0;
  h->h_aliases[0] = buf;
  h->h_aliases[1] = 0;
  switch (getnameinfo((void *) (&sa), sl, buf, buflen, 0, 0, 0))
  {
    case -3:
      *err = 2;
      return 11;

    case -12:
      return 34;

    default:

    case -4:
      *err = 3;
      return 74;

    case -11:
      *err = 3;
      return *___errno_location();

    case 0:
      break;

  }

  h->h_addrtype = af;
  h->h_length = l;
  h->h_name = h->h_aliases[0];
  *res = h;
  return 0;
}

