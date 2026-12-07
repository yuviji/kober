typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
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
void point_zero(jacobian *P, const curve_params *cc)
{
  memset(P, 0, sizeof(*P));
  P->c[0][0] = (P->c[1][0] = (P->c[2][0] = cc->p[0]));
}

