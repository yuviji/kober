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
void inflate_fast(z_streamp strm, unsigned int start)
{
  struct inflate_state *state;
  unsigned char *in;
  unsigned char *last;
  unsigned char *out;
  unsigned char *beg;
  unsigned char *end;
  unsigned int wsize;
  unsigned int whave;
  unsigned int wnext;
  unsigned char *window;
  unsigned long hold;
  unsigned int bits;
  const code *lcode;
  const code *dcode;
  unsigned int lmask;
  unsigned int dmask;
  const code *here;
  unsigned int op;
  unsigned int len;
  unsigned int dist;
  unsigned char *from;
  state = (struct inflate_state *) strm->state;
  in = strm->next_in;
  last = in + (strm->avail_in - 5);
  out = strm->next_out;
  beg = out - (start - strm->avail_out);
  end = out + (strm->avail_out - 257);
  wsize = state->wsize;
  whave = state->whave;
  wnext = state->wnext;
  window = state->window;
  hold = state->hold;
  bits = state->bits;
  lcode = state->lencode;
  dcode = state->distcode;
  lmask = (1U << state->lenbits) - 1;
  dmask = (1U << state->distbits) - 1;
  do
  {
    if (bits < 15)
    {
      hold += ((unsigned long) (*(in++))) << bits;
      bits += 8;
      hold += ((unsigned long) (*(in++))) << bits;
      bits += 8;
    }
    here = lcode + (hold & lmask);
    dolen:
    op = (unsigned int) here->bits;

    hold >>= op;
    bits -= op;
    op = (unsigned int) here->op;
    if (op == 0)
    {
      ;
      *(out++) = (unsigned char) here->val;
    }
    else
      if (op & 16)
    {
      len = (unsigned int) here->val;
      op &= 15;
      if (op)
      {
        if (bits < op)
        {
          hold += ((unsigned long) (*(in++))) << bits;
          bits += 8;
        }
        len += ((unsigned int) hold) & ((1U << op) - 1);
        hold >>= op;
        bits -= op;
      }
      ;
      if (bits < 15)
      {
        hold += ((unsigned long) (*(in++))) << bits;
        bits += 8;
        hold += ((unsigned long) (*(in++))) << bits;
        bits += 8;
      }
      here = dcode + (hold & dmask);
      dodist:
      op = (unsigned int) here->bits;

      hold >>= op;
      bits -= op;
      op = (unsigned int) here->op;
      if (op & 16)
      {
        dist = (unsigned int) here->val;
        op &= 15;
        if (bits < op)
        {
          hold += ((unsigned long) (*(in++))) << bits;
          bits += 8;
          if (bits < op)
          {
            hold += ((unsigned long) (*(in++))) << bits;
            bits += 8;
          }
        }
        dist += ((unsigned int) hold) & ((1U << op) - 1);
        hold >>= op;
        bits -= op;
        ;
        op = (unsigned int) (out - beg);
        if (dist > op)
        {
          op = dist - op;
          if (op > whave)
          {
            if (state->sane)
            {
              strm->msg = (char *) "invalid distance too far back";
              state->mode = BAD;
              break;
            }
          }
          from = window;
          if (wnext == 0)
          {
            from += wsize - op;
            if (op < len)
            {
              len -= op;
              do
              {
                *(out++) = *(from++);
              }
              while (--op);
              from = out - dist;
            }
          }
          else
            if (wnext < op)
          {
            from += (wsize + wnext) - op;
            op -= wnext;
            if (op < len)
            {
              len -= op;
              do
              {
                *(out++) = *(from++);
              }
              while (--op);
              from = window;
              if (wnext < len)
              {
                op = wnext;
                len -= op;
                do
                {
                  *(out++) = *(from++);
                }
                while (--op);
                from = out - dist;
              }
            }
          }
          else
          {
            from += wnext - op;
            if (op < len)
            {
              len -= op;
              do
              {
                *(out++) = *(from++);
              }
              while (--op);
              from = out - dist;
            }
          }
          while (len > 2)
          {
            *(out++) = *(from++);
            *(out++) = *(from++);
            *(out++) = *(from++);
            len -= 3;
          }

          if (len)
          {
            *(out++) = *(from++);
            if (len > 1)
              *(out++) = *(from++);
          }
        }
        else
        {
          from = out - dist;
          do
          {
            *(out++) = *(from++);
            *(out++) = *(from++);
            *(out++) = *(from++);
            len -= 3;
          }
          while (len > 2);
          if (len)
          {
            *(out++) = *(from++);
            if (len > 1)
              *(out++) = *(from++);
          }
        }
      }
      else
        if ((op & 64) == 0)
      {
        here = (dcode + here->val) + (hold & ((1U << op) - 1));
        goto dodist;
      }
      else
      {
        strm->msg = (char *) "invalid distance code";
        state->mode = BAD;
        break;
      }
    }
    else
      if ((op & 64) == 0)
    {
      here = (lcode + here->val) + (hold & ((1U << op) - 1));
      goto dolen;
    }
    else
      if (op & 32)
    {
      ;
      state->mode = TYPE;
      break;
    }
    else
    {
      strm->msg = (char *) "invalid literal/length code";
      state->mode = BAD;
      break;
    }
  }
  while ((in < last) && (out < end));
  len = bits >> 3;
  in -= len;
  bits -= len << 3;
  hold &= (1U << bits) - 1;
  strm->next_in = in;
  strm->next_out = out;
  strm->avail_in = (unsigned int) ((in < last) ? (5 + (last - in)) : (5 - (in - last)));
  strm->avail_out = (unsigned int) ((out < end) ? (257 + (end - out)) : (257 - (out - end)));
  state->hold = hold;
  state->bits = bits;
  return;
}

