typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef struct 
{
  const unsigned char *data;
  size_t len;
  size_t asn1len;
} br_asn1_uint;
size_t br_asn1_encode_length(void *dest, size_t len);
size_t br_asn1_encode_uint(void *dest, br_asn1_uint pp)
{
  unsigned char *buf;
  size_t lenlen;
  if (dest == ((void *) 0))
  {
    return (1 + br_asn1_encode_length((void *) 0, pp.asn1len)) + pp.asn1len;
  }
  buf = dest;
  *(buf++) = 0x02;
  lenlen = br_asn1_encode_length(buf, pp.asn1len);
  buf += lenlen;
  *buf = 0x00;
  memcpy((buf + pp.asn1len) - pp.len, pp.data, pp.len);
  return (1 + lenlen) + pp.asn1len;
}

