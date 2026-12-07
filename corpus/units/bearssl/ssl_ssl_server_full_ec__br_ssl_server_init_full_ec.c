typedef unsigned long size_t;
typedef unsigned short uint16_t;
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
extern const br_hash_class br_md5_vtable;
extern const br_hash_class br_sha1_vtable;
extern const br_hash_class br_sha224_vtable;
extern const br_hash_class br_sha256_vtable;
extern const br_hash_class br_sha384_vtable;
extern const br_hash_class br_sha512_vtable;
typedef struct 
{
  unsigned char buf[128];
  uint64_t count;
  uint32_t val_32[25];
  uint64_t val_64[16];
  const br_hash_class *impl[6];
} br_multihash_context;
inline static void br_multihash_setimpl(br_multihash_context *ctx, int id, const br_hash_class *impl)
{
  ctx->impl[id - 1] = impl;
}

typedef void (*br_ghash)(void *y, const void *h, const void *data, size_t len);
typedef struct 
{
  const br_hash_class *dig_vtable;
  unsigned char ksi[64];
  unsigned char kso[64];
} br_hmac_key_context;
typedef struct br_block_cbcenc_class_ br_block_cbcenc_class;
struct br_block_cbcenc_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_cbcenc_class **ctx, const void *key, size_t key_len);
  void (*run)(const br_block_cbcenc_class * const *ctx, void *iv, void *data, size_t len);
};
typedef struct br_block_cbcdec_class_ br_block_cbcdec_class;
struct br_block_cbcdec_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_cbcdec_class **ctx, const void *key, size_t key_len);
  void (*run)(const br_block_cbcdec_class * const *ctx, void *iv, void *data, size_t len);
};
typedef struct br_block_ctr_class_ br_block_ctr_class;
struct br_block_ctr_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_ctr_class **ctx, const void *key, size_t key_len);
  uint32_t (*run)(const br_block_ctr_class * const *ctx, const void *iv, uint32_t cc, void *data, size_t len);
};
typedef struct br_block_ctrcbc_class_ br_block_ctrcbc_class;
struct br_block_ctrcbc_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_ctrcbc_class **ctx, const void *key, size_t key_len);
  void (*encrypt)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *cbcmac, void *data, size_t len);
  void (*decrypt)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *cbcmac, void *data, size_t len);
  void (*ctr)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *data, size_t len);
  void (*mac)(const br_block_ctrcbc_class * const *ctx, void *cbcmac, const void *data, size_t len);
};
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_cbcenc_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_cbcdec_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_ctr_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_ctrcbc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_cbcenc_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_cbcdec_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_ctr_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_ctrcbc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_cbcenc_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_cbcdec_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_ctr_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_ctrcbc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_cbcenc_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_cbcdec_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_ctr_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_ctrcbc_keys;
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
  const br_block_cbcdec_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_x86ni_cbcdec_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_x86ni_ctr_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_x86ni_ctrcbc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_cbcenc_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_cbcdec_keys;
