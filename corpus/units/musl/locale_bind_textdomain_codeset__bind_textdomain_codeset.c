int strcasecmp(const char *, const char *);
int *___errno_location(void);
char *bind_textdomain_codeset(const char *domainname, const char *codeset)
{
  if (codeset && strcasecmp(codeset, "UTF-8"))
    *___errno_location() = 22;
  return (void *) 0;
}

