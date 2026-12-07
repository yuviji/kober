typedef unsigned long size_t;
struct servent
{
  char *s_name;
  char **s_aliases;
  int s_port;
  char *s_proto;
};
int getservbyport_r(int, const char *, struct servent *, char *, size_t, struct servent **);
struct servent *getservbyport(int port, const char *prots)
{
  static struct servent se;
  static long buf[32 / (sizeof(long))];
  struct servent *res;
  if (getservbyport_r(port, prots, &se, (void *) buf, sizeof(buf), &res))
    return 0;
  return &se;
}

