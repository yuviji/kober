typedef unsigned long size_t;
typedef unsigned int uint32_t;
void br_pem_decoder_run(void *t0ctx);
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
size_t br_pem_decoder_push(br_pem_decoder_context *ctx, const void *data, size_t len)
{
  if (ctx->event)
  {
    return 0;
  }
  ctx->hbuf = data;
  ctx->hlen = len;
  br_pem_decoder_run(&ctx->cpu);
  return len - ctx->hlen;
}

