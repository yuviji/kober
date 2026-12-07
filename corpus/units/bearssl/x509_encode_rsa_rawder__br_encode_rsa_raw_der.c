typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
typedef struct 
{
  uint32_t n_bitlen;
  unsigned char *p;
  size_t plen;
  unsigned char *q;
  size_t qlen;
  unsigned char *dp;
  size_t dplen;
  unsigned char *dq;
  size_t dqlen;
  unsigned char *iq;
  size_t iqlen;
} br_rsa_private_key;
typedef struct 
{
  const unsigned char *data;
  size_t len;
  size_t asn1len;
} br_asn1_uint;
br_asn1_uint br_asn1_uint_prepare(const void *xdata, size_t xlen);
size_t br_asn1_encode_length(void *dest, size_t len);
size_t br_asn1_encode_uint(void *dest, br_asn1_uint pp);
size_t br_encode_rsa_raw_der(void *dest, const br_rsa_private_key *sk, const br_rsa_public_key *pk, const void *d, size_t dlen)
{
  br_asn1_uint num[9];
  size_t u;
  size_t slen;
  num[0] = br_asn1_uint_prepare((void *) 0, 0);
  num[1] = br_asn1_uint_prepare(pk->n, pk->nlen);
  num[2] = br_asn1_uint_prepare(pk->e, pk->elen);
  num[3] = br_asn1_uint_prepare(d, dlen);
  num[4] = br_asn1_uint_prepare(sk->p, sk->plen);
  num[5] = br_asn1_uint_prepare(sk->q, sk->qlen);
  num[6] = br_asn1_uint_prepare(sk->dp, sk->dplen);
  num[7] = br_asn1_uint_prepare(sk->dq, sk->dqlen);
  num[8] = br_asn1_uint_prepare(sk->iq, sk->iqlen);
  slen = 0;
  for (u = 0; u < 9; u++)
  {
    uint32_t ilen;
    ilen = num[u].asn1len;
    slen += (1 + br_asn1_encode_length((void *) 0, ilen)) + ilen;
  }

  if (dest == ((void *) 0))
  {
    return (1 + br_asn1_encode_length((void *) 0, slen)) + slen;
  }
  else
  {
    unsigned char *buf;
    size_t lenlen;
    buf = dest;
    *(buf++) = 0x30;
    lenlen = br_asn1_encode_length(buf, slen);
    buf += lenlen;
    for (u = 0; u < 9; u++)
    {
      buf += br_asn1_encode_uint(buf, num[u]);
    }

    return (1 + lenlen) + slen;
  }
}

