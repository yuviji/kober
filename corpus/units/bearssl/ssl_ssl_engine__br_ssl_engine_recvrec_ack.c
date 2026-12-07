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
typedef struct 
{
  unsigned char buf[128];
  uint64_t count;
  uint32_t val_32[25];
  uint64_t val_64[16];
  const br_hash_class *impl[6];
} br_multihash_context;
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
typedef void (*br_tls_prf_impl)(void *dst, size_t len, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed);
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
typedef uint32_t (*br_rsa_pkcs1_vrfy)(const unsigned char *x, size_t xlen, const unsigned char *hash_oid, size_t hash_len, const br_rsa_public_key *pk, unsigned char *hash_out);
typedef struct 
{
  int curve;
  unsigned char *q;
  size_t qlen;
} br_ec_public_key;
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
typedef uint32_t (*br_ecdsa_vrfy)(const br_ec_impl *impl, const void *hash, size_t hash_len, const br_ec_public_key *pk, const void *sig, size_t sig_len);
typedef struct 
{
  unsigned char key_type;
  union 
  {
    br_rsa_public_key rsa;
    br_ec_public_key ec;
  } key;
} br_x509_pkey;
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
inline static unsigned int br_dec16be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((unsigned int) buf[0]) << 8) | ((unsigned int) buf[1]);
}

void br_ssl_engine_fail(br_ssl_engine_context *cc, int err);
inline static int br_ssl_engine_closed(const br_ssl_engine_context *cc)
{
  return cc->iomode == 0;
}

inline static int br_ssl_engine_has_pld_to_send(const br_ssl_engine_context *rc)
{
  return (rc->oxa != rc->oxb) && (rc->oxa != rc->oxc);
}

static void make_ready_in(br_ssl_engine_context *rc)
{
  rc->ixa = (rc->ixb = 0);
  rc->ixc = 5;
  if (rc->iomode == 1)
  {
    rc->iomode = 3;
  }
}

static void recvrec_ack(br_ssl_engine_context *rc, size_t len)
{
  unsigned char *pbuf;
  size_t pbuf_len;
  if ((rc->iomode == 3) && (rc->ibuf == rc->obuf))
  {
    rc->iomode = 1;
  }
  rc->ixb = (rc->ixa += len);
  rc->ixc -= len;
  if (rc->ixa < 5)
  {
    return;
  }
  if (rc->ixa == 5)
  {
    unsigned int version;
    unsigned int rlen;
    rc->record_type_in = rc->ibuf[0];
    version = br_dec16be(rc->ibuf + 1);
    if ((version >> 8) != 3)
    {
      br_ssl_engine_fail(rc, 3);
      return;
    }
    if ((rc->version_in != 0) && (rc->version_in != version))
    {
      br_ssl_engine_fail(rc, 4);
      return;
    }
    rc->version_in = version;
    rlen = br_dec16be(rc->ibuf + 3);
    if (rc->incrypt)
    {
      if (!rc->in.vtable->check_length(&rc->in.vtable, rlen))
      {
        br_ssl_engine_fail(rc, 5);
        return;
      }
      if (rlen > (rc->ibuf_len - 5))
      {
        br_ssl_engine_fail(rc, 6);
        return;
      }
    }
    else
    {
      if (rlen > 16384)
      {
        br_ssl_engine_fail(rc, 5);
        return;
      }
    }
    if (rlen == 0)
    {
      make_ready_in(rc);
    }
    else
    {
      rc->ixa = (rc->ixb = 5);
      rc->ixc = rlen;
    }
    return;
  }
  if (!rc->incrypt)
  {
    rc->ixa = 5;
    return;
  }
  if (rc->ixc != 0)
  {
    return;
  }
  pbuf_len = rc->ixa - 5;
  pbuf = rc->in.vtable->decrypt(&rc->in.vtable, rc->record_type_in, rc->version_in, rc->ibuf + 5, &pbuf_len);
  if (pbuf == 0)
  {
    br_ssl_engine_fail(rc, 7);
    return;
  }
  rc->ixa = (size_t) (pbuf - rc->ibuf);
  rc->ixb = rc->ixa + pbuf_len;
  if (rc->ixa == rc->ixb)
  {
    make_ready_in(rc);
  }
}

