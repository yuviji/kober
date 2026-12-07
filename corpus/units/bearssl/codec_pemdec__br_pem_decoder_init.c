typedef unsigned long size_t;
typedef unsigned int uint32_t;
void br_pem_decoder_init_main(void *t0ctx);
void br_pem_decoder_run(void *t0ctx);
void *memset(void *, int, size_t);
typedef struct 
{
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
  void (*dest)(void *dest_ctx, const void *src, size_t len);
  void *dest_ctx;
  unsigned char event;
  char name[128];
  unsigned char buf[255];
  size_t ptr;
} br_pem_decoder_context;
void br_pem_decoder_init(br_pem_decoder_context *ctx)
{
  memset(ctx, 0, sizeof(*ctx));
  ctx->cpu.dp = &ctx->dp_stack[0];
  ctx->cpu.rp = &ctx->rp_stack[0];
  br_pem_decoder_init_main(&ctx->cpu);
  br_pem_decoder_run(&ctx->cpu);
}

