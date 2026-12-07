typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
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
void point_zero(jacobian *P, const curve_params *cc)
{
  memset(P, 0, sizeof(*P));
  P->c[0][0] = (P->c[1][0] = (P->c[2][0] = cc->p[0]));
}