static unsigned char *recvpld_buf(const br_ssl_engine_context *rc, size_t *len)
{
  switch (rc->iomode)
  {
    case 1:

    case 3:
      *len = rc->ixb - rc->ixa;
      return ((*len) == 0) ? ((void *) 0) : (rc->ibuf + rc->ixa);

    default:
      *len = 0;
      return (void *) 0;

  }

}

static void recvpld_ack(br_ssl_engine_context *rc, size_t len)
{
  rc->ixa += len;
  if (rc->ixa == rc->ixb)
  {
    if (rc->ixc == 0)
    {
      make_ready_in(rc);
    }
    else
    {
      rc->ixa = (rc->ixb = 5);
    }
  }
}

static unsigned char *sendpld_buf(const br_ssl_engine_context *rc, size_t *len)
{
  switch (rc->iomode)
  {
    case 2:

    case 3:
      *len = rc->oxb - rc->oxa;
      return ((*len) == 0) ? ((void *) 0) : (rc->obuf + rc->oxa);

    default:
      *len = 0;
      return (void *) 0;

  }

}

static void sendpld_flush(br_ssl_engine_context *rc, int force)
{
  size_t xlen;
  unsigned char *buf;
  if (rc->oxa == rc->oxb)
  {
    return;
  }
  xlen = rc->oxa - rc->oxc;
  if ((xlen == 0) && (!force))
  {
    return;
  }
  buf = rc->out.vtable->encrypt(&rc->out.vtable, rc->record_type_out, rc->version_out, rc->obuf + rc->oxc, &xlen);
  rc->oxb = (rc->oxa = (size_t) (buf - rc->obuf));
  rc->oxc = rc->oxa + xlen;
}

static void sendpld_ack(br_ssl_engine_context *rc, size_t len)
{
  if ((rc->iomode == 3) && (rc->ibuf == rc->obuf))
  {
    rc->iomode = 2;
  }
  rc->oxa += len;
  if (rc->oxa >= rc->oxb)
  {
    rc->oxb = rc->oxa + 1;
    sendpld_flush(rc, 0);
  }
}

static void jump_handshake(br_ssl_engine_context *cc, int action)
{
  for (;;)
  {
    size_t hlen_in;
    size_t hlen_out;
    cc->hbuf_in = recvpld_buf(cc, &hlen_in);
    if ((cc->hbuf_in != ((void *) 0)) && (cc->record_type_in == 23))
    {
      hlen_in = 0;
    }
    cc->saved_hbuf_out = (cc->hbuf_out = sendpld_buf(cc, &hlen_out));
    if ((cc->hbuf_out != ((void *) 0)) && br_ssl_engine_has_pld_to_send(cc))
    {
      hlen_out = 0;
    }
    cc->hlen_in = hlen_in;
    cc->hlen_out = hlen_out;
    cc->action = action;
    cc->hsrun(&cc->cpu);
    if (br_ssl_engine_closed(cc))
    {
      return;
    }
    if (cc->hbuf_out != cc->saved_hbuf_out)
    {
      sendpld_ack(cc, cc->hbuf_out - cc->saved_hbuf_out);
    }
    if (hlen_in != cc->hlen_in)
    {
      recvpld_ack(cc, hlen_in - cc->hlen_in);
      if (cc->hlen_in == 0)
      {
        action = 0;
        continue;
      }
    }
    break;
  }

}

void br_ssl_engine_recvrec_ack(br_ssl_engine_context *cc, size_t len)
{
  unsigned char *buf;
  recvrec_ack(cc, len);
  if (br_ssl_engine_closed(cc))
  {
    return;
  }
  buf = recvpld_buf(cc, &len);
  if (buf != ((void *) 0))
  {
    switch (cc->record_type_in)
    {
      case 20:

      case 21:

      case 22:
        jump_handshake(cc, 0);
        break;

      case 23:
        if (cc->application_data == 1)
      {
        break;
      }
        if (cc->application_data == 2)
      {
        recvpld_ack(cc, len);
        break;
      }

      default:
        br_ssl_engine_fail(cc, 10);
        break;

    }

  }
}

