typedef unsigned long size_t;
typedef long int64_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
static void finish_mod(uint32_t *a, size_t len, const uint32_t *m, uint32_t neg)
{
  size_t k;
  uint32_t cc;
  uint32_t xm;
  uint32_t ym;
  cc = 0;
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    uint32_t mw;
    aw = a[k];
    mw = m[k];
    cc = ((aw - mw) - cc) >> 31;
  }

  xm = (-neg) >> 1;
  ym = -(neg | (1 - cc));
  cc = neg;
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    uint32_t mw;
    aw = a[k];
    mw = (m[k] ^ xm) & ym;
    aw = (aw - mw) - cc;
    a[k] = aw & 0x7FFFFFFF;
    cc = aw >> 31;
  }

}

void co_reduce_mod(uint32_t *a, uint32_t *b, size_t len, int64_t pa, int64_t pb, int64_t qa, int64_t qb, const uint32_t *m, uint32_t m0i)
{
  size_t k;
  int64_t cca;
  int64_t ccb;
  uint32_t fa;
  uint32_t fb;
  cca = 0;
  ccb = 0;
  fa = (((a[0] * ((uint32_t) pa)) + (b[0] * ((uint32_t) pb))) * m0i) & 0x7FFFFFFF;
  fb = (((a[0] * ((uint32_t) qa)) + (b[0] * ((uint32_t) qb))) * m0i) & 0x7FFFFFFF;
  for (k = 0; k < len; k++)
  {
    uint32_t wa;
    uint32_t wb;
    uint64_t za;
    uint64_t zb;
    uint64_t tta;
    uint64_t ttb;
    wa = a[k];
    wb = b[k];
    za = (((wa * ((uint64_t) pa)) + (wb * ((uint64_t) pb))) + (m[k] * ((uint64_t) fa))) + ((uint64_t) cca);
    zb = (((wa * ((uint64_t) qa)) + (wb * ((uint64_t) qb))) + (m[k] * ((uint64_t) fb))) + ((uint64_t) ccb);
    if (k > 0)
    {
      a[k - 1] = ((uint32_t) za) & 0x7FFFFFFF;
      b[k - 1] = ((uint32_t) zb) & 0x7FFFFFFF;
    }
    tta = za >> 31;
    ttb = zb >> 31;
    tta = (tta ^ (((uint64_t) 1) << 32)) - (((uint64_t) 1) << 32);
    ttb = (ttb ^ (((uint64_t) 1) << 32)) - (((uint64_t) 1) << 32);
    cca = *((int64_t *) (&tta));
    ccb = *((int64_t *) (&ttb));
  }

  a[len - 1] = (uint32_t) cca;
  b[len - 1] = (uint32_t) ccb;
  finish_mod(a, len, m, (uint32_t) (((uint64_t) cca) >> 63));
  finish_mod(b, len, m, (uint32_t) (((uint64_t) ccb) >> 63));
}

