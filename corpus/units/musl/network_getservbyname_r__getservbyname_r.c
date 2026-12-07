typedef unsigned long size_t;
typedef unsigned long uintptr_t;
typedef unsigned short uint16_t;
uint16_t htons(uint16_t);
struct servent
{
  char *s_name;
  char **s_aliases;
  int s_port;
  char *s_proto;
};
int strcmp(const char *, const char *);
unsigned long strtoul(const char * restrict, char ** restrict, int);
struct service
{
  uint16_t port;
  unsigned char proto;
  unsigned char socktype;
};
int __lookup_serv(struct service buf[static 2], const char *name, int proto, int socktype, int flags);
int getservbyname_r(const char *name, const char *prots, struct servent *se, char *buf, size_t buflen, struct servent **res)
{
  struct service servs[2];
  int cnt;
  int proto;
  int align;
  *res = 0;
  char *end = "";
  strtoul(name, &end, 10);
  if (!(*end))
    return 2;
  align = (-((uintptr_t) buf)) & (((sizeof(struct 
  {
    char a;
    char *b;
  })) - (sizeof(char *))) - 1);
  if (buflen < ((2 * (sizeof(char *))) + align))
    return 34;
  buf += align;
  if (!prots)
    proto = 0;
  else
    if (!strcmp(prots, "tcp"))
    proto = 6;
  else
    if (!strcmp(prots, "udp"))
    proto = 17;
  else
    return 22;
  cnt = __lookup_serv(servs, name, proto, 0, 0);
  if (cnt < 0)
    switch (cnt)
  {
    case -10:

    case -11:
      return 12;

    default:
      return 2;

  }

  se->s_name = (char *) name;
  se->s_aliases = (void *) buf;
  se->s_aliases[0] = se->s_name;
  se->s_aliases[1] = 0;
  se->s_port = htons(servs[0].port);
  se->s_proto = (servs[0].proto == 6) ? ("tcp") : ("udp");
  *res = se;
  return 0;
}

