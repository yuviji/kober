typedef unsigned int uint32_t;
inline static uint32_t rotr16(uint32_t x)
{
  return (x << 16) | (x >> 16);
}

void mix_columns(uint32_t *q)
{
  uint32_t q0;
  uint32_t q1;
  uint32_t q2;
  uint32_t q3;
  uint32_t q4;
  uint32_t q5;
  uint32_t q6;
  uint32_t q7;
  uint32_t r0;
  uint32_t r1;
  uint32_t r2;
  uint32_t r3;
  uint32_t r4;
  uint32_t r5;
  uint32_t r6;
  uint32_t r7;
  q0 = q[0];
  q1 = q[1];
  q2 = q[2];
  q3 = q[3];
  q4 = q[4];
  q5 = q[5];
  q6 = q[6];
  q7 = q[7];
  r0 = (q0 >> 8) | (q0 << 24);
  r1 = (q1 >> 8) | (q1 << 24);
  r2 = (q2 >> 8) | (q2 << 24);
  r3 = (q3 >> 8) | (q3 << 24);
  r4 = (q4 >> 8) | (q4 << 24);
  r5 = (q5 >> 8) | (q5 << 24);
  r6 = (q6 >> 8) | (q6 << 24);
  r7 = (q7 >> 8) | (q7 << 24);
  q[0] = ((q7 ^ r7) ^ r0) ^ rotr16(q0 ^ r0);
  q[1] = ((((q0 ^ r0) ^ q7) ^ r7) ^ r1) ^ rotr16(q1 ^ r1);
  q[2] = ((q1 ^ r1) ^ r2) ^ rotr16(q2 ^ r2);
  q[3] = ((((q2 ^ r2) ^ q7) ^ r7) ^ r3) ^ rotr16(q3 ^ r3);
  q[4] = ((((q3 ^ r3) ^ q7) ^ r7) ^ r4) ^ rotr16(q4 ^ r4);
  q[5] = ((q4 ^ r4) ^ r5) ^ rotr16(q5 ^ r5);
  q[6] = ((q5 ^ r5) ^ r6) ^ rotr16(q6 ^ r6);
  q[7] = ((q6 ^ r6) ^ r7) ^ rotr16(q7 ^ r7);
}

