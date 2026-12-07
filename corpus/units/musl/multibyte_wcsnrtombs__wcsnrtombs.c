typedef int wchar_t;
typedef unsigned long size_t;
typedef struct __mbstate_t
{
  unsigned int __opaque1;
  unsigned int __opaque2;
} mbstate_t;
size_t wcrtomb(char * restrict, wchar_t, mbstate_t * restrict);
void *memcpy(void * restrict, const void * restrict, size_t);
size_t wcsnrtombs(char * restrict dst, const wchar_t ** restrict wcs, size_t wn, size_t n, mbstate_t * restrict st)
{
  const wchar_t *ws = *wcs;
  size_t cnt = 0;
  if (!dst)
    n = 0;
  while (ws && wn)
  {
    char tmp[4];
    size_t l = wcrtomb((n < 4) ? (tmp) : (dst), *ws, 0);
    if (l == (-1))
    {
      cnt = -1;
      break;
    }
    if (dst)
    {
      if (n < 4)
      {
        if (l > n)
          break;
        memcpy(dst, tmp, l);
      }
      dst += l;
      n -= l;
    }
    if (!(*ws))
    {
      ws = 0;
      break;
    }
    ws++;
    wn--;
    cnt += l;
  }

  if (dst)
    *wcs = ws;
  return cnt;
}

