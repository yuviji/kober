typedef signed char int8_t;
typedef short int16_t;
typedef unsigned char uint8_t;
typedef int8_t i8;
typedef uint8_t u8;
typedef int16_t i16;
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
  i16 next_index;
  i8 next_digit;
  u8 next_check;
} slide_ctx;
void slide_init(slide_ctx *ctx, const u8 scalar[32])
{
  int i = 252;
  while ((i > 0) && (scalar_bit(scalar, i) == 0))
  {
    i--;
  }

  ctx->next_check = (u8) (i + 1);
  ctx->next_index = -1;
  ctx->next_digit = -1;
}

