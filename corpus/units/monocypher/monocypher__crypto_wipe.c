typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef uint8_t u8;
void crypto_wipe(void *secret, size_t size)
{
  volatile u8 *v_secret = (u8 *) secret;
  for (size_t _i_ = 0; _i_ < size; _i_++)
    v_secret[_i_] = 0;

}

