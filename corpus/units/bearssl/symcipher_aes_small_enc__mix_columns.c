void mix_columns(unsigned int *state)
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
    t0 = ((((s0 << 1) ^ s1) ^ (s1 << 1)) ^ s2) ^ s3;
    t1 = (((s0 ^ (s1 << 1)) ^ s2) ^ (s2 << 1)) ^ s3;
    t2 = (((s0 ^ s1) ^ (s2 << 1)) ^ s3) ^ (s3 << 1);
    t3 = (((s0 ^ (s0 << 1)) ^ s1) ^ s2) ^ (s3 << 1);
    state[i + 0] = t0 ^ (((unsigned int) (-((int) (t0 >> 8)))) & 0x11B);
    state[i + 1] = t1 ^ (((unsigned int) (-((int) (t1 >> 8)))) & 0x11B);
    state[i + 2] = t2 ^ (((unsigned int) (-((int) (t2 >> 8)))) & 0x11B);
    state[i + 3] = t3 ^ (((unsigned int) (-((int) (t3 >> 8)))) & 0x11B);
  }

}

