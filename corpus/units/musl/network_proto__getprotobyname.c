struct protoent
{
  char *p_name;
  char **p_aliases;
  int p_proto;
};
void endprotoent(void);
struct protoent *getprotoent(void);
int strcmp(const char *, const char *);
struct protoent *getprotobyname(const char *name)
{
  struct protoent *p;
  endprotoent();
  do
    p = getprotoent();
  while (p && strcmp(name, p->p_name));
  return p;
}

