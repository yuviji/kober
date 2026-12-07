typedef unsigned long size_t;
int memcmp(const void *, const void *, size_t);
void *memchr(const void *, int, size_t);
char *twoway_strstr(const unsigned char *h, const unsigned char *n)
{
  const unsigned char *z;
  size_t l;
  size_t ip;
  size_t jp;
  size_t k;
  size_t p;
  size_t ms;
  size_t p0;
  size_t mem;
  size_t mem0;
  size_t byteset[32 / (sizeof(size_t))] = {0};
  size_t shift[256];
  for (l = 0; n[l] && h[l]; l++)
    byteset[((size_t) n[l]) / (8 * (sizeof(*byteset)))] |= ((size_t) 1) << (((size_t) n[l]) % (8 * (sizeof(*byteset)))), shift[n[l]] = l + 1;

  if (n[l])
    return 0;
  ip = -1;
  jp = 0;
  k = (p = 1);
  while ((jp + k) < l)
  {
    if (n[ip + k] == n[jp + k])
    {
      if (k == p)
      {
        jp += p;
        k = 1;
      }
      else
        k++;
    }
    else
      if (n[ip + k] > n[jp + k])
    {
      jp += k;
      k = 1;
      p = jp - ip;
    }
    else
    {
      ip = jp++;
      k = (p = 1);
    }
  }

  ms = ip;
  p0 = p;
  ip = -1;
  jp = 0;
  k = (p = 1);
  while ((jp + k) < l)
  {
    if (n[ip + k] == n[jp + k])
    {
      if (k == p)
      {
        jp += p;
        k = 1;
      }
      else
        k++;
    }
    else
      if (n[ip + k] < n[jp + k])
    {
      jp += k;
      k = 1;
      p = jp - ip;
    }
    else
    {
      ip = jp++;
      k = (p = 1);
    }
  }

  if ((ip + 1) > (ms + 1))
    ms = ip;
  else
    p = p0;
  if (memcmp(n, n + p, ms + 1))
  {
    mem0 = 0;
    p = ((ms > ((l - ms) - 1)) ? (ms) : ((l - ms) - 1)) + 1;
  }
  else
    mem0 = l - p;
  mem = 0;
  z = h;
  for (;;)
  {
    if ((z - h) < l)
    {
      size_t grow = l | 63;
      const unsigned char *z2 = memchr(z, 0, grow);
      if (z2)
      {
        z = z2;
        if ((z - h) < l)
          return 0;
      }
      else
        z += grow;
    }
    if (byteset[((size_t) h[l - 1]) / (8 * (sizeof(*byteset)))] & (((size_t) 1) << (((size_t) h[l - 1]) % (8 * (sizeof(*byteset))))))
    {
      k = l - shift[h[l - 1]];
      if (k)
      {
        if (k < mem)
          k = mem;
        h += k;
        mem = 0;
        continue;
      }
    }
    else
    {
      h += l;
      mem = 0;
      continue;
    }
    for (k = ((ms + 1) > mem) ? (ms + 1) : (mem); n[k] && (n[k] == h[k]); k++)
      ;

    if (n[k])
    {
      h += k - ms;
      mem = 0;
      continue;
    }
    for (k = ms + 1; (k > mem) && (n[k - 1] == h[k - 1]); k--)
      ;

    if (k <= mem)
      return (char *) h;
    h += p;
    mem = mem0;
  }

}

