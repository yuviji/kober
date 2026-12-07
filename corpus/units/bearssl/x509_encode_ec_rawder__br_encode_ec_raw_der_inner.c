typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef struct 
{
  int curve;
  unsigned char *q;
  size_t qlen;
} br_ec_public_key;
typedef struct 
{
  int curve;
  unsigned char *x;
  size_t xlen;
} br_ec_private_key;
size_t br_asn1_encode_length(void *dest, size_t len);
const unsigned char *br_get_curve_OID(int curve);
size_t br_encode_ec_raw_der_inner(void *dest, const br_ec_private_key *sk, const br_ec_public_key *pk, int include_curve_oid)
{
  size_t len_version;
  size_t len_privateKey;
  size_t len_parameters;
  size_t len_publicKey;
  size_t len_publicKey_bits;
  size_t len_seq;
  const unsigned char *oid;
  if (include_curve_oid)
  {
    oid = br_get_curve_OID(sk->curve);
    if (oid == ((void *) 0))
    {
      return 0;
    }
  }
  else
  {
    oid = (void *) 0;
  }
  len_version = 3;
  len_privateKey = (1 + br_asn1_encode_length((void *) 0, sk->xlen)) + sk->xlen;
  if (include_curve_oid)
  {
    len_parameters = 4 + oid[0];
  }
  else
  {
    len_parameters = 0;
  }
  if (pk == ((void *) 0))
  {
    len_publicKey = 0;
    len_publicKey_bits = 0;
  }
  else
  {
    len_publicKey_bits = (2 + br_asn1_encode_length((void *) 0, pk->qlen)) + pk->qlen;
    len_publicKey = (1 + br_asn1_encode_length((void *) 0, len_publicKey_bits)) + len_publicKey_bits;
  }
  len_seq = ((len_version + len_privateKey) + len_parameters) + len_publicKey;
  if (dest == ((void *) 0))
  {
    return (1 + br_asn1_encode_length((void *) 0, len_seq)) + len_seq;
  }
  else
  {
    unsigned char *buf;
    size_t lenlen;
    buf = dest;
    *(buf++) = 0x30;
    lenlen = br_asn1_encode_length(buf, len_seq);
    buf += lenlen;
    *(buf++) = 0x02;
    *(buf++) = 0x01;
    *(buf++) = 0x01;
    *(buf++) = 0x04;
    buf += br_asn1_encode_length(buf, sk->xlen);
    memcpy(buf, sk->x, sk->xlen);
    buf += sk->xlen;
    if (include_curve_oid)
    {
      *(buf++) = 0xA0;
      *(buf++) = oid[0] + 2;
      *(buf++) = 0x06;
      memcpy(buf, oid, oid[0] + 1);
      buf += oid[0] + 1;
    }
    if (pk != ((void *) 0))
    {
      *(buf++) = 0xA1;
      buf += br_asn1_encode_length(buf, len_publicKey_bits);
      *(buf++) = 0x03;
      buf += br_asn1_encode_length(buf, pk->qlen + 1);
      *(buf++) = 0x00;
      memcpy(buf, pk->q, pk->qlen);
    }
    return (1 + lenlen) + len_seq;
  }
}

