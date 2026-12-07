typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

uint32_t br_i31_iszero(const uint32_t *x);
uint32_t br_i31_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
void br_i31_encode(void *dst, size_t len, const uint32_t *x);
void br_i31_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i);
void br_i31_modpow(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *t1, uint32_t *t2);
typedef struct 
{
  const uint32_t *p;
  const uint32_t *b;
  const uint32_t *R2;
  uint32_t p0i;
} curve_params;
typedef struct 
{
  uint32_t c[3][(528 + 61) / 31];
} jacobian;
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

void point_encode(void *dst, const jacobian *P, const curve_params *cc)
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

