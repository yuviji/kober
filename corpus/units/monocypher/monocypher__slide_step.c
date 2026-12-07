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
int slide_step(slide_ctx *ctx, int width, int i, const u8 scalar[32])
{
  if (i == ctx->next_check)
  {
    if (scalar_bit(scalar, i) == scalar_bit(scalar, i - 1))
    {
      ctx->next_check--;
    }
    else
    {
      int w = (width <= (i + 1)) ? (width) : (i + 1);
      int v = -(scalar_bit(scalar, i) << (w - 1));
      for (int j = 0; j < (w - 1); j++)
      {
        v += scalar_bit(scalar, (i - (w - 1)) + j) << j;
      }

      v += scalar_bit(scalar, i - w);
      int lsb = v & ((~v) + 1);
      int s = ((((lsb & 0xAA) != 0) << 0) | (((lsb & 0xCC) != 0) << 1)) | (((lsb & 0xF0) != 0) << 2);
      ctx->next_index = (i16) ((i - (w - 1)) + s);
      ctx->next_digit = (i8) (v >> s);
      ctx->next_check -= (u8) w;
    }
  }
  return (i == ctx->next_index) ? (ctx->next_digit) : (0);
}

