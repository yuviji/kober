typedef unsigned long size_t;
typedef struct 
{
  const unsigned char *data;
  size_t len;
  size_t asn1len;
} br_asn1_uint;
br_asn1_uint br_asn1_uint_prepare(const void *xdata, size_t xlen)
{
  const unsigned char *x;
  br_asn1_uint t;
  x = xdata;
  while ((xlen > 0) && ((*x) == 0))
  {
    x++;
    xlen--;
  }

  t.data = x;
  t.len = xlen;
  t.asn1len = xlen;
  if ((xlen == 0) || (x[0] >= 0x80))
  {
    t.asn1len++;
  }
  return t;
}

