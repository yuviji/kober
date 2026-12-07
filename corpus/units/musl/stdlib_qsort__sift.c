typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef int (*cmpfun)(const void *, const void *, void *);
static void cycle(size_t width, unsigned char *ar[], int n)
{
  unsigned char tmp[256];
  size_t l;
  int i;
  if (n < 2)
  {
    return;
  }
  ar[n] = tmp;
  while (width)
  {
    l = ((sizeof(tmp)) < width) ? (sizeof(tmp)) : (width);
    memcpy(ar[n], ar[0], l);
    for (i = 0; i < n; i++)
    {
      memcpy(ar[i], ar[i + 1], l);
      ar[i] += l;
    }

    width -= l;
  }

}

void sift(unsigned char *head, size_t width, cmpfun cmp, void *arg, int pshift, size_t lp[])
{
  unsigned char *rt;
  unsigned char *lf;
  unsigned char *ar[(14 * (sizeof(size_t))) + 1];
  int i = 1;
  ar[0] = head;
  while (pshift > 1)
  {
    rt = head - width;
    lf = (head - width) - lp[pshift - 2];
    if ((cmp(ar[0], lf, arg) >= 0) && (cmp(ar[0], rt, arg) >= 0))
    {
      break;
    }
    if (cmp(lf, rt, arg) >= 0)
    {
      ar[i++] = lf;
      head = lf;
      pshift -= 1;
    }
    else
    {
      ar[i++] = rt;
      head = rt;
      pshift -= 2;
    }
  }

  cycle(width, ar, i);
}

