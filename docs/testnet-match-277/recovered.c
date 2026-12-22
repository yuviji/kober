#include "context.h"

#define CK 0xc8e42db6a01e5fb3ul
#define CV 0xe69726e71cb9adfdul
#define NW(x) ((x) * (2ul - CK * (x)))
#define CINV NW(NW(NW(NW(NW(CK)))))
#define CAND(r) ((CV - (r)) * CINV)
#define CINIT ((CAND(0ul) >> 62) == 0ul ? CAND(0ul) : (CAND(1ul) >> 62) == 1ul ? CAND(1ul) : (CAND(2ul) >> 62) == 2ul ? CAND(2ul) : CAND(3ul))

static void part(double **p_p)
{
  *(*p_p) *= 0x1.be8c26688e653p+1;
}

__attribute__((noinline)) static void fn_82cd43acb6_3(double *p)
{
  part(&p);
}

static void part_1(unsigned long *p_acc_a, unsigned long *p_ea)
{
  *p_ea = (*p_acc_a) ^ 0x5787cd7747b9d1eful;
}

double fn_82cd43acb6(double x)
{
  double ret_x;
  unsigned long acc_a;
  acc_a = 0x72ul;
  unsigned int ta = 0xbdb0u;
  unsigned long acc_c = 0x1c9bul;
  unsigned long ec = 0xe2a5f0023d8b7746ul;
  unsigned long acc_d = 0x72ul;
  unsigned long ea;
  unsigned long acc_e = 0x4f0eul;
  unsigned long acc_b = 0x7db66a4ul;
  unsigned int tb;
  unsigned long eb;
  unsigned long v;
  double r;
  wchar_t *w;
  x = 2.0 * ((x * 0.5) + floor(x * 0.5));
  v = ((unsigned long) (x * 7.0)) - 1;
  unsigned long n = v / 2;
  {
    unsigned int j = 0;
    if (6u > j)
    {
      do
      {
        ta = (ta * 0x12f68dafu) + (ta >> 18);
        j++;
      }
      while (6u > j);
    }
  }
  ta = ta / 44u;
  acc_a = acc_a + ((unsigned long) ta);
  long buf[64] = {0};
  unsigned long tc = CINIT;
  x -= n * 0.5;
  part_1(&acc_a, &ea);
  for (unsigned int j = 0; 5u > j; ++j)
  {
    tc = (tc * 0xc8e42db6a01e5fb3ul) + (tc >> 62);
    if ((tc & 15u) == 11u)
      break;
  }

  tc = tc >> 22;
  tc = tc & 0x1fffffful;
  for (unsigned int j = 0; j < 5u; j++)
  {
    tc = (tc * 0x5161aca5c1c24ef9ul) + (tc >> 1);
    if (20u == (tc & 31u))
      break;
  }

  unsigned int te_48699 = ((unsigned int) v) - 0x742a37du;
  w = wcscpy((wchar_t *) buf, (const wchar_t *) buf);
  w += wcslen((const wchar_t *) buf);
  long tmp = v + 0xf0bf073b87b36187ul;
  unsigned long td = v ^ 0xb11245956970ed00ul;
  eb = tmp;
  td = td ^ (td >> 32);
  for (unsigned int j = 0; 3u > j; j++)
  {
    unsigned int k = 0;
    for (; 2u > k;)
    {
      td = (td ^ (td * 16777216)) + (((unsigned long) (j + k)) * 0x3667ee6cc2b9e4f7ul);
      k++;
    }

  }

  td = td + ((td != v) * 0x300000ul);
  for (unsigned long j = 0; j < 3u; j++)
  {
    td = (td * 0xc448ab5e5503d481ul) + (td >> 4);
    if ((td & 3u) == 1u)
      break;
  }

  unsigned int ed_690448;
  ed_690448 = (td >> 1) & 0x1fffful;
  long tmp_1 = td ^ ed_690448;
  acc_d = acc_d + tmp_1;
  if ((w != 0) ^ ((acc_d >> 50) & 1))
  {
    tb = eb + 0x3a32b977u;
    tb = tb + ((tb < ((unsigned int) td)) * 6u);
    for (unsigned int j = 0; j < 9u; ++j)
    {
      tb = (tb * 0x213a0c5u) + (tb >> 28);
      if ((tb & 31u) == 8u)
        break;
    }

    tb = (tb > ((unsigned int) ec)) ? (tb - ((unsigned int) ec)) : (((unsigned int) ec) ^ tb);
    tb = (((unsigned int) (((int) tb) >> 6)) + (((unsigned int) ((signed char) (te_48699 - ((unsigned int) ea)))) + 0x397eu)) ^ ((unsigned int) td);
    acc_b ^= (unsigned long) tb;
    if (0x94 == (acc_b & 0xff))
    {
      ret_x = (double) acc_b;
      goto exit_x;
    }
    r = 2.0;
    goto done;
  }
  fn_82cd43acb6_3(&x);
  switch (n)
  {
    default:

    case 0:
      r = fn_82cd43acb6_1(x, 0.0, 0);
      goto done;

    case 1:
      r = fn_82cd43acb6_2(x, 0.0);
      goto done;

    case 2:
      r = fn_82cd43acb6_1(-x, 0.0, 0);
      goto done;

    case 3:
      r = -fn_82cd43acb6_2(x, 0.0);
      goto done;

  }

  done:
  te_48699 = (te_48699 + ((unsigned int) v)) + (((unsigned int) acc_a) * 0x3c0u);

  unsigned long acc_e_336924 = acc_e - ((unsigned long) te_48699);
  tc = tc - 0xe0dul;
  acc_c = acc_c + (tc ^ ec);
  {
    ret_x = ((r + ((double) acc_d)) + ((double) acc_e_336924)) + ((double) acc_c);
    goto exit_x;
  }
  exit_x:
  return ret_x;

}
