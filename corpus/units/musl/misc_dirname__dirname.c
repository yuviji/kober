typedef unsigned long size_t;
size_t strlen(const char *);
char *dirname(char *s)
{
  size_t i;
  if ((!s) || (!(*s)))
    return ".";
  i = strlen(s) - 1;
  for (; s[i] == '/'; i--)
    if (!i)
    return "/";

  for (; s[i] != '/'; i--)
    if (!i)
    return ".";

  for (; s[i] == '/'; i--)
    if (!i)
    return "/";

  s[i + 1] = 0;
  return s;
}

