typedef unsigned long size_t;
size_t slash_len(const char *s)
{
  const char *s0 = s;
  while ((*s) == '/')
    s++;

  return s - s0;
}

