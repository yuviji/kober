typedef unsigned short char16_t;
typedef unsigned long size_t;
typedef struct __mbstate_t
{
  unsigned int __opaque1;
  unsigned int __opaque2;
} mbstate_t;
typedef int wchar_t;
size_t mbrtowc(wchar_t * restrict, const char * restrict, size_t, mbstate_t * restrict);
size_t mbrtoc16(char16_t * restrict pc16, const char * restrict s, size_t n, mbstate_t * restrict ps)
{
  static unsigned int internal_state;
  if (!ps)
    ps = (void *) (&internal_state);
  unsigned int *pending = (unsigned int *) ps;
  if (!s)
    return mbrtoc16(0, "", 1, ps);
  if (((int) (*pending)) > 0)
  {
    if (pc16)
      *pc16 = *pending;
    *pending = 0;
    return -3;
  }
  wchar_t wc;
  size_t ret = mbrtowc(&wc, s, n, ps);
  if (ret <= 4)
  {
    if (wc >= 0x10000)
    {
      *pending = (wc & 0x3ff) + 0xdc00;
      wc = 0xd7c0 + (wc >> 10);
    }
    if (pc16)
      *pc16 = wc;
  }
  return ret;
}

