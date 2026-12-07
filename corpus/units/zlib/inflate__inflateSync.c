typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
typedef void *voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);
struct internal_state;
typedef struct z_stream_s
{
  Bytef *next_in;
  uInt avail_in;
  uLong total_in;
  Bytef *next_out;
  uInt avail_out;
  uLong total_out;
  char *msg;
  struct internal_state *state;
  alloc_func zalloc;
  free_func zfree;
  voidpf opaque;
  int data_type;
  uLong adler;
  uLong reserved;
} z_stream;
typedef z_stream *z_streamp;
typedef struct gz_header_s
{
  int text;
  uLong time;
  int xflags;
  int os;
  Bytef *extra;
  uInt extra_len;
  uInt extra_max;
  Bytef *name;
  uInt name_max;
  Bytef *comment;
  uInt comm_max;
  int hcrc;
  int done;
} gz_header;
typedef gz_header *gz_headerp;
extern int inflateReset(z_streamp strm);
typedef struct 
{
  unsigned char op;
  unsigned char bits;
  unsigned short val;
} code;
typedef enum 
{
  HEAD = 16180,
  FLAGS,
  TIME,
  OS,
  EXLEN,
  EXTRA,
  NAME,
  COMMENT,
  HCRC,
  DICTID,
  DICT,
  TYPE,
  TYPEDO,
  STORED,
  COPY_,
  COPY,
  TABLE,
  LENLENS,
  CODELENS,
  LEN_,
  LEN,
  LENEXT,
  DIST,
  DISTEXT,
  MATCH,
  LIT,
  CHECK,
  LENGTH,
  DONE,
  BAD,
  MEM,
  SYNC
} inflate_mode;
struct inflate_state
{
  z_streamp strm;
  inflate_mode mode;
  int last;
  int wrap;
  int havedict;
  int flags;
  unsigned int dmax;
  unsigned long check;
  unsigned long total;
  gz_headerp head;
  unsigned int wbits;
  unsigned int wsize;
  unsigned int whave;
  unsigned int wnext;
  unsigned char *window;
  unsigned long hold;
  unsigned int bits;
  unsigned int length;
  unsigned int offset;
  unsigned int extra;
  const code *lencode;
  const code *distcode;
  unsigned int lenbits;
  unsigned int distbits;
  unsigned int ncode;
  unsigned int nlen;
  unsigned int ndist;
  unsigned int have;
  code *next;
  unsigned short lens[320];
  unsigned short work[288];
  code codes[852 + 592];
  int sane;
  int back;
  unsigned int was;
};
static int inflateStateCheck(z_streamp strm)
{
  struct inflate_state *state;
  if (((strm == 0) || (strm->zalloc == ((alloc_func) 0))) || (strm->zfree == ((free_func) 0)))
    return 1;
  state = (struct inflate_state *) strm->state;
  if ((((state == 0) || (state->strm != strm)) || (state->mode < HEAD)) || (state->mode > SYNC))
    return 1;
  return 0;
}

static unsigned int syncsearch(unsigned int *have, const unsigned char *buf, unsigned int len)
{
  unsigned int got;
  unsigned int next;
  got = *have;
  next = 0;
  while ((next < len) && (got < 4))
  {
    if (((int) buf[next]) == ((got < 2) ? (0) : (0xff)))
      got++;
    else
      if (buf[next])
      got = 0;
    else
      got = 4 - got;
    next++;
  }

  *have = got;
  return next;
}

int inflateSync(z_streamp strm)
{
  unsigned int len;
  int flags;
  unsigned long in;
  unsigned long out;
  unsigned char buf[4];
  struct inflate_state *state;
  if (inflateStateCheck(strm))
    return -2;
  state = (struct inflate_state *) strm->state;
  if ((strm->avail_in == 0) && (state->bits < 8))
    return -5;
  if (state->mode != SYNC)
  {
    state->mode = SYNC;
    state->hold >>= state->bits & 7;
    state->bits -= state->bits & 7;
    len = 0;
    while (state->bits >= 8)
    {
      buf[len++] = (unsigned char) state->hold;
      state->hold >>= 8;
      state->bits -= 8;
    }

    state->have = 0;
    syncsearch(&state->have, buf, len);
  }
  len = syncsearch(&state->have, strm->next_in, strm->avail_in);
  strm->avail_in -= len;
  strm->next_in += len;
  strm->total_in += len;
  if (state->have != 4)
    return -3;
  if (state->flags == (-1))
    state->wrap = 0;
  else
    state->wrap &= ~4;
  flags = state->flags;
  in = strm->total_in;
  out = strm->total_out;
  inflateReset(strm);
  strm->total_in = in;
  strm->total_out = out;
  state->flags = flags;
  state->mode = TYPE;
  return 0;
}

