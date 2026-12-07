typedef unsigned int uint32_t;
typedef uint32_t BF_word;
typedef BF_word BF_key[16 + 2];
typedef union 
{
  struct 
  {
    BF_key P;
    BF_word S[4][0x100];
  } s;
  BF_word PS[(16 + 2) + (4 * 0x100)];
} BF_ctx;
BF_word BF_encrypt(BF_ctx *ctx, BF_word L, BF_word R, BF_word *start, BF_word *end)
{
  BF_word tmp1;
  BF_word tmp2;
  BF_word tmp3;
  BF_word tmp4;
  BF_word *ptr = start;
  do
  {
    L ^= ctx->s.P[0];
    for (int i = 0; i < 16; i += 2)
    {
      tmp1 = L & 0xFF;
      tmp2 = L >> 8;
      tmp2 &= 0xFF;
      tmp3 = L >> 16;
      tmp3 &= 0xFF;
      tmp4 = L >> 24;
      tmp1 = ctx->s.S[3][tmp1];
      tmp2 = ctx->s.S[2][tmp2];
      tmp3 = ctx->s.S[1][tmp3];
      tmp3 += ctx->s.S[0][tmp4];
      tmp3 ^= tmp2;
      R ^= ctx->s.P[i + 1];
      tmp3 += tmp1;
      R ^= tmp3;
      ;
      tmp1 = R & 0xFF;
      tmp2 = R >> 8;
      tmp2 &= 0xFF;
      tmp3 = R >> 16;
      tmp3 &= 0xFF;
      tmp4 = R >> 24;
      tmp1 = ctx->s.S[3][tmp1];
      tmp2 = ctx->s.S[2][tmp2];
      tmp3 = ctx->s.S[1][tmp3];
      tmp3 += ctx->s.S[0][tmp4];
      tmp3 ^= tmp2;
      L ^= ctx->s.P[(i + 1) + 1];
      tmp3 += tmp1;
      L ^= tmp3;
      ;
    }

    tmp4 = R;
    R = L;
    L = tmp4 ^ ctx->s.P[16 + 1];
    *(ptr++) = L;
    *(ptr++) = R;
  }
  while (ptr < end);
  return L;
}

