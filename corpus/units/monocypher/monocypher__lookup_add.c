typedef unsigned long size_t;
typedef int int32_t;
typedef long int64_t;
typedef unsigned char uint8_t;
typedef uint8_t u8;
typedef int32_t i32;
typedef int64_t i64;
typedef i32 fe[10];
static void fe_neg(fe h, const fe f)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = -f[i];

}

static void fe_add(fe h, const fe f, const fe g)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = f[i] + g[i];

}

static void fe_sub(fe h, const fe f, const fe g)
{
  for (size_t i = 0; i < 10; i++)
    h[i] = f[i] - g[i];

}

static void fe_cswap(fe f, fe g, int b)
{
  i32 mask = -b;
  for (size_t i = 0; i < 10; i++)
  {
    i32 x = (f[i] ^ g[i]) & mask;
    f[i] = f[i] ^ x;
    g[i] = g[i] ^ x;
  }

}

static void fe_ccopy(fe f, const fe g, int b)
{
  i32 mask = -b;
  for (size_t i = 0; i < 10; i++)
  {
    i32 x = (f[i] ^ g[i]) & mask;
    f[i] = f[i] ^ x;
  }

}

static void fe_mul(fe h, const fe f, const fe g)
{
  i32 f0 = f[0];
  i32 f1 = f[1];
  i32 f2 = f[2];
  i32 f3 = f[3];
  i32 f4 = f[4];
  i32 f5 = f[5];
  i32 f6 = f[6];
  i32 f7 = f[7];
  i32 f8 = f[8];
  i32 f9 = f[9];
  i32 g0 = g[0];
  i32 g1 = g[1];
  i32 g2 = g[2];
  i32 g3 = g[3];
  i32 g4 = g[4];
  i32 g5 = g[5];
  i32 g6 = g[6];
  i32 g7 = g[7];
  i32 g8 = g[8];
  i32 g9 = g[9];
  i32 F1 = f1 * 2;
  i32 F3 = f3 * 2;
  i32 F5 = f5 * 2;
  i32 F7 = f7 * 2;
  i32 F9 = f9 * 2;
  i32 G1 = g1 * 19;
  i32 G2 = g2 * 19;
  i32 G3 = g3 * 19;
  i32 G4 = g4 * 19;
  i32 G5 = g5 * 19;
  i32 G6 = g6 * 19;
  i32 G7 = g7 * 19;
  i32 G8 = g8 * 19;
  i32 G9 = g9 * 19;
  i64 t0 = (((((((((f0 * ((i64) g0)) + (F1 * ((i64) G9))) + (f2 * ((i64) G8))) + (F3 * ((i64) G7))) + (f4 * ((i64) G6))) + (F5 * ((i64) G5))) + (f6 * ((i64) G4))) + (F7 * ((i64) G3))) + (f8 * ((i64) G2))) + (F9 * ((i64) G1));
  i64 t1 = (((((((((f0 * ((i64) g1)) + (f1 * ((i64) g0))) + (f2 * ((i64) G9))) + (f3 * ((i64) G8))) + (f4 * ((i64) G7))) + (f5 * ((i64) G6))) + (f6 * ((i64) G5))) + (f7 * ((i64) G4))) + (f8 * ((i64) G3))) + (f9 * ((i64) G2));
  i64 t2 = (((((((((f0 * ((i64) g2)) + (F1 * ((i64) g1))) + (f2 * ((i64) g0))) + (F3 * ((i64) G9))) + (f4 * ((i64) G8))) + (F5 * ((i64) G7))) + (f6 * ((i64) G6))) + (F7 * ((i64) G5))) + (f8 * ((i64) G4))) + (F9 * ((i64) G3));
  i64 t3 = (((((((((f0 * ((i64) g3)) + (f1 * ((i64) g2))) + (f2 * ((i64) g1))) + (f3 * ((i64) g0))) + (f4 * ((i64) G9))) + (f5 * ((i64) G8))) + (f6 * ((i64) G7))) + (f7 * ((i64) G6))) + (f8 * ((i64) G5))) + (f9 * ((i64) G4));
  i64 t4 = (((((((((f0 * ((i64) g4)) + (F1 * ((i64) g3))) + (f2 * ((i64) g2))) + (F3 * ((i64) g1))) + (f4 * ((i64) g0))) + (F5 * ((i64) G9))) + (f6 * ((i64) G8))) + (F7 * ((i64) G7))) + (f8 * ((i64) G6))) + (F9 * ((i64) G5));
  i64 t5 = (((((((((f0 * ((i64) g5)) + (f1 * ((i64) g4))) + (f2 * ((i64) g3))) + (f3 * ((i64) g2))) + (f4 * ((i64) g1))) + (f5 * ((i64) g0))) + (f6 * ((i64) G9))) + (f7 * ((i64) G8))) + (f8 * ((i64) G7))) + (f9 * ((i64) G6));
  i64 t6 = (((((((((f0 * ((i64) g6)) + (F1 * ((i64) g5))) + (f2 * ((i64) g4))) + (F3 * ((i64) g3))) + (f4 * ((i64) g2))) + (F5 * ((i64) g1))) + (f6 * ((i64) g0))) + (F7 * ((i64) G9))) + (f8 * ((i64) G8))) + (F9 * ((i64) G7));
  i64 t7 = (((((((((f0 * ((i64) g7)) + (f1 * ((i64) g6))) + (f2 * ((i64) g5))) + (f3 * ((i64) g4))) + (f4 * ((i64) g3))) + (f5 * ((i64) g2))) + (f6 * ((i64) g1))) + (f7 * ((i64) g0))) + (f8 * ((i64) G9))) + (f9 * ((i64) G8));
  i64 t8 = (((((((((f0 * ((i64) g8)) + (F1 * ((i64) g7))) + (f2 * ((i64) g6))) + (F3 * ((i64) g5))) + (f4 * ((i64) g4))) + (F5 * ((i64) g3))) + (f6 * ((i64) g2))) + (F7 * ((i64) g1))) + (f8 * ((i64) g0))) + (F9 * ((i64) G9));
  i64 t9 = (((((((((f0 * ((i64) g9)) + (f1 * ((i64) g8))) + (f2 * ((i64) g7))) + (f3 * ((i64) g6))) + (f4 * ((i64) g5))) + (f5 * ((i64) g4))) + (f6 * ((i64) g3))) + (f7 * ((i64) g2))) + (f8 * ((i64) g1))) + (f9 * ((i64) g0));
  i64 c;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t1 + (((i64) 1) << 24)) >> 25;
  t1 -= c * (((i64) 1) << 25);
  t2 += c;
  c = (t5 + (((i64) 1) << 24)) >> 25;
  t5 -= c * (((i64) 1) << 25);
  t6 += c;
  c = (t2 + (((i64) 1) << 25)) >> 26;
  t2 -= c * (((i64) 1) << 26);
  t3 += c;
  c = (t6 + (((i64) 1) << 25)) >> 26;
  t6 -= c * (((i64) 1) << 26);
  t7 += c;
  c = (t3 + (((i64) 1) << 24)) >> 25;
  t3 -= c * (((i64) 1) << 25);
  t4 += c;
  c = (t7 + (((i64) 1) << 24)) >> 25;
  t7 -= c * (((i64) 1) << 25);
  t8 += c;
  c = (t4 + (((i64) 1) << 25)) >> 26;
  t4 -= c * (((i64) 1) << 26);
  t5 += c;
  c = (t8 + (((i64) 1) << 25)) >> 26;
  t8 -= c * (((i64) 1) << 26);
  t9 += c;
  c = (t9 + (((i64) 1) << 24)) >> 25;
  t9 -= c * (((i64) 1) << 25);
  t0 += c * 19;
  c = (t0 + (((i64) 1) << 25)) >> 26;
  t0 -= c * (((i64) 1) << 26);
  t1 += c;
  h[0] = (i32) t0;
  h[1] = (i32) t1;
  h[2] = (i32) t2;
  h[3] = (i32) t3;
  h[4] = (i32) t4;
  h[5] = (i32) t5;
  h[6] = (i32) t6;
  h[7] = (i32) t7;
  h[8] = (i32) t8;
  h[9] = (i32) t9;
}

