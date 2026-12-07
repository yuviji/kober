typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
uint32_t br_rsa_i15_public(unsigned char *x, size_t xlen, const br_rsa_public_key *pk);
uint32_t br_rsa_pkcs1_sig_unpad(const unsigned char *sig, size_t sig_len, const unsigned char *hash_oid, size_t hash_len, unsigned char *hash_out);
uint32_t br_rsa_i15_pkcs1_vrfy(const unsigned char *x, size_t xlen, const unsigned char *hash_oid, size_t hash_len, const br_rsa_public_key *pk, unsigned char *hash_out)
{
  unsigned char sig[4096 >> 3];
  if (xlen > (sizeof(sig)))
  {
    return 0;
  }
  memcpy(sig, x, xlen);
  if (!br_rsa_i15_public(sig, xlen, pk))
  {
    return 0;
  }
  return br_rsa_pkcs1_sig_unpad(sig, xlen, hash_oid, hash_len, hash_out);
}

