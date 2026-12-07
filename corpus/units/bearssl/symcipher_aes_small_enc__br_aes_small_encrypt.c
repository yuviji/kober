typedef unsigned int uint32_t;
extern const unsigned char br_aes_S[];
static void add_round_key(unsigned int *state, const uint32_t *skeys)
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

static void sub_bytes(unsigned int *state)
{
  int i;
  for (i = 0; i < 16; i++)
  {
    state[i] = br_aes_S[state[i]];
  }

}

static void shift_rows(unsigned int *state)
{
  unsigned int tmp;
  tmp = state[1];
  state[1] = state[5];
  state[5] = state[9];
  state[9] = state[13];
  state[13] = tmp;
  tmp = state[2];
  state[2] = state[10];
  state[10] = tmp;
  tmp = state[6];
  state[6] = state[14];
  state[14] = tmp;
  tmp = state[15];
  state[15] = state[11];
  state[11] = state[7];
  state[7] = state[3];
  state[3] = tmp;
}

static void mix_columns(unsigned int *state)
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

void br_aes_small_encrypt(unsigned int num_rounds, const uint32_t *skey, void *data)
{
  unsigned char *buf;
  unsigned int state[16];
  unsigned int u;
  buf = data;
  for (u = 0; u < 16; u++)
  {
    state[u] = buf[u];
  }

  add_round_key(state, skey);
  for (u = 1; u < num_rounds; u++)
  {
    sub_bytes(state);
    shift_rows(state);
    mix_columns(state);
    add_round_key(state, skey + (u << 2));
  }

  sub_bytes(state);
  shift_rows(state);
  add_round_key(state, skey + (num_rounds << 2));
  for (u = 0; u < 16; u++)
  {
    buf[u] = state[u];
  }

}

