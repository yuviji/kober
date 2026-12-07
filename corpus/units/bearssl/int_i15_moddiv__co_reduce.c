typedef unsigned long size_t;
typedef short int16_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
static void cond_negate(uint16_t *a, size_t len, uint32_t ctl)
{
  size_t k;
  uint32_t cc;
  uint32_t xm;
  cc = ctl;
  xm = 0x7FFF & (-ctl);
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    aw = a[k];
    aw = (aw ^ xm) + cc;
    a[k] = aw & 0x7FFF;
    cc = (aw >> 15) & 1;
  }

}

uint32_t co_reduce(uint16_t *a, uint16_t *b, size_t len, int32_t pa, int32_t pb, int32_t qa, int32_t qb)
{
  size_t k;
  int32_t cca;
  int32_t ccb;
  uint32_t nega;
  uint32_t negb;
  cca = 0;
  ccb = 0;
  for (k = 0; k < len; k++)
  {
    uint32_t wa;
    uint32_t wb;
    uint32_t za;
    uint32_t zb;
    uint16_t tta;
    uint16_t ttb;
    wa = a[k];
    wb = b[k];
    za = ((wa * ((uint32_t) pa)) + (wb * ((uint32_t) pb))) + ((uint32_t) cca);
    zb = ((wa * ((uint32_t) qa)) + (wb * ((uint32_t) qb))) + ((uint32_t) ccb);
    if (k > 0)
    {
      a[k - 1] = za & 0x7FFF;
      b[k - 1] = zb & 0x7FFF;
    }
    tta = za >> 15;
    ttb = zb >> 15;
    cca = *((int16_t *) (&tta));
    ccb = *((int16_t *) (&ttb));
  }

  a[len - 1] = (uint16_t) cca;
  b[len - 1] = (uint16_t) ccb;
  nega = ((uint32_t) cca) >> 31;
  negb = ((uint32_t) ccb) >> 31;
  cond_negate(a, len, nega);
  cond_negate(b, len, negb);
  return nega | (negb << 1);
}

