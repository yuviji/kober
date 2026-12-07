typedef unsigned long size_t;
typedef struct 
{
  int curve;
  const unsigned char *order;
  size_t order_len;
  const unsigned char *generator;
  size_t generator_len;
} br_ec_curve_def;
extern const br_ec_curve_def br_secp256r1;
extern const br_ec_curve_def br_secp384r1;
extern const br_ec_curve_def br_secp521r1;
static const br_ec_curve_def *id_to_curve_def(int curve)
{
  switch (curve)
  {
    case 23:
      return &br_secp256r1;

    case 24:
      return &br_secp384r1;

    case 25:
      return &br_secp521r1;

  }

  return (void *) 0;
}

static const unsigned char *api_generator(int curve, size_t *len)
{
  const br_ec_curve_def *cd;
  cd = id_to_curve_def(curve);
  *len = cd->generator_len;
  return cd->generator;
}

size_t api_xoff(int curve, size_t *len)
{
  api_generator(curve, len);
  *len >>= 1;
  return 1;
}

