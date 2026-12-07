int *___errno_location(void);
typedef enum __ns_sect
{
  ns_s_qd = 0,
  ns_s_zn = 0,
  ns_s_an = 1,
  ns_s_pr = 1,
  ns_s_ns = 2,
  ns_s_ud = 2,
  ns_s_ar = 3,
  ns_s_max = 4
} ns_sect;
unsigned int ns_get16(const unsigned char *);
int dn_skipname(const unsigned char *, const unsigned char *);
int ns_skiprr(const unsigned char *ptr, const unsigned char *eom, ns_sect section, int count)
{
  const unsigned char *p = ptr;
  int r;
  while (count--)
  {
    r = dn_skipname(p, eom);
    if (r < 0)
      goto bad;
    if ((r + (2 * 2)) > (eom - p))
      goto bad;
    p += r + (2 * 2);
    if (section != ns_s_qd)
    {
      if ((4 + 2) > (eom - p))
        goto bad;
      p += 4;
      (void) (r = ns_get16((p += 2) - 2));
      if (r > (eom - p))
        goto bad;
      p += r;
    }
  }

  return p - ptr;
  bad:
  *___errno_location() = 90;

  return -1;
}

