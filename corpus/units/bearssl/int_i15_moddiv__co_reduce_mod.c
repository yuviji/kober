typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
static void finish_mod(uint16_t *a, size_t len, const uint16_t *m, uint32_t neg)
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

  xm = 0x7FFF & (-neg);
  ym = -(neg | (1 - cc));
  cc = neg;
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    uint32_t mw;
    aw = a[k];
    mw = (m[k] ^ xm) & ym;
    aw = (aw - mw) - cc;
    a[k] = aw & 0x7FFF;
    cc = aw >> 31;
  }

}

void co_reduce_mod(uint16_t *a, uint16_t *b, size_t len, int32_t pa, int32_t pb, int32_t qa, int32_t qb, const uint16_t *m, uint16_t m0i)
{
  size_t k;
  int32_t cca;
  int32_t ccb;
  int32_t fa;
  int32_t fb;
  cca = 0;
  ccb = 0;
  fa = (((a[0] * ((uint32_t) pa)) + (b[0] * ((uint32_t) pb))) * m0i) & 0x7FFF;
  fb = (((a[0] * ((uint32_t) qa)) + (b[0] * ((uint32_t) qb))) * m0i) & 0x7FFF;
  for (k = 0; k < len; k++)
  {
    uint32_t wa;
    uint32_t wb;
    uint32_t za;
    uint32_t zb;
    uint32_t tta;
    uint32_t ttb;
    wa = a[k];
    wb = b[k];
    za = (((wa * ((uint32_t) pa)) + (wb * ((uint32_t) pb))) + (m[k] * ((uint32_t) fa))) + ((uint32_t) cca);
    zb = (((wa * ((uint32_t) qa)) + (wb * ((uint32_t) qb))) + (m[k] * ((uint32_t) fb))) + ((uint32_t) ccb);
    if (k > 0)
    {
      a[k - 1] = za & 0x7FFF;
      b[k - 1] = zb & 0x7FFF;
    }
    tta = za >> 15;
    ttb = zb >> 15;
    tta = (tta ^ (((uint32_t) 1) << 16)) - (((uint32_t) 1) << 16);
    ttb = (ttb ^ (((uint32_t) 1) << 16)) - (((uint32_t) 1) << 16);
    cca = *((int32_t *) (&tta));
    ccb = *((int32_t *) (&ttb));
  }

  a[len - 1] = (uint32_t) cca;
  b[len - 1] = (uint32_t) ccb;
  finish_mod(a, len, m, ((uint32_t) cca) >> 31);
  finish_mod(b, len, m, ((uint32_t) ccb) >> 31);
}

