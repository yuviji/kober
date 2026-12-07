typedef unsigned long size_t;
size_t strcspn(const char *, const char *);
char *strsep(char **str, const char *sep)
{
  char *s = *str;
  char *end;
  if (!s)
    return (void *) 0;
  end = s + strcspn(s, sep);
  if (*end)
    *(end++) = 0;
  else
    end = 0;
  *str = end;
  return s;
}

