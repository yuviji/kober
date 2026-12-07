typedef unsigned long size_t;
int *___errno_location(void);
typedef long ssize_t;
ssize_t readlink(const char * restrict, char * restrict, size_t);
char *getcwd(char *, size_t);
void *memcpy(void * restrict, const void * restrict, size_t);
void *memmove(void *, const void *, size_t);
size_t strlen(const char *);
size_t strnlen(const char *, size_t);
char *strdup(const char *);
char *__strchrnul(const char *, int);
static size_t slash_len(const char *s)
{
  const char *s0 = s;
  while ((*s) == '/')
    s++;

  return s - s0;
}

char *realpath(const char * restrict filename, char * restrict resolved)
{
  char stack[4096 + 1];
  char output[4096];
  size_t p;
  size_t q;
  size_t l;
  size_t l0;
  size_t cnt = 0;
  size_t nup = 0;
  int check_dir = 0;
  if (!filename)
  {
    *___errno_location() = 22;
    return 0;
  }
  l = strnlen(filename, sizeof(stack));
  if (!l)
  {
    *___errno_location() = 2;
    return 0;
  }
  if (l >= 4096)
    goto toolong;
  p = ((sizeof(stack)) - l) - 1;
  q = 0;
  memcpy(stack + p, filename, l + 1);
  restart:
  for (;; p += slash_len(stack + p))
  {
    if (stack[p] == '/')
    {
      check_dir = 0;
      nup = 0;
      q = 0;
      output[q++] = '/';
      p++;
      if ((stack[p] == '/') && (stack[p + 1] != '/'))
        output[q++] = '/';
      continue;
    }
    char *z = __strchrnul(stack + p, '/');
    l0 = (l = z - (stack + p));
    if ((!l) && (!check_dir))
      break;
    if ((l == 1) && (stack[p] == '.'))
    {
      p += l;
      continue;
    }
    if (q && (output[q - 1] != '/'))
    {
      if (!p)
        goto toolong;
      stack[--p] = '/';
      l++;
    }
    if ((q + l) >= 4096)
      goto toolong;
    memcpy(output + q, stack + p, l);
    output[q + l] = 0;
    p += l;
    int up = 0;
    if (((l0 == 2) && (stack[p - 2] == '.')) && (stack[p - 1] == '.'))
    {
      up = 1;
      if (q <= (3 * nup))
      {
        nup++;
        q += l;
        continue;
      }
      if (!check_dir)
        goto skip_readlink;
    }
    ssize_t k = readlink(output, stack, p);
    if (k == p)
      goto toolong;
    if (!k)
    {
      *___errno_location() = 2;
      return 0;
    }
    if (k < 0)
    {
      if ((*___errno_location()) != 22)
        return 0;
      skip_readlink:
      check_dir = 0;

      if (up)
      {
        while (q && (output[q - 1] != '/'))
          q--;

        if ((q > 1) && ((q > 2) || (output[0] != '/')))
          q--;
        continue;
      }
      if (l0)
        q += l;
      check_dir = stack[p];
      continue;
    }
    if ((++cnt) == 40)
    {
      *___errno_location() = 40;
      return 0;
    }
    if (stack[k - 1] == '/')
      while (stack[p] == '/')
      p++;

    p -= k;
    memmove(stack + p, stack, k);
    goto restart;
  }


  output[q] = 0;
  if (output[0] != '/')
  {
    if (!getcwd(stack, sizeof(stack)))
      return 0;
    l = strlen(stack);
    p = 0;
    while (nup--)
    {
      while ((l > 1) && (stack[l - 1] != '/'))
        l--;

      if (l > 1)
        l--;
      p += 2;
      if (p < q)
        p++;
    }

    if ((q - p) && (stack[l - 1] != '/'))
      stack[l++] = '/';
    if (((l + (q - p)) + 1) >= 4096)
      goto toolong;
    memmove(output + l, output + p, (q - p) + 1);
    memcpy(output, stack, l);
    q = (l + q) - p;
  }
  if (resolved)
    return memcpy(resolved, output, q + 1);
  else
    return strdup(output);
  toolong:
  *___errno_location() = 36;

  return 0;
}

