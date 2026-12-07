typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned long uintptr_t;
typedef size_t WT;
void *memmove(void *dest, const void *src, size_t n)
{
  char *d = dest;
  const char *s = src;
  if (d == s)
    return d;
  if (((((uintptr_t) s) - ((uintptr_t) d)) - n) <= ((-2) * n))
    return memcpy(d, s, n);
  if (d < s)
  {
    if ((((uintptr_t) s) % (sizeof(WT))) == (((uintptr_t) d) % (sizeof(WT))))
    {
      while (((uintptr_t) d) % (sizeof(WT)))
      {
        if (!(n--))
          return dest;
        *(d++) = *(s++);
      }

      for (; n >= (sizeof(WT)); n -= sizeof(WT), d += sizeof(WT), s += sizeof(WT))
        *((WT *) d) = *((WT *) s);

    }
    for (; n; n--)
      *(d++) = *(s++);

  }
  else
  {
    if ((((uintptr_t) s) % (sizeof(WT))) == (((uintptr_t) d) % (sizeof(WT))))
    {
      while (((uintptr_t) (d + n)) % (sizeof(WT)))
      {
        if (!(n--))
          return dest;
        d[n] = s[n];
      }

      while (n >= (sizeof(WT)))
        n -= sizeof(WT), *((WT *) (d + n)) = *((WT *) (s + n));

    }
    while (n)
      n--, d[n] = s[n];

  }
  return dest;
}

