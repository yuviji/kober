inline static unsigned int gf256red(unsigned int x)
{
  unsigned int y;
  y = x >> 8;
  return ((((x ^ y) ^ (y << 1)) ^ (y << 3)) ^ (y << 4)) & 0xFF;
}

void inv_mix_columns(unsigned int *state)
{
  int i;
  for (i = 0; i < 16; i += 4)
  {
    unsigned int s0;
    unsigned int s1;
    unsigned int s2;
    unsigned int s3;
    unsigned int t0;
    unsigned int t1;
    unsigned int t2;
    unsigned int t3;
    s0 = state[i + 0];
    s1 = state[i + 1];
    s2 = state[i + 2];
    s3 = state[i + 3];
    t0 = ((((((((((s0 << 1) ^ (s0 << 2)) ^ (s0 << 3)) ^ s1) ^ (s1 << 1)) ^ (s1 << 3)) ^ s2) ^ (s2 << 2)) ^ (s2 << 3)) ^ s3) ^ (s3 << 3);
    t1 = (((((((((s0 ^ (s0 << 3)) ^ (s1 << 1)) ^ (s1 << 2)) ^ (s1 << 3)) ^ s2) ^ (s2 << 1)) ^ (s2 << 3)) ^ s3) ^ (s3 << 2)) ^ (s3 << 3);
    t2 = (((((((((s0 ^ (s0 << 2)) ^ (s0 << 3)) ^ s1) ^ (s1 << 3)) ^ (s2 << 1)) ^ (s2 << 2)) ^ (s2 << 3)) ^ s3) ^ (s3 << 1)) ^ (s3 << 3);
    t3 = (((((((((s0 ^ (s0 << 1)) ^ (s0 << 3)) ^ s1) ^ (s1 << 2)) ^ (s1 << 3)) ^ s2) ^ (s2 << 3)) ^ (s3 << 1)) ^ (s3 << 2)) ^ (s3 << 3);
    state[i + 0] = gf256red(t0);
    state[i + 1] = gf256red(t1);
    state[i + 2] = gf256red(t2);
    state[i + 3] = gf256red(t3);
  }

}

