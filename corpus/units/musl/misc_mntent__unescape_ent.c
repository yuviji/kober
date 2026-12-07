char *unescape_ent(char *beg)
{
  char *dest = beg;
  const char *src = beg;
  while (*src)
  {
    const char *val;
    unsigned char cval = 0;
    if ((*src) != '\\')
    {
      *(dest++) = *(src++);
      continue;
    }
    if (src[1] == '\\')
    {
      ++src;
      *(dest++) = *(src++);
      continue;
    }
    val = src + 1;
    for (int i = 0; i < 3; ++i)
    {
      if (((*val) >= '0') && ((*val) <= '7'))
      {
        cval <<= 3;
        cval += (*(val++)) - '0';
      }
      else
      {
        break;
      }
    }

    if (cval)
    {
      *(dest++) = cval;
      src = val;
    }
    else
    {
      *(dest++) = *(src++);
    }
  }

  *dest = 0;
  return beg;
}

