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

inline static uint32_t NEQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return (q | (-q)) >> 31;
}

void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
uint32_t br_i15_iszero(const uint16_t *x);
uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
void br_i15_modpow(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *t1, uint16_t *t2);
void br_i15_encode(void *dst, size_t len, const uint16_t *x);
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
static const uint16_t code_double[] = {((0x3000 + (6 << 8)) + (2 << 4)) + 2, (0x0000 + (7 << 8)) + (0 << 4), (0x2000 + (7 << 8)) + (6 << 4), (0x1000 + (6 << 8)) + (0 << 4), ((0x3000 + (8 << 8)) + (6 << 4)) + 7, (0x0000 + (6 << 8)) + (8 << 4), (0x1000 + (6 << 8)) + (8 << 4), (0x1000 + (6 << 8)) + (8 << 4), ((0x3000 + (8 << 8)) + (1 << 4)) + 1, (0x1000 + (8 << 8)) + (8 << 4), ((0x3000 + (7 << 8)) + (0 << 4)) + 8, (0x1000 + (7 << 8)) + (7 << 4), ((0x3000 + (0 << 8)) + (6 << 4)) + 6, (0x2000 + (0 << 8)) + (7 << 4), (0x2000 + (0 << 8)) + (7 << 4), ((0x3000 + (9 << 8)) + (1 << 4)) + 2, (0x0000 + (2 << 8)) + (9 << 4), (0x1000 + (2 << 8)) + (9 << 4), (0x2000 + (7 << 8)) + (0 << 4), ((0x3000 + (1 << 8)) + (6 << 4)) + 7, ((0x3000 + (9 << 8)) + (8 << 4)) + 8, (0x2000 + (1 << 8)) + (9 << 4), (0x2000 + (1 << 8)) + (9 << 4), 0};
static const uint16_t code_add[] = {((0x3000 + (8 << 8)) + (5 << 4)) + 5, ((0x3000 + (6 << 8)) + (0 << 4)) + 8, ((0x3000 + (9 << 8)) + (5 << 4)) + 8, ((0x3000 + (8 << 8)) + (1 << 4)) + 9, ((0x3000 + (9 << 8)) + (2 << 4)) + 2, ((0x3000 + (7 << 8)) + (3 << 4)) + 9, ((0x3000 + (10 << 8)) + (2 << 4)) + 9, ((0x3000 + (9 << 8)) + (4 << 4)) + 10, (0x2000 + (7 << 8)) + (6 << 4), (0x2000 + (9 << 8)) + (8 << 4), 0x5000 + (9 << 8), ((0x3000 + (12 << 8)) + (7 << 4)) + 7, ((0x3000 + (11 << 8)) + (6 << 4)) + 12, ((0x3000 + (10 << 8)) + (12 << 4)) + 7, ((0x3000 + (0 << 8)) + (9 << 4)) + 9, (0x2000 + (0 << 8)) + (10 << 4), (0x2000 + (0 << 8)) + (11 << 4), (0x2000 + (0 << 8)) + (11 << 4), (0x2000 + (11 << 8)) + (0 << 4), ((0x3000 + (1 << 8)) + (9 << 4)) + 11, ((0x3000 + (6 << 8)) + (10 << 4)) + 8, (0x2000 + (1 << 8)) + (6 << 4), ((0x3000 + (6 << 8)) + (2 << 4)) + 5, ((0x3000 + (2 << 8)) + (6 << 4)) + 7, 0};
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

static void point_zero(jacobian *P, const curve_params *cc)
{
  memset(P, 0, sizeof(*P));
  P->c[0][0] = (P->c[1][0] = (P->c[2][0] = cc->p[0]));
}

inline static void point_double(jacobian *P, const curve_params *cc)
{
  run_code(P, P, cc, code_double);
}

inline static uint32_t point_add(jacobian *P1, const jacobian *P2, const curve_params *cc)
{
  return run_code(P1, P2, cc, code_add);
}

void point_mul(jacobian *P, const unsigned char *x, size_t xlen, const curve_params *cc)
{
  uint32_t qz;
  jacobian P2;
  jacobian P3;
  jacobian Q;
  jacobian T;
  jacobian U;
  memcpy(&P2, P, sizeof(P2));
  point_double(&P2, cc);
  memcpy(&P3, P, sizeof(P3));
  point_add(&P3, &P2, cc);
  point_zero(&Q, cc);
  qz = 1;
  while ((xlen--) > 0)
  {
    int k;
    for (k = 6; k >= 0; k -= 2)
    {
      uint32_t bits;
      uint32_t bnz;
      point_double(&Q, cc);
      point_double(&Q, cc);
      memcpy(&T, P, sizeof(T));
      memcpy(&U, &Q, sizeof(U));
      bits = ((*x) >> k) & ((uint32_t) 3);
      bnz = NEQ(bits, 0);
      br_ccopy(EQ(bits, 2), &T, &P2, sizeof(T));
      br_ccopy(EQ(bits, 3), &T, &P3, sizeof(T));
      point_add(&U, &T, cc);
      br_ccopy(bnz & qz, &Q, &T, sizeof(Q));
      br_ccopy(bnz & (~qz), &Q, &U, sizeof(Q));
      qz &= ~bnz;
    }

    x++;
  }

  memcpy(P, &Q, sizeof(Q));
}

