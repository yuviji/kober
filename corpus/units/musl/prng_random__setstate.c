typedef unsigned int uint32_t;
void __lock(volatile int *);
void __unlock(volatile int *);
static uint32_t init[] = {0x00000000, 0x5851f42d, 0xc0b18ccf, 0xcbb5f646, 0xc7033129, 0x30705b04, 0x20fd5db4, 0x9a8b7f78, 0x502959d8, 0xab894868, 0x6c0356a7, 0x88cdb7ff, 0xb477d43f, 0x70a3a52b, 0xa8e4baf1, 0xfd8341fc, 0x8ae16fd9, 0x742d2f7a, 0x0d1f0796, 0x76035e09, 0x40f7702c, 0x6fa72ca5, 0xaaa84157, 0x58a0df74, 0xc74a0364, 0xae533cc4, 0x04185faf, 0x6de3b115, 0x0cab8628, 0xf043bfa4, 0x398150e9, 0x37521657};
static int n = 31;
static int i = 3;
static int j = 0;
static uint32_t *x = init + 1;
static volatile int lock[1];
static void *savestate()
{
  x[-1] = ((n << 16) | (i << 8)) | j;
  return x - 1;
}

static void loadstate(uint32_t *state)
{
  x = state + 1;
  n = x[-1] >> 16;
  i = (x[-1] >> 8) & 0xff;
  j = x[-1] & 0xff;
}

char *setstate(char *state)
{
  void *old;
  __lock(lock);
  old = savestate();
  loadstate((uint32_t *) state);
  __unlock(lock);
  return old;
}

