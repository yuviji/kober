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
size_t br_encode_ec_raw_der_inner(void *dest, const br_ec_private_key *sk, const br_ec_public_key *pk, int include_curve_oid);
size_t br_encode_ec_pkcs8_der(void *dest, const br_ec_private_key *sk, const br_ec_public_key *pk)
{
  static const unsigned char OID_ECPUBKEY[] = {0x06, 0x07, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x02, 0x01};
  size_t len_version;
  size_t len_privateKeyAlgorithm;
  size_t len_privateKeyValue;
  size_t len_privateKey;
  size_t len_seq;
  const unsigned char *oid;
  oid = br_get_curve_OID(sk->curve);
  if (oid == ((void *) 0))
  {
    return 0;
  }
  len_version = 3;
  len_privateKeyAlgorithm = ((2 + (sizeof(OID_ECPUBKEY))) + 2) + oid[0];
  len_privateKeyValue = br_encode_ec_raw_der_inner((void *) 0, sk, pk, 0);
  len_privateKey = (1 + br_asn1_encode_length((void *) 0, len_privateKeyValue)) + len_privateKeyValue;
  len_seq = (len_version + len_privateKeyAlgorithm) + len_privateKey;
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
    *(buf++) = 0x00;
    *(buf++) = 0x30;
    *(buf++) = ((sizeof(OID_ECPUBKEY)) + 2) + oid[0];
    memcpy(buf, OID_ECPUBKEY, sizeof(OID_ECPUBKEY));
    buf += sizeof(OID_ECPUBKEY);
    *(buf++) = 0x06;
    memcpy(buf, oid, 1 + oid[0]);
    buf += 1 + oid[0];
    *(buf++) = 0x04;
    buf += br_asn1_encode_length(buf, len_privateKeyValue);
    br_encode_ec_raw_der_inner(buf, sk, pk, 0);
    return (1 + lenlen) + len_seq;
  }
}

