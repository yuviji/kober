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
uint32_t br_i31_iszero(const uint32_t *x);
uint32_t br_i31_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_decode_mod(uint32_t *x, const void *src, size_t len, const uint32_t *m);
void br_i31_encode(void *dst, size_t len, const uint32_t *x);
void br_i31_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i);
void br_i31_modpow(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *t1, uint32_t *t2);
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
static const uint32_t P256_P[] = {0x00000108, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000007, 0x00000000, 0x00000000, 0x00000040, 0x7FFFFF80, 0x000000FF};
static const uint32_t P256_R2[] = {0x00000108, 0x00014000, 0x00018000, 0x00000000, 0x7FF40000, 0x7FEFFFFF, 0x7FF7FFFF, 0x7FAFFFFF, 0x005FFFFF, 0x00000000};
static const uint32_t P256_B[] = {0x00000108, 0x6FEE1803, 0x6229C4BD, 0x21B139BE, 0x327150AA, 0x3567802E, 0x3F7212ED, 0x012E4355, 0x782DD38D, 0x0000000E};
static const uint32_t P384_P[] = {0x0000018C, 0x7FFFFFFF, 0x00000001, 0x00000000, 0x7FFFFFF8, 0x7FFFFFEF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x00000FFF};
static const uint32_t P384_R2[] = {0x0000018C, 0x00000000, 0x00000080, 0x7FFFFE00, 0x000001FF, 0x00000800, 0x00000000, 0x7FFFE000, 0x00001FFF, 0x00008000, 0x00008000, 0x00000000, 0x00000000, 0x00000000};
static const uint32_t P384_B[] = {0x0000018C, 0x6E666840, 0x070D0392, 0x5D810231, 0x7651D50C, 0x17E218D6, 0x1B192002, 0x44EFE441, 0x3A524E2B, 0x2719BA5F, 0x41F02209, 0x36C5643E, 0x5813EFFE, 0x000008A5};
static const uint32_t P521_P[] = {0x00000219, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x01FFFFFF};
static const uint32_t P521_R2[] = {0x00000219, 0x00001000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
static const uint32_t P521_B[] = {0x00000219, 0x540FC00A, 0x228FEA35, 0x2C34F1EF, 0x67BF107A, 0x46FC1CD5, 0x1605E9DD, 0x6937B165, 0x272A3D8F, 0x42785586, 0x44C8C778, 0x15F3B8B4, 0x64B73366, 0x03BA8B69, 0x0D05B42A, 0x21F929A2, 0x2C31C393, 0x00654FAE};
typedef struct 
{
  const uint32_t *p;
  const uint32_t *b;
  const uint32_t *R2;
  uint32_t p0i;
} curve_params;
inline static const curve_params *id_to_curve(int curve)
{
  static const curve_params pp[] = {{P256_P, P256_B, P256_R2, 0x00000001}, {P384_P, P384_B, P384_R2, 0x00000001}, {P521_P, P521_B, P521_R2, 0x00000001}};
  return &pp[curve - 23];
}

typedef struct 
{
  uint32_t c[3][(528 + 61) / 31];
} jacobian;
static const uint16_t code_double[] = {((0x3000 + (6 << 8)) + (2 << 4)) + 2, (0x0000 + (7 << 8)) + (0 << 4), (0x2000 + (7 << 8)) + (6 << 4), (0x1000 + (6 << 8)) + (0 << 4), ((0x3000 + (8 << 8)) + (6 << 4)) + 7, (0x0000 + (6 << 8)) + (8 << 4), (0x1000 + (6 << 8)) + (8 << 4), (0x1000 + (6 << 8)) + (8 << 4), ((0x3000 + (8 << 8)) + (1 << 4)) + 1, (0x1000 + (8 << 8)) + (8 << 4), ((0x3000 + (7 << 8)) + (0 << 4)) + 8, (0x1000 + (7 << 8)) + (7 << 4), ((0x3000 + (0 << 8)) + (6 << 4)) + 6, (0x2000 + (0 << 8)) + (7 << 4), (0x2000 + (0 << 8)) + (7 << 4), ((0x3000 + (9 << 8)) + (1 << 4)) + 2, (0x0000 + (2 << 8)) + (9 << 4), (0x1000 + (2 << 8)) + (9 << 4), (0x2000 + (7 << 8)) + (0 << 4), ((0x3000 + (1 << 8)) + (6 << 4)) + 7, ((0x3000 + (9 << 8)) + (8 << 4)) + 8, (0x2000 + (1 << 8)) + (9 << 4), (0x2000 + (1 << 8)) + (9 << 4), 0};
static const uint16_t code_add[] = {((0x3000 + (8 << 8)) + (5 << 4)) + 5, ((0x3000 + (6 << 8)) + (0 << 4)) + 8, ((0x3000 + (9 << 8)) + (5 << 4)) + 8, ((0x3000 + (8 << 8)) + (1 << 4)) + 9, ((0x3000 + (9 << 8)) + (2 << 4)) + 2, ((0x3000 + (7 << 8)) + (3 << 4)) + 9, ((0x3000 + (10 << 8)) + (2 << 4)) + 9, ((0x3000 + (9 << 8)) + (4 << 4)) + 10, (0x2000 + (7 << 8)) + (6 << 4), (0x2000 + (9 << 8)) + (8 << 4), 0x5000 + (9 << 8), ((0x3000 + (12 << 8)) + (7 << 4)) + 7, ((0x3000 + (11 << 8)) + (6 << 4)) + 12, ((0x3000 + (10 << 8)) + (12 << 4)) + 7, ((0x3000 + (0 << 8)) + (9 << 4)) + 9, (0x2000 + (0 << 8)) + (10 << 4), (0x2000 + (0 << 8)) + (11 << 4), (0x2000 + (0 << 8)) + (11 << 4), (0x2000 + (11 << 8)) + (0 << 4), ((0x3000 + (1 << 8)) + (9 << 4)) + 11, ((0x3000 + (6 << 8)) + (10 << 4)) + 8, (0x2000 + (1 << 8)) + (6 << 4), ((0x3000 + (6 << 8)) + (2 << 4)) + 5, ((0x3000 + (2 << 8)) + (6 << 4)) + 7, 0};
static const uint16_t code_check[] = {((0x3000 + (6 << 8)) + (0 << 4)) + 3, ((0x3000 + (7 << 8)) + (1 << 4)) + 3, (0x0000 + (0 << 8)) + (6 << 4), (0x0000 + (1 << 8)) + (7 << 4), ((0x3000 + (7 << 8)) + (0 << 4)) + 0, ((0x3000 + (6 << 8)) + (0 << 4)) + 7, (0x2000 + (6 << 8)) + (0 << 4), (0x2000 + (6 << 8)) + (0 << 4), (0x2000 + (6 << 8)) + (0 << 4), (0x1000 + (6 << 8)) + (4 << 4), ((0x3000 + (7 << 8)) + (1 << 4)) + 1, (0x2000 + (6 << 8)) + (7 << 4), 0x5000 + (6 << 8), ((0x3000 + (2 << 8)) + (3 << 4)) + 5, 0};
static const uint16_t code_affine[] = {(0x0000 + (6 << 8)) + (2 << 4), ((0x3000 + (7 << 8)) + (2 << 4)) + 2, ((0x3000 + (8 << 8)) + (2 << 4)) + 7, ((0x3000 + (7 << 8)) + (8 << 4)) + 5, ((0x4000 + (7 << 8)) + (8 << 4)) + 9, (0x0000 + (8 << 8)) + (1 << 4), ((0x3000 + (1 << 8)) + (7 << 4)) + 8, ((0x3000 + (8 << 8)) + (7 << 4)) + 6, (0x0000 + (7 << 8)) + (0 << 4), ((0x3000 + (0 << 8)) + (7 << 4)) + 8, 0};
static uint32_t run_code(jacobian *P1, const jacobian *P2, const curve_params *cc, const uint16_t *code)
{
  uint32_t r;
  uint32_t t[13][(528 + 61) / 31];
  size_t u;
  r = 1;
  memcpy(t[0], P1->c, (3 * ((528 + 61) / 31)) * (sizeof(uint32_t)));
  memcpy(t[3], P2->c, (3 * ((528 + 61) / 31)) * (sizeof(uint32_t)));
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
        memcpy(t[d], t[a], ((528 + 61) / 31) * (sizeof(uint32_t)));
        break;

      case 1:
        ctl = br_i31_add(t[d], t[a], 1);
        ctl |= NOT(br_i31_sub(t[d], cc->p, 0));
        br_i31_sub(t[d], cc->p, ctl);
        break;

      case 2:
        br_i31_add(t[d], cc->p, br_i31_sub(t[d], t[a], 1));
        break;

      case 3:
        br_i31_montymul(t[d], t[a], t[b], cc->p, cc->p0i);
        break;

      case 4:
        plen = ((cc->p[0] - (cc->p[0] >> 5)) + 7) >> 3;
        br_i31_encode(tp, plen, cc->p);
        tp[plen - 1] -= 2;
        br_i31_modpow(t[d], tp, plen, cc->p, cc->p0i, t[a], t[b]);
        break;

      default:
        r &= ~br_i31_iszero(t[d]);
        break;

    }

  }

  memcpy(P1->c, t[0], (3 * ((528 + 61) / 31)) * (sizeof(uint32_t)));
  return r;
}

