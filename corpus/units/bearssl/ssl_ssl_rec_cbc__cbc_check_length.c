typedef unsigned long size_t;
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
  const br_hash_class *dig_vtable;
  unsigned char ksi[64];
  unsigned char kso[64];
} br_hmac_key_context;
typedef struct br_block_cbcdec_class_ br_block_cbcdec_class;
struct br_block_cbcdec_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_cbcdec_class **ctx, const void *key, size_t key_len);
  void (*run)(const br_block_cbcdec_class * const *ctx, void *iv, void *data, size_t len);
};
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_x86ni_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_cbcdec_keys;
typedef union 
{
  const br_block_cbcdec_class *vtable;
  br_aes_big_cbcdec_keys c_big;
  br_aes_small_cbcdec_keys c_small;
  br_aes_ct_cbcdec_keys c_ct;
  br_aes_ct64_cbcdec_keys c_ct64;
  br_aes_x86ni_cbcdec_keys c_x86ni;
  br_aes_pwr8_cbcdec_keys c_pwr8;
} br_aes_gen_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_tab_cbcdec_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_ct_cbcdec_keys;
typedef union 
{
  const br_block_cbcdec_class *vtable;
  br_des_tab_cbcdec_keys c_tab;
  br_des_ct_cbcdec_keys c_ct;
} br_des_gen_cbcdec_keys;
typedef struct br_sslrec_in_class_ br_sslrec_in_class;
struct br_sslrec_in_class_
{
  size_t context_size;
  int (*check_length)(const br_sslrec_in_class * const *ctx, size_t record_len);
  unsigned char *(*decrypt)(const br_sslrec_in_class **ctx, int record_type, unsigned int version, void *payload, size_t *len);
};
typedef struct br_sslrec_in_cbc_class_ br_sslrec_in_cbc_class;
struct br_sslrec_in_cbc_class_
{
  br_sslrec_in_class inner;
  void (*init)(const br_sslrec_in_cbc_class **ctx, const br_block_cbcdec_class *bc_impl, const void *bc_key, size_t bc_key_len, const br_hash_class *dig_impl, const void *mac_key, size_t mac_key_len, size_t mac_out_len, const void *iv);
};
typedef struct 
{
  const br_sslrec_in_cbc_class *vtable;
  uint64_t seq;
  union 
  {
    const br_block_cbcdec_class *vtable;
    br_aes_gen_cbcdec_keys aes;
    br_des_gen_cbcdec_keys des;
  } bc;
  br_hmac_key_context mac;
  size_t mac_len;
  unsigned char iv[16];
  int explicit_IV;
} br_sslrec_in_cbc_context;
int cbc_check_length(const br_sslrec_in_cbc_context *cc, size_t rlen)
{
  size_t blen;
  size_t min_len;
  size_t max_len;
  blen = cc->bc.vtable->block_size;
  min_len = (blen + cc->mac_len) & (~(blen - 1));
  max_len = ((16384 + 256) + cc->mac_len) & (~(blen - 1));
  if (cc->explicit_IV)
  {
    min_len += blen;
    max_len += blen;
  }
  return (min_len <= rlen) && (rlen <= max_len);
}

