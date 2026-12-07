typedef unsigned long size_t;
typedef unsigned int uint32_t;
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
uint32_t br_rsa_i15_private(unsigned char *x, const br_rsa_private_key *sk);
uint32_t br_rsa_pkcs1_sig_pad(const unsigned char *hash_oid, const unsigned char *hash, size_t hash_len, uint32_t n_bitlen, unsigned char *x);
uint32_t br_rsa_i15_pkcs1_sign(const unsigned char *hash_oid, const unsigned char *hash, size_t hash_len, const br_rsa_private_key *sk, unsigned char *x)
{
  if (!br_rsa_pkcs1_sig_pad(hash_oid, hash, hash_len, sk->n_bitlen, x))
  {
    return 0;
  }
  return br_rsa_i15_private(x, sk);
}

