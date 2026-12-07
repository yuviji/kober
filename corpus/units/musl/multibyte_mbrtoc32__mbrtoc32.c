typedef unsigned int char32_t;
typedef unsigned long size_t;
typedef struct __mbstate_t
{
  unsigned int __opaque1;
  unsigned int __opaque2;
} mbstate_t;
typedef int wchar_t;
size_t mbrtowc(wchar_t * restrict, const char * restrict, size_t, mbstate_t * restrict);
size_t mbrtoc32(char32_t * restrict pc32, const char * restrict s, size_t n, mbstate_t * restrict ps)
{
  static unsigned int internal_state;
  if (!ps)
    ps = (void *) (&internal_state);
  if (!s)
    return mbrtoc32(0, "", 1, ps);
  wchar_t wc;
  size_t ret = mbrtowc(&wc, s, n, ps);
  if ((ret <= 4) && pc32)
    *pc32 = wc;
  return ret;
}

