typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
size_t strlen(const char *);
void *malloc(size_t);
int *___errno_location(void);
static char *current_domain;
char *__gettextdomain();
char *textdomain(const char *domainname)
{
  if (!domainname)
    return __gettextdomain();
  size_t domlen = strlen(domainname);
  if (domlen > 255)
  {
    *___errno_location() = 22;
    return 0;
  }
  if (!current_domain)
  {
    current_domain = malloc(255 + 1);
    if (!current_domain)
      return 0;
  }
  memcpy(current_domain, domainname, domlen + 1);
  return current_domain;
}

