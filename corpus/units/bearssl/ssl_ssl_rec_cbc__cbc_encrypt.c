typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct br_hash_class_ br_hash_class;
struct br_hash_class_
{
  size_t context_size;
  uint32_t desc;
  void (*init)(const br_hash_class **ctx);
  void (*update)(const br_hash_class **ctx, const void *data, size_t len);
  void (*out)(const br_hash_class * const *ctx, void *dst);
  uint64_t (*state)(const br_hash_class * const *ctx, void *dst);
  void (*set_state)(const br_hash_class **ctx, const void *stb, uint64_t count);
};
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[4];
} br_md5_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[5];
} br_sha1_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[8];
} br_sha224_context;
typedef br_sha224_context br_sha256_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[128];
  uint64_t count;
  uint64_t val[8];
} br_sha384_context;
typedef br_sha384_context br_sha512_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val_md5[4];
  uint32_t val_sha1[5];
} br_md5sha1_context;
typedef union 
{
  const br_hash_class *vtable;
  br_md5_context md5;
  br_sha1_context sha1;
  br_sha224_context sha224;
  br_sha256_context sha256;
  br_sha384_context sha384;
  br_sha512_context sha512;
  br_md5sha1_context md5sha1;
} br_hash_compat_context;
typedef struct 
{
  const br_hash_class *dig_vtable;
  unsigned char ksi[64];
  unsigned char kso[64];
} br_hmac_key_context;
typedef struct 
{
  br_hash_compat_context dig;
  unsigned char kso[64];
  size_t out_len;
} br_hmac_context;
void br_hmac_init(br_hmac_context *ctx, const br_hmac_key_context *kc, size_t out_len);
void br_hmac_update(br_hmac_context *ctx, const void *data, size_t len);
size_t br_hmac_out(const br_hmac_context *ctx, void *out);
typedef struct br_block_cbcenc_class_ br_block_cbcenc_class;
struct br_block_cbcenc_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_cbcenc_class **ctx, const void *key, size_t key_len);
  void (*run)(const br_block_cbcenc_class * const *ctx, void *iv, void *data, size_t len);
};
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_cbcenc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_cbcenc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_cbcenc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_cbcenc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_x86ni_cbcenc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_cbcenc_keys;
typedef union 
{
  const br_block_cbcenc_class *vtable;
  br_aes_big_cbcenc_keys c_big;
  br_aes_small_cbcenc_keys c_small;
  br_aes_ct_cbcenc_keys c_ct;
  br_aes_ct64_cbcenc_keys c_ct64;
  br_aes_x86ni_cbcenc_keys c_x86ni;
  br_aes_pwr8_cbcenc_keys c_pwr8;
} br_aes_gen_cbcenc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_tab_cbcenc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_ct_cbcenc_keys;
typedef union 
{
  const br_block_cbcenc_class *vtable;
  br_des_tab_cbcenc_keys tab;
  br_des_ct_cbcenc_keys ct;
} br_des_gen_cbcenc_keys;
typedef struct br_sslrec_out_class_ br_sslrec_out_class;
struct br_sslrec_out_class_
{
  size_t context_size;
  void (*max_plaintext)(const br_sslrec_out_class * const *ctx, size_t *start, size_t *end);
  unsigned char *(*encrypt)(const br_sslrec_out_class **ctx, int record_type, unsigned int version, void *plaintext, size_t *len);
};
typedef struct br_sslrec_out_cbc_class_ br_sslrec_out_cbc_class;
struct br_sslrec_out_cbc_class_
{
  br_sslrec_out_class inner;
  void (*init)(const br_sslrec_out_cbc_class **ctx, const br_block_cbcenc_class *bc_impl, const void *bc_key, size_t bc_key_len, const br_hash_class *dig_impl, const void *mac_key, size_t mac_key_len, size_t mac_out_len, const void *iv);
};
typedef struct 
{
  const br_sslrec_out_cbc_class *vtable;
  uint64_t seq;
  union 
  {
    const br_block_cbcenc_class *vtable;
    br_aes_gen_cbcenc_keys aes;
    br_des_gen_cbcenc_keys des;
  } bc;
  br_hmac_key_context mac;
  size_t mac_len;
  unsigned char iv[16];
  int explicit_IV;
} br_sslrec_out_cbc_context;
inline static void br_enc16be(void *dst, unsigned int x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 8);
  buf[1] = (unsigned char) x;
}

inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static void br_enc64be(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32be(buf, (uint32_t) (x >> 32));
  br_enc32be(buf + 4, (uint32_t) x);
}

unsigned char *cbc_encrypt(br_sslrec_out_cbc_context *cc, int record_type, unsigned int version, void *data, size_t *data_len)
{
  unsigned char *buf;
  unsigned char *rbuf;
  size_t len;
  size_t blen;
  size_t plen;
  unsigned char tmp[13];
  br_hmac_context hc;
  buf = data;
  len = *data_len;
  blen = cc->bc.vtable->block_size;
  if (cc->explicit_IV)
  {
    br_enc64be(tmp, cc->seq);
    br_hmac_init(&hc, &cc->mac, blen);
    br_hmac_update(&hc, tmp, 8);
    br_hmac_out(&hc, buf - blen);
    rbuf = (buf - blen) - 5;
  }
  else
  {
    if ((len > 1) && (record_type == 23))
    {
      size_t xlen;
      rbuf = (buf - 4) - (((cc->mac_len + blen) + 1) & (~(blen - 1)));
      rbuf[0] = buf[0];
      xlen = 1;
      rbuf = cbc_encrypt(cc, record_type, version, rbuf, &xlen);
      buf++;
      len--;
    }
    else
    {
      rbuf = buf - 5;
    }
  }
  br_enc64be(tmp, cc->seq++);
  tmp[8] = record_type;
  br_enc16be(tmp + 9, version);
  br_enc16be(tmp + 11, len);
  br_hmac_init(&hc, &cc->mac, cc->mac_len);
  br_hmac_update(&hc, tmp, 13);
  br_hmac_update(&hc, buf, len);
  br_hmac_out(&hc, buf + len);
  len += cc->mac_len;
  plen = blen - (len & (blen - 1));
  memset(buf + len, ((unsigned int) plen) - 1, plen);
  len += plen;
  if (cc->explicit_IV)
  {
    buf -= blen;
    len += blen;
  }
  cc->bc.vtable->run(&cc->bc.vtable, cc->iv, buf, len);
  buf[-5] = record_type;
  br_enc16be(buf - 4, version);
  br_enc16be(buf - 2, len);
  *data_len = (size_t) ((buf + len) - rbuf);
  return rbuf;
}

