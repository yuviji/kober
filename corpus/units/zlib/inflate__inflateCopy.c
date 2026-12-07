typedef unsigned long size_t;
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
void *memcpy(void * restrict, const void * restrict, size_t);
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

int inflateCopy(z_streamp dest, z_streamp source)
{
  struct inflate_state *state;
  struct inflate_state *copy;
  unsigned char *window;
  unsigned int wsize;
  if (inflateStateCheck(source) || (dest == 0))
    return -2;
  state = (struct inflate_state *) source->state;
  copy = (struct inflate_state *) (*source->zalloc)(source->opaque, 1, sizeof(struct inflate_state));
  if (copy == 0)
    return -4;
  window = 0;
  if (state->window != 0)
  {
    window = (unsigned char *) (*source->zalloc)(source->opaque, 1U << state->wbits, sizeof(unsigned char));
    if (window == 0)
    {
      (*source->zfree)(source->opaque, (voidpf) copy);
      return -4;
    }
  }
  memcpy((voidpf) dest, (voidpf) source, sizeof(z_stream));
  memcpy((voidpf) copy, (voidpf) state, sizeof(struct inflate_state));
  copy->strm = dest;
  if ((state->lencode >= state->codes) && (state->lencode <= ((state->codes + (852 + 592)) - 1)))
  {
    copy->lencode = copy->codes + (state->lencode - state->codes);
    copy->distcode = copy->codes + (state->distcode - state->codes);
  }
  copy->next = copy->codes + (state->next - state->codes);
  if (window != 0)
  {
    wsize = 1U << state->wbits;
    memcpy(window, state->window, wsize);
  }
  copy->window = window;
  dest->state = (struct internal_state *) copy;
  return 0;
}

