typedef unsigned int uint32_t;
void br_aes_ct_ortho(uint32_t *q);
void br_aes_ct_bitslice_Sbox(uint32_t *q);
uint32_t sub_word(uint32_t x)
{
  uint32_t q[8];
  int i;
  for (i = 0; i < 8; i++)
  {
    q[i] = x;
  }

  br_aes_ct_ortho(q);
  br_aes_ct_bitslice_Sbox(q);
  br_aes_ct_ortho(q);
  return q[0];
}

