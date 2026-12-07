typedef unsigned int uint32_t;
void add_round_key(unsigned int *state, const uint32_t *skeys)
{
  int i;
  for (i = 0; i < 16; i += 4)
  {
    uint32_t k;
    k = *(skeys++);
    state[i + 0] ^= (unsigned int) (k >> 24);
    state[i + 1] ^= ((unsigned int) (k >> 16)) & 0xFF;
    state[i + 2] ^= ((unsigned int) (k >> 8)) & 0xFF;
    state[i + 3] ^= ((unsigned int) k) & 0xFF;
  }

}

