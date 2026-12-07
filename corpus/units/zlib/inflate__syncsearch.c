unsigned int syncsearch(unsigned int *have, const unsigned char *buf, unsigned int len)
{
  unsigned int got;
  unsigned int next;
  got = *have;
  next = 0;
  while ((next < len) && (got < 4))
  {
    if (((int) buf[next]) == ((got < 2) ? (0) : (0xff)))
      got++;
    else
      if (buf[next])
      got = 0;
    else
      got = 4 - got;
    next++;
  }

  *have = got;
  return next;
}