static void set_one(uint32_t *x, const uint32_t *p)
{
  size_t plen;
  plen = (p[0] + 63) >> 5;
  memset(x, 0, plen * (sizeof(*x)));
  x[0] = p[0];
  x[1] = 0x00000001;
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
  plen = ((cc->p[0] - (cc->p[0] >> 5)) + 7) >> 3;
  if (len != (1 + (plen << 1)))
  {
    return 0;
  }
  r = br_i31_decode_mod(P->c[0], buf + 1, plen, cc->p);
  r &= br_i31_decode_mod(P->c[1], (buf + 1) + plen, plen, cc->p);
  r &= EQ(buf[0], 0x04);
  zlen = ((cc->p[0] + 63) >> 5) * (sizeof(uint32_t));
  memcpy(Q.c[0], cc->R2, zlen);
  memcpy(Q.c[1], cc->b, zlen);
  set_one(Q.c[2], cc->p);
  r &= ~run_code(P, &Q, cc, code_check);
  return r;
}

static void point_encode(void *dst, const jacobian *P, const curve_params *cc)
{
  unsigned char *buf;
  uint32_t xbl;
  size_t plen;
  jacobian Q;
  jacobian T;
  buf = dst;
  xbl = cc->p[0];
  xbl -= xbl >> 5;
  plen = (xbl + 7) >> 3;
  buf[0] = 0x04;
  memcpy(&Q, P, sizeof(*P));
  set_one(T.c[2], cc->p);
  run_code(&Q, &T, cc, code_affine);
  br_i31_encode(buf + 1, plen, Q.c[0]);
  br_i31_encode((buf + 1) + plen, plen, Q.c[1]);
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
  z = br_i31_iszero(P.c[2]);
  br_ccopy(z & (~t), &P, &Q, sizeof(Q));
  point_encode(A, &P, cc);
  r &= ~(z & t);
  return r;
}

