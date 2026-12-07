typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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
  const br_block_ctrcbc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_ctrcbc_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_small_ctrcbc_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_ct_ctrcbc_keys;
typedef struct 
{
  const br_block_ctrcbc_class *vtable;
  uint64_t skey[30];
  unsigned int num_rounds;
} br_aes_ct64_ctrcbc_keys;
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
  const br_block_ctrcbc_class *vtable;
  union 
  {
    unsigned char skni[16 * 15];
  } skey;
  unsigned int num_rounds;
} br_aes_pwr8_ctrcbc_keys;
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
  const br_block_ctrcbc_class **bctx;
  unsigned char ctr[16];
  unsigned char cbcmac[16];
  unsigned char tagmask[16];
  unsigned char buf[16];
  size_t ptr;
  size_t tag_len;
} br_ccm_context;
void br_ccm_init(br_ccm_context *ctx, const br_block_ctrcbc_class **bctx);
int br_ccm_reset(br_ccm_context *ctx, const void *nonce, size_t nonce_len, uint64_t aad_len, uint64_t data_len, size_t tag_len);
void br_ccm_aad_inject(br_ccm_context *ctx, const void *data, size_t len);
void br_ccm_flip(br_ccm_context *ctx);
void br_ccm_run(br_ccm_context *ctx, int encrypt, void *data, size_t len);
uint32_t br_ccm_check_tag(br_ccm_context *ctx, const void *tag);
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
extern const br_sslrec_in_ccm_class br_sslrec_in_ccm_vtable;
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

static void gen_ccm_init(br_sslrec_ccm_context *cc, const br_block_ctrcbc_class *bc_impl, const void *key, size_t key_len, const void *iv, size_t tag_len)
{
  cc->seq = 0;
  bc_impl->init(&cc->bc.vtable, key, key_len);
  memcpy(cc->iv, iv, sizeof(cc->iv));
  cc->tag_len = tag_len;
}

void in_ccm_init(br_sslrec_ccm_context *cc, const br_block_ctrcbc_class *bc_impl, const void *key, size_t key_len, const void *iv, size_t tag_len)
{
  cc->vtable.in = &br_sslrec_in_ccm_vtable;
  gen_ccm_init(cc, bc_impl, key, key_len, iv, tag_len);
}

static int ccm_check_length(const br_sslrec_ccm_context *cc, size_t rlen)
{
  size_t over;
  over = 8 + cc->tag_len;
  return (rlen >= over) && (rlen <= (16384 + over));
}

static unsigned char *ccm_decrypt(br_sslrec_ccm_context *cc, int record_type, unsigned int version, void *data, size_t *data_len)
{
  br_ccm_context zc;
  unsigned char *buf;
  unsigned char nonce[12];
  unsigned char header[13];
  size_t len;
  buf = ((unsigned char *) data) + 8;
  len = (*data_len) - (8 + cc->tag_len);
  memcpy(nonce, cc->iv, sizeof(cc->iv));
  memcpy(nonce + 4, data, 8);
  br_enc64be(header, cc->seq++);
  header[8] = (unsigned char) record_type;
  br_enc16be(header + 9, version);
  br_enc16be(header + 11, len);
  br_ccm_init(&zc, &cc->bc.vtable);
  br_ccm_reset(&zc, nonce, sizeof(nonce), sizeof(header), len, cc->tag_len);
  br_ccm_aad_inject(&zc, header, sizeof(header));
  br_ccm_flip(&zc);
  br_ccm_run(&zc, 0, buf, len);
  if (!br_ccm_check_tag(&zc, buf + len))
  {
    return (void *) 0;
  }
  *data_len = len;
  return buf;
}

const br_sslrec_in_ccm_class br_sslrec_in_ccm_vtable = {{sizeof(br_sslrec_ccm_context), (int (*)(const br_sslrec_in_class * const *, size_t)) (&ccm_check_length), (unsigned char *(*)(const br_sslrec_in_class **, int, unsigned int, void *, size_t *)) (&ccm_decrypt)}, (void (*)(const br_sslrec_in_ccm_class **, const br_block_ctrcbc_class *, const void *, size_t, const void *, size_t)) (&in_ccm_init)};
