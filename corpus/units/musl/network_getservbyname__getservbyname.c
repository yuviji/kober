typedef unsigned long size_t;
struct servent
{
  char *s_name;
  char **s_aliases;
  int s_port;
  char *s_proto;
};
int getservbyname_r(const char *, const char *, struct servent *, char *, size_t, struct servent **);
struct servent *getservbyname(const char *name, const char *prots)
{
  static struct servent se;
  static char *buf[2];
  struct servent *res;
  if (getservbyname_r(name, prots, &se, (void *) buf, sizeof(buf), &res))
    return 0;
  return &se;
}

