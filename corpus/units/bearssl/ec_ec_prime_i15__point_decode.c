typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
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

uint32_t br_i15_iszero(const uint16_t *x);
uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
void br_i15_modpow(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *t1, uint16_t *t2);
void br_i15_encode(void *dst, size_t len, const uint16_t *x);
uint32_t br_i15_decode_mod(uint16_t *x, const void *src, size_t len, const uint16_t *m);
typedef struct 
{
  const uint16_t *p;
  const uint16_t *b;
  const uint16_t *R2;
  uint16_t p0i;
  size_t point_len;
} curve_params;
typedef struct 
{
  uint16_t c[3][(528 + 29) / 15];
} jacobian;
static const uint16_t code_check[] = {((0x3000 + (6 << 8)) + (0 << 4)) + 3, ((0x3000 + (7 << 8)) + (1 << 4)) + 3, (0x0000 + (0 << 8)) + (6 << 4), (0x0000 + (1 << 8)) + (7 << 4), ((0x3000 + (7 << 8)) + (0 << 4)) + 0, ((0x3000 + (6 << 8)) + (0 << 4)) + 7, (0x2000 + (6 << 8)) + (0 << 4), (0x2000 + (6 << 8)) + (0 << 4), (0x2000 + (6 << 8)) + (0 << 4), (0x1000 + (6 << 8)) + (4 << 4), ((0x3000 + (7 << 8)) + (1 << 4)) + 1, (0x2000 + (6 << 8)) + (7 << 4), 0x5000 + (6 << 8), ((0x3000 + (2 << 8)) + (3 << 4)) + 5, 0};
static uint32_t run_code(jacobian *P1, const jacobian *P2, const curve_params *cc, const uint16_t *code)
{
  uint32_t r;
  uint16_t t[13][(528 + 29) / 15];
  size_t u;
  r = 1;
  memcpy(t[0], P1->c, (3 * ((528 + 29) / 15)) * (sizeof(uint16_t)));
  memcpy(t[3], P2->c, (3 * ((528 + 29) / 15)) * (sizeof(uint16_t)));
  for (u = 0;; u++)
  {
    unsigned int op;
    unsigned int d;
    unsigned int a;
    unsigned int b;
    op = code[u];
    if (op == 0)
    {
      break;
    }
    d = (op >> 8) & 0x0F;
    a = (op >> 4) & 0x0F;
    b = op & 0x0F;
    op >>= 12;
    switch (op)
    {
      uint32_t ctl;
      size_t plen;
      unsigned char tp[(528 + 7) >> 3];
      case 0:
        memcpy(t[d], t[a], ((528 + 29) / 15) * (sizeof(uint16_t)));
        break;

      case 1:
        ctl = br_i15_add(t[d], t[a], 1);
        ctl |= NOT(br_i15_sub(t[d], cc->p, 0));
        br_i15_sub(t[d], cc->p, ctl);
        break;

      case 2:
        br_i15_add(t[d], cc->p, br_i15_sub(t[d], t[a], 1));
        break;

      case 3:
        br_i15_montymul(t[d], t[a], t[b], cc->p, cc->p0i);
        break;

      case 4:
        plen = ((cc->p[0] - (cc->p[0] >> 4)) + 7) >> 3;
        br_i15_encode(tp, plen, cc->p);
        tp[plen - 1] -= 2;
        br_i15_modpow(t[d], tp, plen, cc->p, cc->p0i, t[a], t[b]);
        break;

      default:
        r &= ~br_i15_iszero(t[d]);
        break;

    }

  }

  memcpy(P1->c, t[0], (3 * ((528 + 29) / 15)) * (sizeof(uint16_t)));
  return r;
}

static void set_one(uint16_t *x, const uint16_t *p)
{
  size_t plen;
  plen = (p[0] + 31) >> 4;
  memset(x, 0, plen * (sizeof(*x)));
  x[0] = p[0];
  x[1] = 0x0001;
}

static void point_zero(jacobian *P, const curve_params *cc)
{
  memset(P, 0, sizeof(*P));
  P->c[0][0] = (P->c[1][0] = (P->c[2][0] = cc->p[0]));
}

uint32_t point_decode(jacobian *P, const void *src, size_t len, const curve_params *cc)
{
  const unsigned char *buf;
  size_t plen;
  size_t zlen;
  uint32_t r;
  jacobian Q;
  buf = src;
  point_zero(P, cc);
  plen = ((cc->p[0] - (cc->p[0] >> 4)) + 7) >> 3;
  if (len != (1 + (plen << 1)))
  {
    return 0;
  }
  r = br_i15_decode_mod(P->c[0], buf + 1, plen, cc->p);
  r &= br_i15_decode_mod(P->c[1], (buf + 1) + plen, plen, cc->p);
  r &= EQ(buf[0], 0x04);
  zlen = ((cc->p[0] + 31) >> 4) * (sizeof(uint16_t));
  memcpy(Q.c[0], cc->R2, zlen);
  memcpy(Q.c[1], cc->b, zlen);
  set_one(Q.c[2], cc->p);
  r &= ~run_code(P, &Q, cc, code_check);
  return r;
}

