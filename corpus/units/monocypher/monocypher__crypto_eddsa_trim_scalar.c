typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef uint8_t u8;
void crypto_eddsa_trim_scalar(u8 out[32], const u8 in[32])
{
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    out[_i_] = in[_i_];

  out[0] &= 248;
  out[31] &= 127;
  out[31] |= 64;
}

