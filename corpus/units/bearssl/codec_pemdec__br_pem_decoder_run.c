typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef struct 
{
  uint32_t *dp;
  uint32_t *rp;
  const unsigned char *ip;
} t0_context;
static uint32_t t0_parse7E_unsigned(const unsigned char **p)
{
  uint32_t x;
  x = 0;
  for (;;)
  {
    unsigned int y;
    y = *((*p)++);
    x = (x << 7) | ((uint32_t) (y & 0x7F));
    if (y < 0x80)
    {
      return x;
    }
  }

}

static int32_t t0_parse7E_signed(const unsigned char **p)
{
  int neg;
  uint32_t x;
  neg = ((*(*p)) >> 6) & 1;
  x = (uint32_t) (-neg);
  for (;;)
  {
    unsigned int y;
    y = *((*p)++);
    x = (x << 7) | ((uint32_t) (y & 0x7F));
    if (y < 0x80)
    {
      if (neg)
      {
        return (-((int32_t) (~x))) - 1;
      }
      else
      {
        return (int32_t) x;
      }
    }
  }

}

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
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

static const unsigned char t0_datablock[] = {0x00, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x00, 0x2D, 0x2D, 0x2D, 0x2D, 0x45, 0x4E, 0x44, 0x20, 0x00};
static const unsigned char t0_codeblock[] = {0x00, 0x01, 0x00, 0x09, 0x00, 0x00, 0x01, 0x01, 0x07, 0x00, 0x00, 0x01, 0x01, 0x08, 0x00, 0x00, 0x13, 0x13, 0x00, 0x00, 0x01, (unsigned char) (((((uint32_t) __builtin_offsetof(br_pem_decoder_context, event)) >> 7) & 0x7F) | 0x80), (unsigned char) ((((uint32_t) __builtin_offsetof(br_pem_decoder_context, event)) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) (((((uint32_t) __builtin_offsetof(br_pem_decoder_context, name)) >> 7) & 0x7F) | 0x80), (unsigned char) ((((uint32_t) __builtin_offsetof(br_pem_decoder_context, name)) >> 0) & 0x7F), 0x00, 0x00, 0x05, 0x14, 0x2C, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x03, 0x13, 0x04, 0x76, 0x01, 0x2D, 0x0C, 0x06, 0x05, 0x2E, 0x01, 0x03, 0x2D, 0x00, 0x01, 0x0D, 0x27, 0x05, 0x04, 0x01, 0x03, 0x2D, 0x00, 0x15, 0x2E, 0x01, 0x02, 0x2D, 0x00, 0x01, 0x01, 0x7F, 0x03, 0x00, 0x25, 0x01, 0x00, 0x18, 0x0D, 0x06, 0x03, 0x13, 0x04, 0x3C, 0x01, 0x7F, 0x18, 0x0D, 0x06, 0x13, 0x13, 0x02, 0x00, 0x05, 0x06, 0x2E, 0x01, 0x03, 0x2D, 0x04, 0x03, 0x01, 0x7F, 0x23, 0x01, 0x00, 0x00, 0x04, 0x23, 0x01, 0x01, 0x18, 0x0D, 0x06, 0x09, 0x13, 0x01, 0x00, 0x23, 0x01, 0x00, 0x00, 0x04, 0x14, 0x01, 0x02, 0x18, 0x0D, 0x06, 0x06, 0x13, 0x01, 0x7F, 0x00, 0x04, 0x08, 0x13, 0x01, 0x03, 0x2D, 0x01, 0x00, 0x00, 0x13, 0x01, 0x00, 0x03, 0x00, 0x04, 0xFF, 0x33, 0x01, 0x2C, 0x14, 0x01, 0x2D, 0x0D, 0x06, 0x04, 0x13, 0x01, 0x7F, 0x00, 0x14, 0x31, 0x06, 0x02, 0x13, 0x29, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x04, 0x13, 0x01, 0x02, 0x00, 0x16, 0x14, 0x1D, 0x06, 0x05, 0x13, 0x2E, 0x01, 0x03, 0x00, 0x03, 0x00, 0x29, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x04, 0x13, 0x01, 0x03, 0x00, 0x16, 0x14, 0x1D, 0x06, 0x05, 0x13, 0x2E, 0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x06, 0x0A, 0x07, 0x03, 0x00, 0x29, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x04, 0x13, 0x01, 0x03, 0x00, 0x14, 0x01, 0x3D, 0x0D, 0x06, 0x2E, 0x13, 0x29, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x04, 0x13, 0x01, 0x03, 0x00, 0x2F, 0x05, 0x04, 0x13, 0x01, 0x03, 0x00, 0x01, 0x3D, 0x0C, 0x06, 0x03, 0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x0F, 0x10, 0x06, 0x03, 0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x04, 0x0F, 0x1C, 0x01, 0x01, 0x00, 0x16, 0x14, 0x1D, 0x06, 0x05, 0x13, 0x2E, 0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x06, 0x0A, 0x07, 0x03, 0x00, 0x29, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x04, 0x13, 0x01, 0x03, 0x00, 0x14, 0x01, 0x3D, 0x0D, 0x06, 0x20, 0x13, 0x2F, 0x05, 0x03, 0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x03, 0x10, 0x06, 0x03, 0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x0A, 0x0F, 0x1C, 0x02, 0x00, 0x01, 0x02, 0x0F, 0x1C, 0x01, 0x01, 0x00, 0x16, 0x14, 0x1D, 0x06, 0x05, 0x13, 0x2E, 0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x06, 0x0A, 0x07, 0x03, 0x00, 0x02, 0x00, 0x01, 0x10, 0x0F, 0x1C, 0x02, 0x00, 0x01, 0x08, 0x0F, 0x1C, 0x02, 0x00, 0x1C, 0x01, 0x00, 0x00, 0x00, 0x28, 0x01, 0x01, 0x2D, 0x24, 0x06, 0x02, 0x04, 0x7B, 0x04, 0x75, 0x00, 0x14, 0x12, 0x2A, 0x14, 0x05, 0x04, 0x20, 0x01, 0x7F, 0x00, 0x2C, 0x2A, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x05, 0x13, 0x20, 0x01, 0x00, 0x00, 0x0D, 0x05, 0x05, 0x13, 0x2E, 0x01, 0x00, 0x00, 0x1E, 0x04, 0x5E, 0x00, 0x01, 0x01, 0x27, 0x06, 0x0B, 0x22, 0x01, 0x80, 0x7F, 0x2B, 0x14, 0x06, 0x02, 0x30, 0x00, 0x13, 0x04, 0x6E, 0x00, 0x2C, 0x14, 0x31, 0x05, 0x01, 0x00, 0x13, 0x04, 0x77, 0x00, 0x14, 0x14, 0x01, 0x80, 0x61, 0x0E, 0x1B, 0x01, 0x80, 0x7A, 0x0B, 0x10, 0x06, 0x03, 0x01, 0x20, 0x08, 0x00, 0x01, 0x14, 0x03, 0x00, 0x1B, 0x18, 0x05, 0x05, 0x20, 0x2E, 0x01, 0x00, 0x00, 0x2C, 0x14, 0x01, 0x0A, 0x0D, 0x06, 0x06, 0x20, 0x02, 0x00, 0x1B, 0x08, 0x00, 0x14, 0x01, 0x0D, 0x0D, 0x06, 0x03, 0x13, 0x04, 0x03, 0x2A, 0x18, 0x1A, 0x1E, 0x1B, 0x1F, 0x1B, 0x04, 0x59, 0x00, 0x19, 0x14, 0x1D, 0x05, 0x01, 0x00, 0x13, 0x11, 0x04, 0x76, 0x00, 0x21, 0x1A, 0x11, 0x00, 0x00, 0x2C, 0x01, 0x0A, 0x0C, 0x06, 0x02, 0x04, 0x78, 0x00, 0x01, 0x01, 0x7F, 0x03, 0x00, 0x2C, 0x14, 0x01, 0x0A, 0x0C, 0x06, 0x09, 0x31, 0x05, 0x04, 0x01, 0x00, 0x03, 0x00, 0x04, 0x70, 0x13, 0x02, 0x00, 0x00, 0x00, 0x14, 0x06, 0x14, 0x1F, 0x14, 0x22, 0x07, 0x17, 0x01, 0x2D, 0x0C, 0x06, 0x08, 0x22, 0x07, 0x1E, 0x01, 0x00, 0x1B, 0x1A, 0x00, 0x04, 0x69, 0x22, 0x1A, 0x00, 0x00, 0x14, 0x01, 0x0A, 0x0C, 0x1B, 0x01, 0x20, 0x0B, 0x10, 0x00};
static const uint16_t t0_caddr[] = {0, 5, 10, 15, 19, 24, 29, 67, 149, 384, 396, 431, 450, 460, 479, 523, 534, 539, 549, 574, 601};
void br_pem_decoder_run(void *t0ctx)
{
  uint32_t *dp;
  uint32_t *rp;
  const unsigned char *ip;
  dp = ((t0_context *) t0ctx)->dp;
  rp = ((t0_context *) t0ctx)->rp;
  ip = ((t0_context *) t0ctx)->ip;
  goto t0_next;
  for (;;)
  {
    uint32_t t0x;
    t0_next:
    t0x = *((*(&ip))++);

    if (t0x < 29)
    {
      switch (t0x)
      {
        int32_t t0off;
        case 0:
          t0x = *(--rp);
          rp -= t0x >> 16;
          t0x &= 0xFFFF;
          if (t0x == 0)
        {
          ip = (void *) 0;
          goto t0_exit;
        }
          ip = &t0_codeblock[t0x];
          break;

        case 1:
          do
        {
          *((int32_t *) dp) = t0_parse7E_signed(&ip);
          dp++;
        }
        while (0);
          break;

        case 2:
          do
        {
          *dp = *((rp - 2) - t0_parse7E_unsigned(&ip));
          dp++;
        }
        while (0);
          break;

        case 3:
          *((rp - 2) - t0_parse7E_unsigned(&ip)) = *(--dp);
          break;

        case 4:
          t0off = t0_parse7E_signed(&ip);
          ip += t0off;
          break;

        case 5:
          t0off = t0_parse7E_signed(&ip);
          if (*(--dp))
        {
          ip += t0off;
        }
          break;

        case 6:
          t0off = t0_parse7E_signed(&ip);
          if (!(*(--dp)))
        {
          ip += t0off;
        }
          break;

        case 7:
        {
          uint32_t b = *(--dp);
          uint32_t a = *(--dp);
          do
          {
            *dp = a + b;
            dp++;
          }
          while (0);
        }
          break;

        case 8:
        {
          uint32_t b = *(--dp);
          uint32_t a = *(--dp);
          do
          {
            *dp = a - b;
            dp++;
          }
          while (0);
        }
          break;

        case 9:
        {
          int32_t b = *((int32_t *) (--dp));
          int32_t a = *((int32_t *) (--dp));
          do
          {
            *dp = -((uint32_t) (a < b));
            dp++;
          }
          while (0);
        }
          break;

        case 10:
        {
          int c = (int) (*((int32_t *) (--dp)));
          uint32_t x = *(--dp);
          do
          {
            *dp = x << c;
            dp++;
          }
          while (0);
        }
          break;

        case 11:
        {
          int32_t b = *((int32_t *) (--dp));
          int32_t a = *((int32_t *) (--dp));
          do
          {
            *dp = -((uint32_t) (a <= b));
            dp++;
          }
          while (0);
        }
          break;

        case 12:
        {
          uint32_t b = *(--dp);
          uint32_t a = *(--dp);
          do
          {
            *dp = -((uint32_t) (a != b));
            dp++;
          }
          while (0);
        }
          break;

        case 13:
        {
          uint32_t b = *(--dp);
          uint32_t a = *(--dp);
          do
          {
            *dp = -((uint32_t) (a == b));
            dp++;
          }
          while (0);
        }
          break;

        case 14:
        {
          int32_t b = *((int32_t *) (--dp));
          int32_t a = *((int32_t *) (--dp));
          do
          {
            *dp = -((uint32_t) (a >= b));
            dp++;
          }
          while (0);
        }
          break;

        case 15:
        {
          int c = (int) (*((int32_t *) (--dp)));
          int32_t x = *((int32_t *) (--dp));
          do
          {
            *((int32_t *) dp) = x >> c;
            dp++;
          }
          while (0);
        }
          break;

        case 16:
        {
          uint32_t b = *(--dp);
          uint32_t a = *(--dp);
          do
          {
            *dp = a & b;
            dp++;
          }
          while (0);
        }
          break;

        case 17:
        {
          do
          {
            goto t0_exit;
          }
          while (0);
        }
          break;

        case 18:
        {
          size_t addr = *(--dp);
          do
          {
            *dp = t0_datablock[addr];
            dp++;
          }
          while (0);
        }
          break;

        case 19:
        {
          (void) (*(--dp));
        }
          break;

        case 20:
        {
          do
          {
            *dp = *((dp - 1) - 0);
            dp++;
          }
          while (0);
        }
          break;

        case 21:
        {
          if (((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->ptr > 0)
          {
            if (((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->dest)
            {
              ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->dest(((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->dest_ctx, ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->buf, ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->ptr);
            }
            ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->ptr = 0;
          }
        }
          break;

        case 22:
        {
          uint32_t c = *(--dp);
          uint32_t p;
          uint32_t q;
          uint32_t r;
          uint32_t z;
          p = c - 0x41;
          q = c - 0x61;
          r = c - 0x30;
          z = ((((((p + 2) & (-GT(26, p))) | ((q + 28) & (-GT(26, q)))) | ((r + 54) & (-GT(10, r)))) | (64 & (-EQ(c, 0x2B)))) | (65 & (-EQ(c, 0x2F)))) | EQ(c, 0x3D);
          do
          {
            *((int32_t *) dp) = ((int32_t) z) - 2;
            dp++;
          }
          while (0);
        }
          break;

        case 23:
        {
          size_t addr = *(--dp);
          do
          {
            *dp = *(((unsigned char *) ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))) + addr);
            dp++;
          }
          while (0);
        }
          break;

        case 24:
        {
          do
          {
            *dp = *((dp - 1) - 1);
            dp++;
          }
          while (0);
        }
          break;

        case 25:
        {
          if (((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->hlen > 0)
          {
            do
            {
              *dp = *(((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->hbuf++);
              dp++;
            }
            while (0);
            ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->hlen--;
          }
          else
          {
            do
            {
              *((int32_t *) dp) = -1;
              dp++;
            }
            while (0);
          }
        }
          break;

        case 26:
        {
          size_t addr = *(--dp);
          unsigned int x = *(--dp);
          *(((unsigned char *) ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))) + addr) = x;
        }
          break;

        case 27:
        {
          do
          {
            uint32_t t0tmp = *(dp - 2);
            *(dp - 2) = *(dp - 1);
            *(dp - 1) = t0tmp;
          }
          while (0);
        }
          break;

        case 28:
        {
          unsigned char x = (unsigned char) (*(--dp));
          ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->buf[((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->ptr++] = x;
          if (((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->ptr == (sizeof(((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->buf)))
          {
            if (((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->dest)
            {
              ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->dest(((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->dest_ctx, ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->buf, sizeof(((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->buf));
            }
            ((br_pem_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_pem_decoder_context, cpu))))->ptr = 0;
          }
        }
          break;

      }

    }
    else
    {
      do
      {
        const unsigned char *t0_newip;
        uint32_t t0_lnum;
        t0_newip = &t0_codeblock[t0_caddr[t0x - 29]];
        t0_lnum = t0_parse7E_unsigned(&t0_newip);
        rp += t0_lnum;
        *(rp++) = ((uint32_t) (ip - (&t0_codeblock[0]))) + (t0_lnum << 16);
        ip = t0_newip;
      }
      while (0);
    }
  }

  t0_exit:
  ((t0_context *) t0ctx)->dp = dp;

  ((t0_context *) t0ctx)->rp = rp;
  ((t0_context *) t0ctx)->ip = ip;
}

