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
uint32_t br_i15_decode_mod(uint16_t *x, const void *src, size_t len, const uint16_t *m);
typedef struct 
{
  int curve;
  const unsigned char *order;
  size_t order_len;
  const unsigned char *generator;
  size_t generator_len;
} br_ec_curve_def;
extern const br_ec_curve_def br_secp256r1;
extern const br_ec_curve_def br_secp384r1;
extern const br_ec_curve_def br_secp521r1;
static const uint16_t P256_P[] = {0x0111, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x003F, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1000, 0x0000, 0x4000, 0x7FFF, 0x7FFF, 0x0001};
static const uint16_t P256_R2[] = {0x0111, 0x0000, 0x6000, 0x0000, 0x0000, 0x0000, 0x0000, 0x7FFC, 0x7FFF, 0x7FBF, 0x7FFF, 0x7FBF, 0x7FFF, 0x7FFF, 0x7FFF, 0x77FF, 0x7FFF, 0x4FFF, 0x0000};
static const uint16_t P256_B[] = {0x0111, 0x770C, 0x5EEF, 0x29C4, 0x3EC4, 0x6273, 0x0486, 0x4543, 0x3993, 0x3C01, 0x6B56, 0x212E, 0x57EE, 0x4882, 0x204B, 0x7483, 0x3C16, 0x0187, 0x0000};
static const uint16_t P384_P[] = {0x0199, 0x7FFF, 0x7FFF, 0x0003, 0x0000, 0x0000, 0x0000, 0x7FC0, 0x7FFF, 0x7EFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x01FF};
static const uint16_t P384_R2[] = {0x0199, 0x1000, 0x0000, 0x0000, 0x7FFF, 0x7FFF, 0x0001, 0x0000, 0x0010, 0x0000, 0x0000, 0x0000, 0x7F00, 0x7FFF, 0x01FF, 0x0000, 0x1000, 0x0000, 0x2000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
static const uint16_t P384_B[] = {0x0199, 0x7333, 0x2096, 0x70D1, 0x2310, 0x3020, 0x6197, 0x1464, 0x35BB, 0x70CA, 0x0117, 0x1920, 0x4136, 0x5FC8, 0x5713, 0x4938, 0x7DD2, 0x4DD2, 0x4A71, 0x0220, 0x683E, 0x2C87, 0x4DB1, 0x7BFF, 0x6C09, 0x0452, 0x0084};
static const uint16_t P521_P[] = {0x022B, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x07FF};
static const uint16_t P521_R2[] = {0x022B, 0x0100, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
static const uint16_t P521_B[] = {0x022B, 0x7002, 0x6A07, 0x751A, 0x228F, 0x71EF, 0x5869, 0x20F4, 0x1EFC, 0x7357, 0x37E0, 0x4EEC, 0x605E, 0x1652, 0x26F6, 0x31FA, 0x4A8F, 0x6193, 0x3C2A, 0x3C42, 0x48C7, 0x3489, 0x6771, 0x4C57, 0x5CCD, 0x2725, 0x545B, 0x503B, 0x5B42, 0x21A0, 0x2534, 0x687E, 0x70E4, 0x1618, 0x27D7, 0x0465};
typedef struct 
{
  const uint16_t *p;
  const uint16_t *b;
  const uint16_t *R2;
  uint16_t p0i;
  size_t point_len;
} curve_params;
inline static const curve_params *id_to_curve(int curve)
{
  static const curve_params pp[] = {{P256_P, P256_B, P256_R2, 0x0001, 65}, {P384_P, P384_B, P384_R2, 0x0001, 97}, {P521_P, P521_B, P521_R2, 0x0001, 133}};
  return &pp[curve - 23];
}

typedef struct 
{
  uint16_t c[3][(528 + 29) / 15];
} jacobian;
static const uint16_t code_double[] = {((0x3000 + (6 << 8)) + (2 << 4)) + 2, (0x0000 + (7 << 8)) + (0 << 4), (0x2000 + (7 << 8)) + (6 << 4), (0x1000 + (6 << 8)) + (0 << 4), ((0x3000 + (8 << 8)) + (6 << 4)) + 7, (0x0000 + (6 << 8)) + (8 << 4), (0x1000 + (6 << 8)) + (8 << 4), (0x1000 + (6 << 8)) + (8 << 4), ((0x3000 + (8 << 8)) + (1 << 4)) + 1, (0x1000 + (8 << 8)) + (8 << 4), ((0x3000 + (7 << 8)) + (0 << 4)) + 8, (0x1000 + (7 << 8)) + (7 << 4), ((0x3000 + (0 << 8)) + (6 << 4)) + 6, (0x2000 + (0 << 8)) + (7 << 4), (0x2000 + (0 << 8)) + (7 << 4), ((0x3000 + (9 << 8)) + (1 << 4)) + 2, (0x0000 + (2 << 8)) + (9 << 4), (0x1000 + (2 << 8)) + (9 << 4), (0x2000 + (7 << 8)) + (0 << 4), ((0x3000 + (1 << 8)) + (6 << 4)) + 7, ((0x3000 + (9 << 8)) + (8 << 4)) + 8, (0x2000 + (1 << 8)) + (9 << 4), (0x2000 + (1 << 8)) + (9 << 4), 0};
static const uint16_t code_add[] = {((0x3000 + (8 << 8)) + (5 << 4)) + 5, ((0x3000 + (6 << 8)) + (0 << 4)) + 8, ((0x3000 + (9 << 8)) + (5 << 4)) + 8, ((0x3000 + (8 << 8)) + (1 << 4)) + 9, ((0x3000 + (9 << 8)) + (2 << 4)) + 2, ((0x3000 + (7 << 8)) + (3 << 4)) + 9, ((0x3000 + (10 << 8)) + (2 << 4)) + 9, ((0x3000 + (9 << 8)) + (4 << 4)) + 10, (0x2000 + (7 << 8)) + (6 << 4), (0x2000 + (9 << 8)) + (8 << 4), 0x5000 + (9 << 8), ((0x3000 + (12 << 8)) + (7 << 4)) + 7, ((0x3000 + (11 << 8)) + (6 << 4)) + 12, ((0x3000 + (10 << 8)) + (12 << 4)) + 7, ((0x3000 + (0 << 8)) + (9 << 4)) + 9, (0x2000 + (0 << 8)) + (10 << 4), (0x2000 + (0 << 8)) + (11 << 4), (0x2000 + (0 << 8)) + (11 << 4), (0x2000 + (11 << 8)) + (0 << 4), ((0x3000 + (1 << 8)) + (9 << 4)) + 11, ((0x3000 + (6 << 8)) + (10 << 4)) + 8, (0x2000 + (1 << 8)) + (6 << 4), ((0x3000 + (6 << 8)) + (2 << 4)) + 5, ((0x3000 + (2 << 8)) + (6 << 4)) + 7, 0};
static const uint16_t code_check[] = {((0x3000 + (6 << 8)) + (0 << 4)) + 3, ((0x3000 + (7 << 8)) + (1 << 4)) + 3, (0x0000 + (0 << 8)) + (6 << 4), (0x0000 + (1 << 8)) + (7 << 4), ((0x3000 + (7 << 8)) + (0 << 4)) + 0, ((0x3000 + (6 << 8)) + (0 << 4)) + 7, (0x2000 + (6 << 8)) + (0 << 4), (0x2000 + (6 << 8)) + (0 << 4), (0x2000 + (6 << 8)) + (0 << 4), (0x1000 + (6 << 8)) + (4 << 4), ((0x3000 + (7 << 8)) + (1 << 4)) + 1, (0x2000 + (6 << 8)) + (7 << 4), 0x5000 + (6 << 8), ((0x3000 + (2 << 8)) + (3 << 4)) + 5, 0};
static const uint16_t code_affine[] = {(0x0000 + (6 << 8)) + (2 << 4), ((0x3000 + (7 << 8)) + (2 << 4)) + 2, ((0x3000 + (8 << 8)) + (2 << 4)) + 7, ((0x3000 + (7 << 8)) + (8 << 4)) + 5, ((0x4000 + (7 << 8)) + (8 << 4)) + 9, (0x0000 + (8 << 8)) + (1 << 4), ((0x3000 + (1 << 8)) + (7 << 4)) + 8, ((0x3000 + (8 << 8)) + (7 << 4)) + 6, (0x0000 + (7 << 8)) + (0 << 4), ((0x3000 + (0 << 8)) + (7 << 4)) + 8, 0};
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

inline static void point_double(jacobian *P, const curve_params *cc)
{
  run_code(P, P, cc, code_double);
}

inline static uint32_t point_add(jacobian *P1, const jacobian *P2, const curve_params *cc)
{
  return run_code(P1, P2, cc, code_add);
}

static void point_mul(jacobian *P, const unsigned char *x, size_t xlen, const curve_params *cc)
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

static uint32_t point_decode(jacobian *P, const void *src, size_t len, const curve_params *cc)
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

static void point_encode(void *dst, const jacobian *P, const curve_params *cc)
{
  unsigned char *buf;
  size_t plen;
  jacobian Q;
  jacobian T;
  buf = dst;
  plen = ((cc->p[0] - (cc->p[0] >> 4)) + 7) >> 3;
  buf[0] = 0x04;
  memcpy(&Q, P, sizeof(*P));
  set_one(T.c[2], cc->p);
  run_code(&Q, &T, cc, code_affine);
  br_i15_encode(buf + 1, plen, Q.c[0]);
  br_i15_encode((buf + 1) + plen, plen, Q.c[1]);
}

static const br_ec_curve_def *id_to_curve_def(int curve)
{
  switch (curve)
  {
    case 23:
      return &br_secp256r1;

    case 24:
      return &br_secp384r1;

    case 25:
      return &br_secp521r1;

  }

  return (void *) 0;
}

static const unsigned char *api_generator(int curve, size_t *len)
{
  const br_ec_curve_def *cd;
  cd = id_to_curve_def(curve);
  *len = cd->generator_len;
  return cd->generator;
}

uint32_t api_muladd(unsigned char *A, const unsigned char *B, size_t len, const unsigned char *x, size_t xlen, const unsigned char *y, size_t ylen, int curve)
{
  uint32_t r;
  uint32_t t;
  uint32_t z;
  const curve_params *cc;
  jacobian P;
  jacobian Q;
  cc = id_to_curve(curve);
  r = point_decode(&P, A, len, cc);
  if (B == ((void *) 0))
  {
    size_t Glen;
    B = api_generator(curve, &Glen);
  }
  r &= point_decode(&Q, B, len, cc);
  point_mul(&P, x, xlen, cc);
  point_mul(&Q, y, ylen, cc);
  t = point_add(&P, &Q, cc);
  point_double(&Q, cc);
  z = br_i15_iszero(P.c[2]);
  br_ccopy(z & (~t), &P, &Q, sizeof(Q));
  point_encode(A, &P, cc);
  r &= ~(z & t);
  return r;
}

