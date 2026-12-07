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

void *memcpy(void * restrict, const void * restrict, size_t);
int memcmp(const void *, const void *, size_t);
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
static const unsigned char t0_datablock[] = {0x00, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01, 0x07, 0x2A, 0x86, 0x48, 0xCE, 0x3D, 0x02, 0x01, 0x08, 0x2A, 0x86, 0x48, 0xCE, 0x3D, 0x03, 0x01, 0x07, 0x05, 0x2B, 0x81, 0x04, 0x00, 0x22, 0x05, 0x2B, 0x81, 0x04, 0x00, 0x23};
static const unsigned char t0_codeblock[] = {0x00, 0x01, 0x01, 0x07, 0x00, 0x00, 0x01, 0x01, 0x08, 0x00, 0x00, 0x13, 0x13, 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 37) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 38) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 40) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 39) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 36) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 33) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 50) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 42) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 43) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 46) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 41) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 49) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 2) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) ((((uint32_t) 1) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) (((((uint32_t) __builtin_offsetof(br_skey_decoder_context, key_data)) >> 7) & 0x7F) | 0x80), (unsigned char) ((((uint32_t) __builtin_offsetof(br_skey_decoder_context, key_data)) >> 0) & 0x7F), 0x00, 0x00, 0x01, (unsigned char) (((((uint32_t) __builtin_offsetof(br_skey_decoder_context, key_type)) >> 7) & 0x7F) | 0x80), (unsigned char) ((((uint32_t) __builtin_offsetof(br_skey_decoder_context, key_type)) >> 0) & 0x7F), 0x00, 0x00, 0x33, 0x48, 0x00, 0x00, 0x01, (unsigned char) (((((uint32_t) __builtin_offsetof(br_skey_decoder_context, pad)) >> 7) & 0x7F) | 0x80), (unsigned char) ((((uint32_t) __builtin_offsetof(br_skey_decoder_context, pad)) >> 0) & 0x7F), 0x00, 0x00, 0x01, 0x13, 0x00, 0x00, 0x01, 0x1C, 0x00, 0x00, 0x01, 0x22, 0x00, 0x00, 0x05, 0x02, 0x2C, 0x16, 0x00, 0x00, 0x06, 0x02, 0x2D, 0x16, 0x00, 0x00, 0x01, 0x10, 0x3D, 0x00, 0x00, 0x0D, 0x05, 0x02, 0x2F, 0x16, 0x3A, 0x00, 0x00, 0x0D, 0x05, 0x02, 0x2F, 0x16, 0x3B, 0x00, 0x00, 0x06, 0x02, 0x27, 0x16, 0x00, 0x01, 0x03, 0x00, 0x54, 0x57, 0x01, 0x02, 0x3E, 0x55, 0x23, 0x06, 0x02, 0x30, 0x16, 0x57, 0x01, 0x04, 0x3E, 0x02, 0x00, 0x41, 0x3F, 0x00, 0x02, 0x03, 0x00, 0x53, 0x14, 0x14, 0x03, 0x01, 0x48, 0x0E, 0x06, 0x02, 0x30, 0x16, 0x33, 0x4C, 0x58, 0x01, 0x7F, 0x19, 0x0D, 0x06, 0x04, 0x13, 0x13, 0x04, 0x29, 0x01, 0x20, 0x19, 0x0D, 0x06, 0x16, 0x13, 0x3A, 0x53, 0x4D, 0x02, 0x00, 0x06, 0x09, 0x02, 0x00, 0x0C, 0x06, 0x02, 0x2A, 0x16, 0x04, 0x02, 0x03, 0x00, 0x3F, 0x04, 0x0D, 0x01, 0x21, 0x19, 0x0D, 0x06, 0x04, 0x13, 0x3A, 0x04, 0x03, 0x30, 0x16, 0x13, 0x5D, 0x02, 0x00, 0x05, 0x02, 0x30, 0x16, 0x02, 0x00, 0x02, 0x01, 0x1D, 0x00, 0x02, 0x53, 0x4B, 0x05, 0x02, 0x30, 0x16, 0x5B, 0x15, 0x06, 0x07, 0x5D, 0x01, 0x7F, 0x03, 0x01, 0x04, 0x16, 0x46, 0x15, 0x06, 0x10, 0x01, 0x00, 0x03, 0x01, 0x14, 0x06, 0x03, 0x4D, 0x04, 0x02, 0x01, 0x00, 0x03, 0x00, 0x04, 0x02, 0x30, 0x16, 0x3F, 0x57, 0x01, 0x04, 0x3E, 0x53, 0x02, 0x01, 0x06, 0x03, 0x43, 0x04, 0x03, 0x02, 0x00, 0x40, 0x3F, 0x5D, 0x02, 0x01, 0x06, 0x03, 0x32, 0x04, 0x01, 0x31, 0x00, 0x00, 0x54, 0x57, 0x01, 0x02, 0x3E, 0x55, 0x06, 0x02, 0x30, 0x16, 0x57, 0x01, 0x02, 0x3E, 0x44, 0x3F, 0x00, 0x07, 0x35, 0x50, 0x14, 0x05, 0x02, 0x2F, 0x16, 0x23, 0x01, 0x03, 0x0B, 0x33, 0x17, 0x47, 0x07, 0x03, 0x00, 0x4F, 0x4F, 0x35, 0x4E, 0x14, 0x14, 0x03, 0x01, 0x03, 0x02, 0x51, 0x14, 0x03, 0x03, 0x02, 0x02, 0x07, 0x14, 0x03, 0x02, 0x51, 0x14, 0x03, 0x04, 0x02, 0x02, 0x07, 0x14, 0x03, 0x02, 0x51, 0x14, 0x03, 0x05, 0x02, 0x02, 0x07, 0x14, 0x03, 0x02, 0x51, 0x03, 0x06, 0x02, 0x00, 0x02, 0x01, 0x02, 0x03, 0x02, 0x04, 0x02, 0x05, 0x02, 0x06, 0x1E, 0x00, 0x00, 0x19, 0x19, 0x00, 0x00, 0x01, 0x0B, 0x00, 0x00, 0x01, 0x00, 0x20, 0x14, 0x06, 0x08, 0x01, 0x01, 0x21, 0x20, 0x22, 0x20, 0x04, 0x75, 0x13, 0x00, 0x00, 0x01, (unsigned char) (((((uint32_t) (3 * 520)) >> 7) & 0x7F) | 0x80), (unsigned char) ((((uint32_t) (3 * 520)) >> 0) & 0x7F), 0x00, 0x01, 0x01, 0x87, 0xFF, 0xFF, 0x7F, 0x54, 0x57, 0x01, 0x02, 0x3E, 0x55, 0x01, 0x01, 0x0E, 0x06, 0x02, 0x30, 0x16, 0x57, 0x01, 0x02, 0x19, 0x0D, 0x06, 0x06, 0x13, 0x3B, 0x44, 0x32, 0x04, 0x1C, 0x01, 0x04, 0x19, 0x0D, 0x06, 0x08, 0x13, 0x3B, 0x01, 0x00, 0x41, 0x31, 0x04, 0x0E, 0x01, 0x10, 0x19, 0x0D, 0x06, 0x05, 0x13, 0x3A, 0x42, 0x04, 0x03, 0x30, 0x16, 0x13, 0x03, 0x00, 0x3F, 0x02, 0x00, 0x34, 0x1F, 0x5A, 0x27, 0x16, 0x00, 0x01, 0x45, 0x0A, 0x06, 0x02, 0x29, 0x16, 0x14, 0x03, 0x00, 0x08, 0x02, 0x00, 0x00, 0x00, 0x57, 0x01, 0x06, 0x3E, 0x56, 0x00, 0x00, 0x20, 0x14, 0x06, 0x07, 0x1A, 0x14, 0x06, 0x01, 0x12, 0x04, 0x76, 0x24, 0x00, 0x00, 0x4B, 0x05, 0x02, 0x30, 0x16, 0x37, 0x15, 0x06, 0x04, 0x01, 0x17, 0x04, 0x12, 0x38, 0x15, 0x06, 0x04, 0x01, 0x18, 0x04, 0x0A, 0x39, 0x15, 0x06, 0x04, 0x01, 0x19, 0x04, 0x02, 0x30, 0x16, 0x00, 0x00, 0x1C, 0x57, 0x01, 0x02, 0x3E, 0x09, 0x50, 0x00, 0x00, 0x35, 0x4E, 0x13, 0x00, 0x03, 0x14, 0x03, 0x00, 0x03, 0x01, 0x03, 0x02, 0x53, 0x59, 0x14, 0x01, 0x81, 0x00, 0x0F, 0x06, 0x02, 0x2E, 0x16, 0x14, 0x01, 0x00, 0x0D, 0x06, 0x0B, 0x13, 0x14, 0x05, 0x04, 0x13, 0x01, 0x00, 0x00, 0x59, 0x04, 0x6F, 0x02, 0x01, 0x14, 0x05, 0x02, 0x2B, 0x16, 0x23, 0x03, 0x01, 0x02, 0x02, 0x1F, 0x02, 0x02, 0x22, 0x03, 0x02, 0x14, 0x06, 0x03, 0x59, 0x04, 0x68, 0x13, 0x02, 0x00, 0x02, 0x01, 0x08, 0x00, 0x00, 0x14, 0x35, 0x1C, 0x08, 0x20, 0x1C, 0x07, 0x20, 0x4E, 0x00, 0x01, 0x59, 0x14, 0x01, 0x81, 0x00, 0x0A, 0x06, 0x01, 0x00, 0x01, 0x81, 0x00, 0x08, 0x14, 0x05, 0x02, 0x28, 0x16, 0x03, 0x00, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x0E, 0x06, 0x19, 0x02, 0x00, 0x23, 0x03, 0x00, 0x14, 0x01, 0x83, 0xFF, 0xFF, 0x7F, 0x0E, 0x06, 0x02, 0x29, 0x16, 0x01, 0x08, 0x0B, 0x20, 0x59, 0x1C, 0x07, 0x04, 0x60, 0x00, 0x00, 0x52, 0x4A, 0x00, 0x00, 0x57, 0x3C, 0x53, 0x00, 0x01, 0x53, 0x14, 0x05, 0x02, 0x2E, 0x16, 0x59, 0x14, 0x01, 0x81, 0x00, 0x0F, 0x06, 0x02, 0x2E, 0x16, 0x03, 0x00, 0x14, 0x06, 0x16, 0x59, 0x02, 0x00, 0x14, 0x01, 0x87, 0xFF, 0xFF, 0x7F, 0x0F, 0x06, 0x02, 0x2E, 0x16, 0x01, 0x08, 0x0B, 0x07, 0x03, 0x00, 0x04, 0x67, 0x13, 0x02, 0x00, 0x00, 0x00, 0x53, 0x14, 0x01, 0x81, 0x7F, 0x0E, 0x06, 0x08, 0x5C, 0x01, 0x00, 0x36, 0x1F, 0x01, 0x00, 0x00, 0x14, 0x36, 0x1F, 0x36, 0x22, 0x4C, 0x01, 0x7F, 0x00, 0x01, 0x59, 0x03, 0x00, 0x02, 0x00, 0x01, 0x05, 0x10, 0x01, 0x01, 0x11, 0x18, 0x02, 0x00, 0x01, 0x06, 0x10, 0x14, 0x01, 0x01, 0x11, 0x06, 0x02, 0x25, 0x16, 0x01, 0x04, 0x0B, 0x02, 0x00, 0x01, 0x1F, 0x11, 0x14, 0x01, 0x1F, 0x0D, 0x06, 0x02, 0x26, 0x16, 0x07, 0x00, 0x00, 0x14, 0x05, 0x05, 0x01, 0x00, 0x01, 0x7F, 0x00, 0x57, 0x00, 0x00, 0x14, 0x05, 0x02, 0x29, 0x16, 0x23, 0x5A, 0x00, 0x00, 0x1B, 0x14, 0x01, 0x00, 0x0F, 0x06, 0x01, 0x00, 0x13, 0x12, 0x04, 0x74, 0x00, 0x01, 0x01, 0x00, 0x00, 0x5D, 0x13, 0x00, 0x00, 0x14, 0x06, 0x07, 0x5E, 0x14, 0x06, 0x01, 0x12, 0x04, 0x76, 0x00, 0x00, 0x01, 0x00, 0x19, 0x1A, 0x09, 0x24, 0x00};
static const uint16_t t0_caddr[] = {0, 5, 10, 14, 18, 22, 26, 30, 34, 38, 42, 46, 50, 54, 58, 62, 66, 70, 75, 80, 84, 89, 93, 97, 101, 107, 113, 118, 126, 134, 140, 163, 244, 311, 329, 404, 408, 412, 429, 434, 505, 519, 526, 540, 573, 582, 587, 654, 665, 721, 725, 730, 778, 804, 848, 859, 868, 881, 885, 889, 901};
void br_skey_decoder_run(void *t0ctx)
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

    if (t0x < 34)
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
          do
          {
            uint32_t t0tmp = *(dp - 1);
            *(dp - 1) = *(dp - 2);
            *(dp - 2) = *(dp - 3);
            *(dp - 3) = t0tmp;
          }
          while (0);
        }
          break;

        case 10:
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

        case 11:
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
            *dp = -((uint32_t) (a > b));
            dp++;
          }
          while (0);
        }
          break;

        case 15:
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

        case 16:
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

        case 17:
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

        case 18:
        {
          do
          {
            goto t0_exit;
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
          const unsigned char *a2 = &t0_datablock[*(--dp)];
          const unsigned char *a1 = &((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->pad[0];
          size_t len = a1[0];
          int x;
          if (len == a2[0])
          {
            x = -(memcmp(a1 + 1, a2 + 1, len) == 0);
          }
          else
          {
            x = 0;
          }
          do
          {
            *dp = (uint32_t) x;
            dp++;
          }
          while (0);
        }
          break;

        case 22:
        {
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->err = *((int32_t *) (--dp));
          do
          {
            goto t0_exit;
          }
          while (0);
        }
          break;

        case 23:
        {
          uint32_t addr = *(--dp);
          do
          {
            *dp = *(((unsigned char *) ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))) + addr);
            dp++;
          }
          while (0);
        }
          break;

        case 24:
        {
          uint32_t a = *(--dp);
          do
          {
            *dp = -a;
            dp++;
          }
          while (0);
        }
          break;

        case 25:
        {
          do
          {
            *dp = *((dp - 1) - 1);
            dp++;
          }
          while (0);
        }
          break;

        case 26:
        {
          uint32_t len = *(--dp);
          uint32_t addr = *(--dp);
          size_t clen = ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->hlen;
          if (clen > len)
          {
            clen = (size_t) len;
          }
          if (addr != 0)
          {
            memcpy(((unsigned char *) ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))) + addr, ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->hbuf, clen);
          }
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->hbuf += clen;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->hlen -= clen;
          do
          {
            *dp = addr + clen;
            dp++;
          }
          while (0);
          do
          {
            *dp = len - clen;
            dp++;
          }
          while (0);
        }
          break;

        case 27:
        {
          if (((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->hlen == 0)
          {
            do
            {
              *((int32_t *) dp) = -1;
              dp++;
            }
            while (0);
          }
          else
          {
            ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->hlen--;
            do
            {
              *dp = *(((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->hbuf++);
              dp++;
            }
            while (0);
          }
        }
          break;

        case 28:
        {
          do
          {
            uint32_t t0tmp = *(dp - 3);
            *(dp - 3) = *(dp - 2);
            *(dp - 2) = *(dp - 1);
            *(dp - 1) = t0tmp;
          }
          while (0);
        }
          break;

        case 29:
        {
          size_t xlen = *(--dp);
          uint32_t curve = *(--dp);
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.ec.curve = curve;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.ec.x = ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key_data;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.ec.xlen = xlen;
        }
          break;

        case 30:
        {
          size_t iqlen = *(--dp);
          size_t dqlen = *(--dp);
          size_t dplen = *(--dp);
          size_t qlen = *(--dp);
          size_t plen = *(--dp);
          uint32_t n_bitlen = *(--dp);
          size_t off;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.n_bitlen = n_bitlen;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.p = ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key_data;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.plen = plen;
          off = plen;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.q = ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key_data + off;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.qlen = qlen;
          off += qlen;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.dp = ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key_data + off;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.dplen = dplen;
          off += dplen;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.dq = ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key_data + off;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.dqlen = dqlen;
          off += dqlen;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.iq = ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key_data + off;
          ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))->key.rsa.iqlen = iqlen;
        }
          break;

        case 31:
        {
          uint32_t addr = *(--dp);
          *(((unsigned char *) ((br_skey_decoder_context *) ((void *) (((unsigned char *) t0ctx) - __builtin_offsetof(br_skey_decoder_context, cpu))))) + addr) = (unsigned char) (*(--dp));
        }
          break;

        case 32:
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

        case 33:
        {
          int c = (int) (*((int32_t *) (--dp)));
          uint32_t x = *(--dp);
          do
          {
            *dp = x >> c;
            dp++;
          }
          while (0);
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
        t0_newip = &t0_codeblock[t0_caddr[t0x - 34]];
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

