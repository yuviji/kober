typedef unsigned long size_t;
typedef unsigned int uint32_t;
static void le13_to_be8(unsigned char *dst, size_t len, const uint32_t *src)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    if (acc_len < 8)
    {
      acc |= (*(src++)) << acc_len;
      acc_len += 13;
    }
    dst[len] = (unsigned char) acc;
    acc >>= 8;
    acc_len -= 8;
  }

}

typedef struct 
{
  uint32_t x[20];
  uint32_t y[20];
  uint32_t z[20];
} p256_jacobian;
void p256_encode(void *dst, const p256_jacobian *P)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = 0x04;
  le13_to_be8(buf + 1, 32, P->x);
  le13_to_be8(buf + 33, 32, P->y);
}

