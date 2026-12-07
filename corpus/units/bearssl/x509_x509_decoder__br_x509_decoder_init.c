typedef unsigned long size_t;
typedef unsigned int uint32_t;
void br_x509_decoder_init_main(void *t0ctx);
void br_x509_decoder_run(void *t0ctx);
void *memset(void *, int, size_t);
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
typedef struct 
{
  int curve;
  unsigned char *q;
  size_t qlen;
} br_ec_public_key;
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
  br_x509_pkey pkey;
  struct 
  {
    uint32_t *dp;
    uint32_t *rp;
    const unsigned char *ip;
  } cpu;
  uint32_t dp_stack[32];
  uint32_t rp_stack[32];
  int err;
  unsigned char pad[256];
  unsigned char decoded;
  uint32_t notbefore_days;
  uint32_t notbefore_seconds;
  uint32_t notafter_days;
  uint32_t notafter_seconds;
  unsigned char isCA;
  unsigned char copy_dn;
  void *append_dn_ctx;
  void (*append_dn)(void *ctx, const void *buf, size_t len);
  const unsigned char *hbuf;
  size_t hlen;
  unsigned char pkey_data[520];
  unsigned char signer_key_type;
  unsigned char signer_hash_id;
} br_x509_decoder_context;
void br_x509_decoder_init(br_x509_decoder_context *ctx, void (*append_dn)(void *ctx, const void *buf, size_t len), void *append_dn_ctx)
{
  memset(ctx, 0, sizeof(*ctx));
  ctx->append_dn = append_dn;
  ctx->append_dn_ctx = append_dn_ctx;
  ctx->cpu.dp = &ctx->dp_stack[0];
  ctx->cpu.rp = &ctx->rp_stack[0];
  br_x509_decoder_init_main(&ctx->cpu);
  br_x509_decoder_run(&ctx->cpu);
}

