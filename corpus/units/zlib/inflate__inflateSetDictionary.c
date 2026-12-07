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
extern uLong adler32(uLong adler, const Bytef *buf, uInt len);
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

static int updatewindow(z_streamp strm, const Bytef *end, unsigned int copy)
{
  struct inflate_state *state;
  unsigned int dist;
  state = (struct inflate_state *) strm->state;
  if (state->window == 0)
  {
    state->window = (unsigned char *) (*strm->zalloc)(strm->opaque, 1U << state->wbits, sizeof(unsigned char));
    if (state->window == 0)
      return 1;
  }
  if (state->wsize == 0)
  {
    state->wsize = 1U << state->wbits;
    state->wnext = 0;
    state->whave = 0;
  }
  if (copy >= state->wsize)
  {
    memcpy(state->window, end - state->wsize, state->wsize);
    state->wnext = 0;
    state->whave = state->wsize;
  }
  else
  {
    dist = state->wsize - state->wnext;
    if (dist > copy)
      dist = copy;
    memcpy(state->window + state->wnext, end - copy, dist);
    copy -= dist;
    if (copy)
    {
      memcpy(state->window, end - copy, copy);
      state->wnext = copy;
      state->whave = state->wsize;
    }
    else
    {
      state->wnext += dist;
      if (state->wnext == state->wsize)
        state->wnext = 0;
      if (state->whave < state->wsize)
        state->whave += dist;
    }
  }
  return 0;
}

int inflateSetDictionary(z_streamp strm, const Bytef *dictionary, uInt dictLength)
{
  struct inflate_state *state;
  unsigned long dictid;
  int ret;
  if (inflateStateCheck(strm))
    return -2;
  state = (struct inflate_state *) strm->state;
  if ((state->wrap != 0) && (state->mode != DICT))
    return -2;
  if (state->mode == DICT)
  {
    dictid = adler32(0L, 0, 0);
    dictid = adler32(dictid, dictionary, dictLength);
    if (dictid != state->check)
      return -3;
  }
  ret = updatewindow(strm, dictionary + dictLength, dictLength);
  if (ret)
  {
    state->mode = MEM;
    return -4;
  }
  state->havedict = 1;
  ;
  return 0;
}