static int scalar_bit(const u8 s[32], int i)
{
  if (i < 0)
  {
    return 0;
  }
  return (s[i >> 3] >> (i & 7)) & 1;
}

typedef struct 
{
  fe X;
  fe Y;
  fe Z;
  fe T;
} ge;
typedef struct 
{
  fe Yp;
  fe Ym;
  fe T2;
} ge_precomp;
static void ge_madd(ge *s, const ge *p, const ge_precomp *q, fe a, fe b)
{
  fe_add(a, p->Y, p->X);
  fe_sub(b, p->Y, p->X);
  fe_mul(a, a, q->Yp);
  fe_mul(b, b, q->Ym);
  fe_add(s->Y, a, b);
  fe_sub(s->X, a, b);
  fe_add(s->Z, p->Z, p->Z);
  fe_mul(s->T, p->T, q->T2);
  fe_add(a, s->Z, s->T);
  fe_sub(b, s->Z, s->T);
  fe_mul(s->T, s->X, s->Y);
  fe_mul(s->X, s->X, b);
  fe_mul(s->Y, s->Y, a);
  fe_mul(s->Z, a, b);
}

void lookup_add(ge *p, ge_precomp *tmp_c, fe tmp_a, fe tmp_b, const ge_precomp comb[8], const u8 scalar[32], int i)
{
  u8 teeth = (u8) (((scalar_bit(scalar, i) + (scalar_bit(scalar, i + 32) << 1)) + (scalar_bit(scalar, i + 64) << 2)) + (scalar_bit(scalar, i + 96) << 3));
  u8 high = teeth >> 3;
  u8 index = (teeth ^ (high - 1)) & 7;
  for (size_t j = 0; j < 8; j++)
  {
    i32 select = 1 & (((j ^ index) - 1) >> 8);
    fe_ccopy(tmp_c->Yp, comb[j].Yp, select);
    fe_ccopy(tmp_c->Ym, comb[j].Ym, select);
    fe_ccopy(tmp_c->T2, comb[j].T2, select);
  }

  fe_neg(tmp_a, tmp_c->T2);
  fe_cswap(tmp_c->T2, tmp_a, high ^ 1);
  fe_cswap(tmp_c->Yp, tmp_c->Ym, high ^ 1);
  ge_madd(p, p, tmp_c, tmp_a, tmp_b);
}

