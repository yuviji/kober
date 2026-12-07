typedef unsigned long size_t;
typedef long int64_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
static void cond_negate(uint32_t *a, size_t len, uint32_t ctl)
{
  size_t k;
  uint32_t cc;
  uint32_t xm;
  cc = ctl;
  xm = (-ctl) >> 1;
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    aw = a[k];
    aw = (aw ^ xm) + cc;
    a[k] = aw & 0x7FFFFFFF;
    cc = aw >> 31;
  }

}

uint32_t co_reduce(uint32_t *a, uint32_t *b, size_t len, int64_t pa, int64_t pb, int64_t qa, int64_t qb)
{
  size_t k;
  int64_t cca;
  int64_t ccb;
  uint32_t nega;
  uint32_t negb;
  cca = 0;
  ccb = 0;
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
    za = ((wa * ((uint64_t) pa)) + (wb * ((uint64_t) pb))) + ((uint64_t) cca);
    zb = ((wa * ((uint64_t) qa)) + (wb * ((uint64_t) qb))) + ((uint64_t) ccb);
    if (k > 0)
    {
      a[k - 1] = za & 0x7FFFFFFF;
      b[k - 1] = zb & 0x7FFFFFFF;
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
  nega = (uint32_t) (((uint64_t) cca) >> 63);
  negb = (uint32_t) (((uint64_t) ccb) >> 63);
  cond_negate(a, len, nega);
  cond_negate(b, len, negb);
  return nega | (negb << 1);
}

