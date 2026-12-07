struct protoent
{
  char *p_name;
  char **p_aliases;
  int p_proto;
};
void endprotoent(void);
struct protoent *getprotoent(void);
struct protoent *getprotobynumber(int num)
{
  struct protoent *p;
  endprotoent();
  do
    p = getprotoent();
  while (p && (p->p_proto != num));
  return p;
}