typedef struct 
{
  const br_block_ctr_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_ctr_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_ctrcbc_keys;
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
typedef union 
{
  const br_block_ctr_class *vtable;
  br_aes_big_ctr_keys c_big;
  br_aes_small_ctr_keys c_small;
  br_aes_ct_ctr_keys c_ct;
  br_aes_ct64_ctr_keys c_ct64;
  br_aes_x86ni_ctr_keys c_x86ni;
  br_aes_pwr8_ctr_keys c_pwr8;
} br_aes_gen_ctr_keys;
typedef union 
{
  const br_block_ctrcbc_class *vtable;
  br_aes_big_ctrcbc_keys c_big;
  br_aes_small_ctrcbc_keys c_small;
  br_aes_ct_ctrcbc_keys c_ct;
  br_aes_ct64_ctrcbc_keys c_ct64;
  br_aes_x86ni_ctrcbc_keys c_x86ni;
  br_aes_pwr8_ctrcbc_keys c_pwr8;
} br_aes_gen_ctrcbc_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_tab_cbcenc_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_tab_cbcdec_keys;
typedef struct 
{
  const br_block_cbcenc_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_ct_cbcenc_keys;
typedef struct 
{
  const br_block_cbcdec_class *vtable;
  uint32_t skey[96];
  unsigned int num_rounds;
} br_des_ct_cbcdec_keys;
typedef union 
{
  const br_block_cbcenc_class *vtable;
  br_des_tab_cbcenc_keys tab;
  br_des_ct_cbcenc_keys ct;
} br_des_gen_cbcenc_keys;
typedef union 
{
  const br_block_cbcdec_class *vtable;
  br_des_tab_cbcdec_keys c_tab;
  br_des_ct_cbcdec_keys c_ct;
} br_des_gen_cbcdec_keys;
typedef uint32_t (*br_chacha20_run)(const void *key, const void *iv, uint32_t cc, void *data, size_t len);
typedef void (*br_poly1305_run)(const void *key, const void *iv, void *data, size_t len, const void *aad, size_t aad_len, void *tag, br_chacha20_run ichacha, int encrypt);
typedef struct br_prng_class_ br_prng_class;
struct br_prng_class_
{
  size_t context_size;
  void (*init)(const br_prng_class **ctx, const void *params, const void *seed, size_t seed_len);
  void (*generate)(const br_prng_class **ctx, void *out, size_t len);
  void (*update)(const br_prng_class **ctx, const void *seed, size_t seed_len);
};
typedef struct 
{
  const br_prng_class *vtable;
  unsigned char K[64];
  unsigned char V[64];
  const br_hash_class *digest_class;
} br_hmac_drbg_context;
typedef struct 
{
  const void *data;
  size_t len;
} br_tls_prf_seed_chunk;
void br_tls10_prf(void *dst, size_t len, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed);
void br_tls12_sha256_prf(void *dst, size_t len, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed);
void br_tls12_sha384_prf(void *dst, size_t len, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed);
typedef void (*br_tls_prf_impl)(void *dst, size_t len, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed);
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
typedef uint32_t (*br_rsa_pkcs1_vrfy)(const unsigned char *x, size_t xlen, const unsigned char *hash_oid, size_t hash_len, const br_rsa_public_key *pk, unsigned char *hash_out);
typedef uint32_t (*br_rsa_private)(unsigned char *x, const br_rsa_private_key *sk);
typedef uint32_t (*br_rsa_pkcs1_sign)(const unsigned char *hash_oid, const unsigned char *hash, size_t hash_len, const br_rsa_private_key *sk, unsigned char *x);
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
typedef struct 
{
  uint32_t supported_curves;
  const unsigned char *(*generator)(int curve, size_t *len);
  const unsigned char *(*order)(int curve, size_t *len);
  size_t (*xoff)(int curve, size_t *len);
  uint32_t (*mul)(unsigned char *G, size_t Glen, const unsigned char *x, size_t xlen, int curve);
  size_t (*mulgen)(unsigned char *R, const unsigned char *x, size_t xlen, int curve);
  uint32_t (*muladd)(unsigned char *A, const unsigned char *B, size_t len, const unsigned char *x, size_t xlen, const unsigned char *y, size_t ylen, int curve);
} br_ec_impl;
typedef size_t (*br_ecdsa_sign)(const br_ec_impl *impl, const br_hash_class *hf, const void *hash_value, const br_ec_private_key *sk, void *sig);
typedef uint32_t (*br_ecdsa_vrfy)(const br_ec_impl *impl, const void *hash, size_t hash_len, const br_ec_public_key *pk, const void *sig, size_t sig_len);
size_t br_ecdsa_i31_sign_asn1(const br_ec_impl *impl, const br_hash_class *hf, const void *hash_value, const br_ec_private_key *sk, void *sig);
typedef struct 
{
  unsigned char key_type;
  union 
  {
    br_rsa_public_key rsa;
    br_ec_public_key ec;
  } key;
} br_x509_pkey;
typedef struct 
{
  unsigned char *data;
  size_t len;
} br_x500_name;
typedef struct 
{
  br_x500_name dn;
  unsigned int flags;
  br_x509_pkey pkey;
} br_x509_trust_anchor;
typedef struct br_x509_class_ br_x509_class;
struct br_x509_class_
{
  size_t context_size;
  void (*start_chain)(const br_x509_class **ctx, const char *server_name);
  void (*start_cert)(const br_x509_class **ctx, uint32_t length);
  void (*append)(const br_x509_class **ctx, const unsigned char *buf, size_t len);
  void (*end_cert)(const br_x509_class **ctx);
  unsigned int (*end_chain)(const br_x509_class **ctx);
  const br_x509_pkey *(*get_pkey)(const br_x509_class * const *ctx, unsigned int *usages);
};
typedef struct 
{
  unsigned char *data;
  size_t data_len;
} br_x509_certificate;
typedef struct br_sslrec_in_class_ br_sslrec_in_class;
struct br_sslrec_in_class_
{
  size_t context_size;
  int (*check_length)(const br_sslrec_in_class * const *ctx, size_t record_len);
  unsigned char *(*decrypt)(const br_sslrec_in_class **ctx, int record_type, unsigned int version, void *payload, size_t *len);
};
typedef struct br_sslrec_out_class_ br_sslrec_out_class;
struct br_sslrec_out_class_
{
  size_t context_size;
  void (*max_plaintext)(const br_sslrec_out_class * const *ctx, size_t *start, size_t *end);
  unsigned char *(*encrypt)(const br_sslrec_out_class **ctx, int record_type, unsigned int version, void *plaintext, size_t *len);
};
typedef struct 
{
  const br_sslrec_out_class *vtable;
} br_sslrec_out_clear_context;
typedef struct br_sslrec_in_cbc_class_ br_sslrec_in_cbc_class;
struct br_sslrec_in_cbc_class_
{
  br_sslrec_in_class inner;
  void (*init)(const br_sslrec_in_cbc_class **ctx, const br_block_cbcdec_class *bc_impl, const void *bc_key, size_t bc_key_len, const br_hash_class *dig_impl, const void *mac_key, size_t mac_key_len, size_t mac_out_len, const void *iv);
};
typedef struct br_sslrec_out_cbc_class_ br_sslrec_out_cbc_class;
struct br_sslrec_out_cbc_class_
{
  br_sslrec_out_class inner;
  void (*init)(const br_sslrec_out_cbc_class **ctx, const br_block_cbcenc_class *bc_impl, const void *bc_key, size_t bc_key_len, const br_hash_class *dig_impl, const void *mac_key, size_t mac_key_len, size_t mac_out_len, const void *iv);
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
typedef struct br_sslrec_in_gcm_class_ br_sslrec_in_gcm_class;
struct br_sslrec_in_gcm_class_
{
  br_sslrec_in_class inner;
  void (*init)(const br_sslrec_in_gcm_class **ctx, const br_block_ctr_class *bc_impl, const void *key, size_t key_len, br_ghash gh_impl, const void *iv);
};
typedef struct br_sslrec_out_gcm_class_ br_sslrec_out_gcm_class;
struct br_sslrec_out_gcm_class_
{
  br_sslrec_out_class inner;
  void (*init)(const br_sslrec_out_gcm_class **ctx, const br_block_ctr_class *bc_impl, const void *key, size_t key_len, br_ghash gh_impl, const void *iv);
};
typedef struct 
{
  union 
  {
    const void *gen;
    const br_sslrec_in_gcm_class *in;
    const br_sslrec_out_gcm_class *out;
  } vtable;
  uint64_t seq;
  union 
  {
    const br_block_ctr_class *vtable;
    br_aes_gen_ctr_keys aes;
  } bc;
  br_ghash gh;
  unsigned char iv[4];
  unsigned char h[16];
} br_sslrec_gcm_context;
typedef struct br_sslrec_in_chapol_class_ br_sslrec_in_chapol_class;
struct br_sslrec_in_chapol_class_
{
  br_sslrec_in_class inner;
  void (*init)(const br_sslrec_in_chapol_class **ctx, br_chacha20_run ichacha, br_poly1305_run ipoly, const void *key, const void *iv);
};
typedef struct br_sslrec_out_chapol_class_ br_sslrec_out_chapol_class;
struct br_sslrec_out_chapol_class_
{
  br_sslrec_out_class inner;
  void (*init)(const br_sslrec_out_chapol_class **ctx, br_chacha20_run ichacha, br_poly1305_run ipoly, const void *key, const void *iv);
};
typedef struct 
{
  union 
  {
    const void *gen;
    const br_sslrec_in_chapol_class *in;
    const br_sslrec_out_chapol_class *out;
  } vtable;
  uint64_t seq;
  unsigned char key[32];
  unsigned char iv[12];
  br_chacha20_run ichacha;
  br_poly1305_run ipoly;
} br_sslrec_chapol_context;
typedef struct br_sslrec_in_ccm_class_ br_sslrec_in_ccm_class;
struct br_sslrec_in_ccm_class_
{
  br_sslrec_in_class inner;
  void (*init)(const br_sslrec_in_ccm_class **ctx, const br_block_ctrcbc_class *bc_impl, const void *key, size_t key_len, const void *iv, size_t tag_len);
};
typedef struct br_sslrec_out_ccm_class_ br_sslrec_out_ccm_class;
struct br_sslrec_out_ccm_class_
{
  br_sslrec_out_class inner;
  void (*init)(const br_sslrec_out_ccm_class **ctx, const br_block_ctrcbc_class *bc_impl, const void *key, size_t key_len, const void *iv, size_t tag_len);
};
typedef struct 
{
  union 
  {
    const void *gen;
    const br_sslrec_in_ccm_class *in;
    const br_sslrec_out_ccm_class *out;
  } vtable;
  uint64_t seq;
  union 
  {
    const br_block_ctrcbc_class *vtable;
    br_aes_gen_ctrcbc_keys aes;
  } bc;
  unsigned char iv[4];
  size_t tag_len;
} br_sslrec_ccm_context;
typedef struct 
{
  unsigned char session_id[32];
  unsigned char session_id_len;
  uint16_t version;
  uint16_t cipher_suite;
  unsigned char master_secret[48];
} br_ssl_session_parameters;
typedef struct 
{
  int err;
  unsigned char *ibuf;
  unsigned char *obuf;
  size_t ibuf_len;
  size_t obuf_len;
  uint16_t max_frag_len;
  unsigned char log_max_frag_len;
  unsigned char peer_log_max_frag_len;
  size_t ixa;
  size_t ixb;
  size_t ixc;
  size_t oxa;
  size_t oxb;
  size_t oxc;
  unsigned char iomode;
  unsigned char incrypt;
  unsigned char shutdown_recv;
  unsigned char record_type_in;
  unsigned char record_type_out;
  uint16_t version_in;
  uint16_t version_out;
  union 
  {
    const br_sslrec_in_class *vtable;
    br_sslrec_in_cbc_context cbc;
    br_sslrec_gcm_context gcm;
    br_sslrec_chapol_context chapol;
    br_sslrec_ccm_context ccm;
  } in;
  union 
  {
    const br_sslrec_out_class *vtable;
    br_sslrec_out_clear_context clear;
    br_sslrec_out_cbc_context cbc;
    br_sslrec_gcm_context gcm;
    br_sslrec_chapol_context chapol;
    br_sslrec_ccm_context ccm;
  } out;
  unsigned char application_data;
  br_hmac_drbg_context rng;
  int rng_init_done;
  int rng_os_rand_done;
  uint16_t version_min;
  uint16_t version_max;
  uint16_t suites_buf[48];
  unsigned char suites_num;
  char server_name[256];
  unsigned char client_random[32];
  unsigned char server_random[32];
  br_ssl_session_parameters session;
  unsigned char ecdhe_curve;
  unsigned char ecdhe_point[133];
  unsigned char ecdhe_point_len;
  unsigned char reneg;
  unsigned char saved_finished[24];
  uint32_t flags;
  struct 
  {
    uint32_t *dp;
    uint32_t *rp;
    const unsigned char *ip;
  } cpu;
  uint32_t dp_stack[32];
  uint32_t rp_stack[32];
  unsigned char pad[512];
  unsigned char *hbuf_in;
  unsigned char *hbuf_out;
  unsigned char *saved_hbuf_out;
  size_t hlen_in;
  size_t hlen_out;
  void (*hsrun)(void *ctx);
  unsigned char action;
  unsigned char alert;
  unsigned char close_received;
  br_multihash_context mhash;
  const br_x509_class **x509ctx;
  const br_x509_certificate *chain;
  size_t chain_len;
  const unsigned char *cert_cur;
  size_t cert_len;
  const char **protocol_names;
  uint16_t protocol_names_num;
  uint16_t selected_protocol;
  br_tls_prf_impl prf10;
  br_tls_prf_impl prf_sha256;
  br_tls_prf_impl prf_sha384;
  const br_block_cbcenc_class *iaes_cbcenc;
  const br_block_cbcdec_class *iaes_cbcdec;
  const br_block_ctr_class *iaes_ctr;
  const br_block_ctrcbc_class *iaes_ctrcbc;
  const br_block_cbcenc_class *ides_cbcenc;
  const br_block_cbcdec_class *ides_cbcdec;
  br_ghash ighash;
  br_chacha20_run ichacha;
  br_poly1305_run ipoly;
  const br_sslrec_in_cbc_class *icbc_in;
  const br_sslrec_out_cbc_class *icbc_out;
  const br_sslrec_in_gcm_class *igcm_in;
  const br_sslrec_out_gcm_class *igcm_out;
  const br_sslrec_in_chapol_class *ichapol_in;
  const br_sslrec_out_chapol_class *ichapol_out;
  const br_sslrec_in_ccm_class *iccm_in;
  const br_sslrec_out_ccm_class *iccm_out;
  const br_ec_impl *iec;
  br_rsa_pkcs1_vrfy irsavrfy;
  br_ecdsa_vrfy iecdsa;
} br_ssl_engine_context;
inline static void br_ssl_engine_set_versions(br_ssl_engine_context *cc, unsigned int version_min, unsigned int version_max)
{
  cc->version_min = version_min;
  cc->version_max = version_max;
}

void br_ssl_engine_set_suites(br_ssl_engine_context *cc, const uint16_t *suites, size_t suites_num);
inline static void br_ssl_engine_set_hash(br_ssl_engine_context *ctx, int id, const br_hash_class *impl)
{
  br_multihash_setimpl(&ctx->mhash, id, impl);
}

inline static void br_ssl_engine_set_prf10(br_ssl_engine_context *cc, br_tls_prf_impl impl)
{
  cc->prf10 = impl;
}

inline static void br_ssl_engine_set_prf_sha256(br_ssl_engine_context *cc, br_tls_prf_impl impl)
{
  cc->prf_sha256 = impl;
}

inline static void br_ssl_engine_set_prf_sha384(br_ssl_engine_context *cc, br_tls_prf_impl impl)
{
  cc->prf_sha384 = impl;
}

void br_ssl_engine_set_default_aes_cbc(br_ssl_engine_context *cc);
void br_ssl_engine_set_default_aes_gcm(br_ssl_engine_context *cc);
void br_ssl_engine_set_default_des_cbc(br_ssl_engine_context *cc);
void br_ssl_engine_set_default_chapol(br_ssl_engine_context *cc);
void br_ssl_engine_set_default_aes_ccm(br_ssl_engine_context *cc);
void br_ssl_engine_set_default_ec(br_ssl_engine_context *cc);
inline static const br_ec_impl *br_ssl_engine_get_ec(br_ssl_engine_context *cc)
{
  return cc->iec;
}

typedef uint16_t br_suite_translated[2];
typedef struct br_ssl_server_context_ br_ssl_server_context;
typedef struct 
{
  uint16_t cipher_suite;
  unsigned int algo_id;
  const br_x509_certificate *chain;
  size_t chain_len;
} br_ssl_server_choices;
typedef struct br_ssl_server_policy_class_ br_ssl_server_policy_class;
struct br_ssl_server_policy_class_
{
  size_t context_size;
  int (*choose)(const br_ssl_server_policy_class **pctx, const br_ssl_server_context *cc, br_ssl_server_choices *choices);
  uint32_t (*do_keyx)(const br_ssl_server_policy_class **pctx, unsigned char *data, size_t *len);
  size_t (*do_sign)(const br_ssl_server_policy_class **pctx, unsigned int algo_id, unsigned char *data, size_t hv_len, size_t len);
};
typedef struct 
{
  const br_ssl_server_policy_class *vtable;
  const br_x509_certificate *chain;
  size_t chain_len;
  const br_rsa_private_key *sk;
  unsigned int allowed_usages;
  br_rsa_private irsacore;
  br_rsa_pkcs1_sign irsasign;
} br_ssl_server_policy_rsa_context;
typedef struct 
{
  const br_ssl_server_policy_class *vtable;
  const br_x509_certificate *chain;
  size_t chain_len;
  const br_ec_private_key *sk;
  unsigned int allowed_usages;
  unsigned int cert_issuer_key_type;
  const br_multihash_context *mhash;
  const br_ec_impl *iec;
  br_ecdsa_sign iecdsa;
} br_ssl_server_policy_ec_context;
typedef struct br_ssl_session_cache_class_ br_ssl_session_cache_class;
struct br_ssl_session_cache_class_
{
  size_t context_size;
  void (*save)(const br_ssl_session_cache_class **ctx, br_ssl_server_context *server_ctx, const br_ssl_session_parameters *params);
  int (*load)(const br_ssl_session_cache_class **ctx, br_ssl_server_context *server_ctx, br_ssl_session_parameters *params);
};
struct br_ssl_server_context_
{
  br_ssl_engine_context eng;
  uint16_t client_max_version;
  const br_ssl_session_cache_class **cache_vtable;
  br_suite_translated client_suites[48];
  unsigned char client_suites_num;
  uint32_t hashes;
  uint32_t curves;
  const br_ssl_server_policy_class **policy_vtable;
  uint16_t sign_hash_id;
  union 
  {
    const br_ssl_server_policy_class *vtable;
    br_ssl_server_policy_rsa_context single_rsa;
    br_ssl_server_policy_ec_context single_ec;
  } chain_handler;
  unsigned char ecdhe_key[70];
  size_t ecdhe_key_len;
  const br_x500_name *ta_names;
  const br_x509_trust_anchor *tas;
  size_t num_tas;
  size_t cur_dn_index;
  const unsigned char *cur_dn;
  size_t cur_dn_len;
  unsigned char hash_CV[64];
  size_t hash_CV_len;
  int hash_CV_id;
};
void br_ssl_server_zero(br_ssl_server_context *cc);
void br_ssl_server_set_single_ec(br_ssl_server_context *cc, const br_x509_certificate *chain, size_t chain_len, const br_ec_private_key *sk, unsigned int allowed_usages, unsigned int cert_issuer_key_type, const br_ec_impl *iec, br_ecdsa_sign iecdsa);
void br_ssl_server_init_full_ec(br_ssl_server_context *cc, const br_x509_certificate *chain, size_t chain_len, unsigned int cert_issuer_key_type, const br_ec_private_key *sk)
{
  static const uint16_t suites[] = {0xCCA9, 0xC02B, 0xC02C, 0xC0AC, 0xC0AD, 0xC0AE, 0xC0AF, 0xC023, 0xC024, 0xC009, 0xC00A, 0xC02D, 0xC031, 0xC02E, 0xC032, 0xC025, 0xC029, 0xC026, 0xC02A, 0xC004, 0xC00E, 0xC005, 0xC00F, 0xC008, 0xC003, 0xC00D};
  static const br_hash_class *hashes[] = {&br_md5_vtable, &br_sha1_vtable, &br_sha224_vtable, &br_sha256_vtable, &br_sha384_vtable, &br_sha512_vtable};
  int id;
  br_ssl_server_zero(cc);
  br_ssl_engine_set_versions(&cc->eng, 0x0301, 0x0303);
  br_ssl_engine_set_suites(&cc->eng, suites, (sizeof(suites)) / (sizeof(suites[0])));
  br_ssl_engine_set_default_ec(&cc->eng);
  br_ssl_server_set_single_ec(cc, chain, chain_len, sk, 0x10 | 0x20, cert_issuer_key_type, br_ssl_engine_get_ec(&cc->eng), br_ecdsa_i31_sign_asn1);
  for (id = 1; id <= 6; id++)
  {
    const br_hash_class *hc;
    hc = hashes[id - 1];
    br_ssl_engine_set_hash(&cc->eng, id, hc);
  }

  br_ssl_engine_set_prf10(&cc->eng, &br_tls10_prf);
  br_ssl_engine_set_prf_sha256(&cc->eng, &br_tls12_sha256_prf);
  br_ssl_engine_set_prf_sha384(&cc->eng, &br_tls12_sha384_prf);
  br_ssl_engine_set_default_aes_cbc(&cc->eng);
  br_ssl_engine_set_default_aes_ccm(&cc->eng);
  br_ssl_engine_set_default_aes_gcm(&cc->eng);
  br_ssl_engine_set_default_des_cbc(&cc->eng);
  br_ssl_engine_set_default_chapol(&cc->eng);
}

