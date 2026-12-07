typedef unsigned long size_t;
typedef unsigned int uint32_t;
void br_skey_decoder_init_main(void *t0ctx);
void br_skey_decoder_run(void *t0ctx);
void *memset(void *, int, size_t);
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
  int curve;
  unsigned char *x;
  size_t xlen;
} br_ec_private_key;
typedef struct 
{
  union 
  {
    br_rsa_private_key rsa;
    br_ec_private_key ec;
  } key;
  struct 
  {
    uint32_t *dp;
    uint32_t *rp;
    const unsigned char *ip;
  } cpu;
  uint32_t dp_stack[32];
  uint32_t rp_stack[32];
  int err;
  const unsigned char *hbuf;
  size_t hlen;
  unsigned char pad[256];
  unsigned char key_type;
  unsigned char key_data[3 * 512];
} br_skey_decoder_context;
void br_skey_decoder_init(br_skey_decoder_context *ctx)
{
  memset(ctx, 0, sizeof(*ctx));
  ctx->cpu.dp = &ctx->dp_stack[0];
  ctx->cpu.rp = &ctx->rp_stack[0];
  br_skey_decoder_init_main(&ctx->cpu);
  br_skey_decoder_run(&ctx->cpu);
}

