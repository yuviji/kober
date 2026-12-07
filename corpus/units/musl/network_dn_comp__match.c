typedef unsigned long size_t;
int memcmp(const void *, const void *, size_t);
static int getoffs(short *offs, const unsigned char *base, const unsigned char *s)
{
  int i = 0;
  for (;;)
  {
    while ((*s) & 0xc0)
    {
      if (((*s) & 0xc0) != 0xc0)
        return 0;
      s = base + (((s[0] & 0x3f) << 8) | s[1]);
    }

    if (!(*s))
      return i;
    if ((s - base) >= 0x4000)
      return 0;
    offs[i++] = s - base;
    s += (*s) + 1;
  }

}

int match(int *offset, const unsigned char *base, const unsigned char *dn, const char *end, const unsigned char *lens, int nlen)
{
  int l;
  int o;
  int m = 0;
  short offs[128];
  int noff = getoffs(offs, base, dn);
  if (!noff)
    return 0;
  for (;;)
  {
    l = lens[--nlen];
    o = offs[--noff];
    end -= l;
    if ((l != base[o]) || memcmp((base + o) + 1, end, l))
      return m;
    *offset = o;
    m += l;
    if (nlen)
      m++;
    if ((!nlen) || (!noff))
      return m;
    end--;
  }

}

