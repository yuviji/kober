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
uint16_t ntohs(uint16_t);
int getnameinfo(const struct sockaddr * restrict, socklen_t, char * restrict, socklen_t, char * restrict, socklen_t, int);
struct servent
{
  char *s_name;
  char **s_aliases;
  int s_port;
  char *s_proto;
};
int strcmp(const char *, const char *);
long strtol(const char * restrict, char ** restrict, int);
int getservbyport_r(int port, const char *prots, struct servent *se, char *buf, size_t buflen, struct servent **res)
{
  int i;
  struct sockaddr_in sin = {.sin_family = 2, .sin_port = port};
  if (!prots)
  {
    int r = getservbyport_r(port, "tcp", se, buf, buflen, res);
    if (r)
      r = getservbyport_r(port, "udp", se, buf, buflen, res);
    return r;
  }
  *res = 0;
  i = ((uintptr_t) buf) & ((sizeof(char *)) - 1);
  if (!i)
    i = sizeof(char *);
  if (buflen <= ((3 * (sizeof(char *))) - i))
    return 34;
  buf += (sizeof(char *)) - i;
  buflen -= (sizeof(char *)) - i;
  if (strcmp(prots, "tcp") && strcmp(prots, "udp"))
    return 22;
  se->s_port = port;
  se->s_proto = (char *) prots;
  se->s_aliases = (void *) buf;
  buf += 2 * (sizeof(char *));
  buflen -= 2 * (sizeof(char *));
  se->s_aliases[1] = 0;
  se->s_aliases[0] = (se->s_name = buf);
  switch (getnameinfo((void *) (&sin), sizeof(sin), 0, 0, buf, buflen, (strcmp(prots, "udp")) ? (0) : (0x10)))
  {
    case -10:

    case -11:
      return 12;

    case -12:
      return 34;

    default:
      return 2;

    case 0:
      break;

  }

  if (strtol(buf, 0, 10) == ntohs(port))
    return 2;
  *res = se;
  return 0;
}

