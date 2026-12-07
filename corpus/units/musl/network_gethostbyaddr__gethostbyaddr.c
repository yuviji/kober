typedef unsigned long size_t;
typedef unsigned int socklen_t;
struct hostent
{
  char *h_name;
  char **h_aliases;
  int h_addrtype;
  int h_length;
  char **h_addr_list;
};
int *__h_errno_location(void);
int gethostbyaddr_r(const void *, socklen_t, int, struct hostent *, char *, size_t, struct hostent **, int *);
void *malloc(size_t);
void free(void *);
struct hostent *gethostbyaddr(const void *a, socklen_t l, int af)
{
  static struct hostent *h;
  size_t size = 63;
  struct hostent *res;
  int err;
  do
  {
    free(h);
    h = malloc(size += size + 1);
    if (!h)
    {
      *__h_errno_location() = 3;
      return 0;
    }
    err = gethostbyaddr_r(a, l, af, h, (void *) (h + 1), size - (sizeof(*h)), &res, &(*__h_errno_location()));
  }
  while (err == 34);
  return res;
}

