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
typedef unsigned int (*in_func)(void *, unsigned char **);
typedef int (*out_func)(void *, unsigned char *, unsigned int);
void *memcpy(void * restrict, const void * restrict, size_t);
typedef struct 
{
  unsigned char op;
  unsigned char bits;
  unsigned short val;
} code;
typedef enum 
{
  CODES,
  LENS,
  DISTS
} codetype;
int inflate_table(codetype type, unsigned short *lens, unsigned int codes, code **table, unsigned int *bits, unsigned short *work);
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
void inflate_fast(z_streamp strm, unsigned int start);
static void fixedtables(struct inflate_state *state)
{
  static const code lenfix[512] = {{96, 7, 0}, {0, 8, 80}, {0, 8, 16}, {20, 8, 115}, {18, 7, 31}, {0, 8, 112}, {0, 8, 48}, {0, 9, 192}, {16, 7, 10}, {0, 8, 96}, {0, 8, 32}, {0, 9, 160}, {0, 8, 0}, {0, 8, 128}, {0, 8, 64}, {0, 9, 224}, {16, 7, 6}, {0, 8, 88}, {0, 8, 24}, {0, 9, 144}, {19, 7, 59}, {0, 8, 120}, {0, 8, 56}, {0, 9, 208}, {17, 7, 17}, {0, 8, 104}, {0, 8, 40}, {0, 9, 176}, {0, 8, 8}, {0, 8, 136}, {0, 8, 72}, {0, 9, 240}, {16, 7, 4}, {0, 8, 84}, {0, 8, 20}, {21, 8, 227}, {19, 7, 43}, {0, 8, 116}, {0, 8, 52}, {0, 9, 200}, {17, 7, 13}, {0, 8, 100}, {0, 8, 36}, {0, 9, 168}, {0, 8, 4}, {0, 8, 132}, {0, 8, 68}, {0, 9, 232}, {16, 7, 8}, {0, 8, 92}, {0, 8, 28}, {0, 9, 152}, {20, 7, 83}, {0, 8, 124}, {0, 8, 60}, {0, 9, 216}, {18, 7, 23}, {0, 8, 108}, {0, 8, 44}, {0, 9, 184}, {0, 8, 12}, {0, 8, 140}, {0, 8, 76}, {0, 9, 248}, {16, 7, 3}, {0, 8, 82}, {0, 8, 18}, {21, 8, 163}, {19, 7, 35}, {0, 8, 114}, {0, 8, 50}, {0, 9, 196}, {17, 7, 11}, {0, 8, 98}, {0, 8, 34}, {0, 9, 164}, {0, 8, 2}, {0, 8, 130}, {0, 8, 66}, {0, 9, 228}, {16, 7, 7}, {0, 8, 90}, {0, 8, 26}, {0, 9, 148}, {20, 7, 67}, {0, 8, 122}, {0, 8, 58}, {0, 9, 212}, {18, 7, 19}, {0, 8, 106}, {0, 8, 42}, {0, 9, 180}, {0, 8, 10}, {0, 8, 138}, {0, 8, 74}, {0, 9, 244}, {16, 7, 5}, {0, 8, 86}, {0, 8, 22}, {64, 8, 0}, {19, 7, 51}, {0, 8, 118}, {0, 8, 54}, {0, 9, 204}, {17, 7, 15}, {0, 8, 102}, {0, 8, 38}, {0, 9, 172}, {0, 8, 6}, {0, 8, 134}, {0, 8, 70}, {0, 9, 236}, {16, 7, 9}, {0, 8, 94}, {0, 8, 30}, {0, 9, 156}, {20, 7, 99}, {0, 8, 126}, {0, 8, 62}, {0, 9, 220}, {18, 7, 27}, {0, 8, 110}, {0, 8, 46}, {0, 9, 188}, {0, 8, 14}, {0, 8, 142}, {0, 8, 78}, {0, 9, 252}, {96, 7, 0}, {0, 8, 81}, {0, 8, 17}, {21, 8, 131}, {18, 7, 31}, {0, 8, 113}, {0, 8, 49}, {0, 9, 194}, {16, 7, 10}, {0, 8, 97}, {0, 8, 33}, {0, 9, 162}, {0, 8, 1}, {0, 8, 129}, {0, 8, 65}, {0, 9, 226}, {16, 7, 6}, {0, 8, 89}, {0, 8, 25}, {0, 9, 146}, {19, 7, 59}, {0, 8, 121}, {0, 8, 57}, {0, 9, 210}, {17, 7, 17}, {0, 8, 105}, {0, 8, 41}, {0, 9, 178}, {0, 8, 9}, {0, 8, 137}, {0, 8, 73}, {0, 9, 242}, {16, 7, 4}, {0, 8, 85}, {0, 8, 21}, {16, 8, 258}, {19, 7, 43}, {0, 8, 117}, {0, 8, 53}, {0, 9, 202}, {17, 7, 13}, {0, 8, 101}, {0, 8, 37}, {0, 9, 170}, {0, 8, 5}, {0, 8, 133}, {0, 8, 69}, {0, 9, 234}, {16, 7, 8}, {0, 8, 93}, {0, 8, 29}, {0, 9, 154}, {20, 7, 83}, {0, 8, 125}, {0, 8, 61}, {0, 9, 218}, {18, 7, 23}, {0, 8, 109}, {0, 8, 45}, {0, 9, 186}, {0, 8, 13}, {0, 8, 141}, {0, 8, 77}, {0, 9, 250}, {16, 7, 3}, {0, 8, 83}, {0, 8, 19}, {21, 8, 195}, {19, 7, 35}, {0, 8, 115}, {0, 8, 51}, {0, 9, 198}, {17, 7, 11}, {0, 8, 99}, {0, 8, 35}, {0, 9, 166}, {0, 8, 3}, {0, 8, 131}, {0, 8, 67}, {0, 9, 230}, {16, 7, 7}, {0, 8, 91}, {0, 8, 27}, {0, 9, 150}, {20, 7, 67}, {0, 8, 123}, {0, 8, 59}, {0, 9, 214}, {18, 7, 19}, {0, 8, 107}, {0, 8, 43}, {0, 9, 182}, {0, 8, 11}, {0, 8, 139}, {0, 8, 75}, {0, 9, 246}, {16, 7, 5}, {0, 8, 87}, {0, 8, 23}, {64, 8, 0}, {19, 7, 51}, {0, 8, 119}, {0, 8, 55}, {0, 9, 206}, {17, 7, 15}, {0, 8, 103}, {0, 8, 39}, {0, 9, 174}, {0, 8, 7}, {0, 8, 135}, {0, 8, 71}, {0, 9, 238}, {16, 7, 9}, {0, 8, 95}, {0, 8, 31}, {0, 9, 158}, {20, 7, 99}, {0, 8, 127}, {0, 8, 63}, {0, 9, 222}, {18, 7, 27}, {0, 8, 111}, {0, 8, 47}, {0, 9, 190}, {0, 8, 15}, {0, 8, 143}, {0, 8, 79}, {0, 9, 254}, {96, 7, 0}, {0, 8, 80}, {0, 8, 16}, {20, 8, 115}, {18, 7, 31}, {0, 8, 112}, {0, 8, 48}, {0, 9, 193}, {16, 7, 10}, {0, 8, 96}, {0, 8, 32}, {0, 9, 161}, {0, 8, 0}, {0, 8, 128}, {0, 8, 64}, {0, 9, 225}, {16, 7, 6}, {0, 8, 88}, {0, 8, 24}, {0, 9, 145}, {19, 7, 59}, {0, 8, 120}, {0, 8, 56}, {0, 9, 209}, {17, 7, 17}, {0, 8, 104}, {0, 8, 40}, {0, 9, 177}, {0, 8, 8}, {0, 8, 136}, {0, 8, 72}, {0, 9, 241}, {16, 7, 4}, {0, 8, 84}, {0, 8, 20}, {21, 8, 227}, {19, 7, 43}, {0, 8, 116}, {0, 8, 52}, {0, 9, 201}, {17, 7, 13}, {0, 8, 100}, {0, 8, 36}, {0, 9, 169}, {0, 8, 4}, {0, 8, 132}, {0, 8, 68}, {0, 9, 233}, {16, 7, 8}, {0, 8, 92}, {0, 8, 28}, {0, 9, 153}, {20, 7, 83}, {0, 8, 124}, {0, 8, 60}, {0, 9, 217}, {18, 7, 23}, {0, 8, 108}, {0, 8, 44}, {0, 9, 185}, {0, 8, 12}, {0, 8, 140}, {0, 8, 76}, {0, 9, 249}, {16, 7, 3}, {0, 8, 82}, {0, 8, 18}, {21, 8, 163}, {19, 7, 35}, {0, 8, 114}, {0, 8, 50}, {0, 9, 197}, {17, 7, 11}, {0, 8, 98}, {0, 8, 34}, {0, 9, 165}, {0, 8, 2}, {0, 8, 130}, {0, 8, 66}, {0, 9, 229}, {16, 7, 7}, {0, 8, 90}, {0, 8, 26}, {0, 9, 149}, {20, 7, 67}, {0, 8, 122}, {0, 8, 58}, {0, 9, 213}, {18, 7, 19}, {0, 8, 106}, {0, 8, 42}, {0, 9, 181}, {0, 8, 10}, {0, 8, 138}, {0, 8, 74}, {0, 9, 245}, {16, 7, 5}, {0, 8, 86}, {0, 8, 22}, {64, 8, 0}, {19, 7, 51}, {0, 8, 118}, {0, 8, 54}, {0, 9, 205}, {17, 7, 15}, {0, 8, 102}, {0, 8, 38}, {0, 9, 173}, {0, 8, 6}, {0, 8, 134}, {0, 8, 70}, {0, 9, 237}, {16, 7, 9}, {0, 8, 94}, {0, 8, 30}, {0, 9, 157}, {20, 7, 99}, {0, 8, 126}, {0, 8, 62}, {0, 9, 221}, {18, 7, 27}, {0, 8, 110}, {0, 8, 46}, {0, 9, 189}, {0, 8, 14}, {0, 8, 142}, {0, 8, 78}, {0, 9, 253}, {96, 7, 0}, {0, 8, 81}, {0, 8, 17}, {21, 8, 131}, {18, 7, 31}, {0, 8, 113}, {0, 8, 49}, {0, 9, 195}, {16, 7, 10}, {0, 8, 97}, {0, 8, 33}, {0, 9, 163}, {0, 8, 1}, {0, 8, 129}, {0, 8, 65}, {0, 9, 227}, {16, 7, 6}, {0, 8, 89}, {0, 8, 25}, {0, 9, 147}, {19, 7, 59}, {0, 8, 121}, {0, 8, 57}, {0, 9, 211}, {17, 7, 17}, {0, 8, 105}, {0, 8, 41}, {0, 9, 179}, {0, 8, 9}, {0, 8, 137}, {0, 8, 73}, {0, 9, 243}, {16, 7, 4}, {0, 8, 85}, {0, 8, 21}, {16, 8, 258}, {19, 7, 43}, {0, 8, 117}, {0, 8, 53}, {0, 9, 203}, {17, 7, 13}, {0, 8, 101}, {0, 8, 37}, {0, 9, 171}, {0, 8, 5}, {0, 8, 133}, {0, 8, 69}, {0, 9, 235}, {16, 7, 8}, {0, 8, 93}, {0, 8, 29}, {0, 9, 155}, {20, 7, 83}, {0, 8, 125}, {0, 8, 61}, {0, 9, 219}, {18, 7, 23}, {0, 8, 109}, {0, 8, 45}, {0, 9, 187}, {0, 8, 13}, {0, 8, 141}, {0, 8, 77}, {0, 9, 251}, {16, 7, 3}, {0, 8, 83}, {0, 8, 19}, {21, 8, 195}, {19, 7, 35}, {0, 8, 115}, {0, 8, 51}, {0, 9, 199}, {17, 7, 11}, {0, 8, 99}, {0, 8, 35}, {0, 9, 167}, {0, 8, 3}, {0, 8, 131}, {0, 8, 67}, {0, 9, 231}, {16, 7, 7}, {0, 8, 91}, {0, 8, 27}, {0, 9, 151}, {20, 7, 67}, {0, 8, 123}, {0, 8, 59}, {0, 9, 215}, {18, 7, 19}, {0, 8, 107}, {0, 8, 43}, {0, 9, 183}, {0, 8, 11}, {0, 8, 139}, {0, 8, 75}, {0, 9, 247}, {16, 7, 5}, {0, 8, 87}, {0, 8, 23}, {64, 8, 0}, {19, 7, 51}, {0, 8, 119}, {0, 8, 55}, {0, 9, 207}, {17, 7, 15}, {0, 8, 103}, {0, 8, 39}, {0, 9, 175}, {0, 8, 7}, {0, 8, 135}, {0, 8, 71}, {0, 9, 239}, {16, 7, 9}, {0, 8, 95}, {0, 8, 31}, {0, 9, 159}, {20, 7, 99}, {0, 8, 127}, {0, 8, 63}, {0, 9, 223}, {18, 7, 27}, {0, 8, 111}, {0, 8, 47}, {0, 9, 191}, {0, 8, 15}, {0, 8, 143}, {0, 8, 79}, {0, 9, 255}};
  static const code distfix[32] = {{16, 5, 1}, {23, 5, 257}, {19, 5, 17}, {27, 5, 4097}, {17, 5, 5}, {25, 5, 1025}, {21, 5, 65}, {29, 5, 16385}, {16, 5, 3}, {24, 5, 513}, {20, 5, 33}, {28, 5, 8193}, {18, 5, 9}, {26, 5, 2049}, {22, 5, 129}, {64, 5, 0}, {16, 5, 2}, {23, 5, 385}, {19, 5, 25}, {27, 5, 6145}, {17, 5, 7}, {25, 5, 1537}, {21, 5, 97}, {29, 5, 24577}, {16, 5, 4}, {24, 5, 769}, {20, 5, 49}, {28, 5, 12289}, {18, 5, 13}, {26, 5, 3073}, {22, 5, 193}, {64, 5, 0}};
  state->lencode = lenfix;
  state->lenbits = 9;
  state->distcode = distfix;
  state->distbits = 5;
}

int inflateBack(z_streamp strm, in_func in, void *in_desc, out_func out, void *out_desc)
{
  struct inflate_state *state;
  unsigned char *next;
  unsigned char *put;
  unsigned int have;
  unsigned int left;
  unsigned long hold;
  unsigned int bits;
  unsigned int copy;
  unsigned char *from;
  code here;
  code last;
  unsigned int len;
  int ret;
  static const unsigned short order[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
  if ((strm == 0) || (strm->state == 0))
    return -2;
  state = (struct inflate_state *) strm->state;
  strm->msg = 0;
  state->mode = TYPE;
  state->last = 0;
  state->whave = 0;
  next = strm->next_in;
  have = (next != 0) ? (strm->avail_in) : (0);
  hold = 0;
  bits = 0;
  put = state->window;
  left = state->wsize;
  for (;;)
    switch (state->mode)
  {
    case TYPE:
      if (state->last)
    {
      do
      {
        hold >>= bits & 7;
        bits -= bits & 7;
      }
      while (0);
      state->mode = DONE;
      break;
    }
      do
    {
      while (bits < ((unsigned int) 3))
        do
      {
        do
        {
          if (have == 0)
          {
            have = in(in_desc, &next);
            if (have == 0)
            {
              next = 0;
              ret = -5;
              goto inf_leave;
            }
          }
        }
        while (0);
        have--;
        hold += ((unsigned long) (*(next++))) << bits;
        bits += 8;
      }
      while (0);

    }
    while (0);
      state->last = ((unsigned int) hold) & ((1U << 1) - 1);
      do
    {
      hold >>= 1;
      bits -= (unsigned int) 1;
    }
    while (0);
      switch (((unsigned int) hold) & ((1U << 2) - 1))
    {
      case 0:
        ;
        state->mode = STORED;
        break;

      case 1:
        fixedtables(state);
        ;
        state->mode = LEN;
        break;

      case 2:
        ;
        state->mode = TABLE;
        break;

      case 3:
        strm->msg = (char *) "invalid block type";
        state->mode = BAD;

    }

      do
    {
      hold >>= 2;
      bits -= (unsigned int) 2;
    }
    while (0);
      break;

    case STORED:
      do
    {
      hold >>= bits & 7;
      bits -= bits & 7;
    }
    while (0);
      do
    {
      while (bits < ((unsigned int) 32))
        do
      {
        do
        {
          if (have == 0)
          {
            have = in(in_desc, &next);
            if (have == 0)
            {
              next = 0;
              ret = -5;
              goto inf_leave;
            }
          }
        }
        while (0);
        have--;
        hold += ((unsigned long) (*(next++))) << bits;
        bits += 8;
      }
      while (0);

    }
    while (0);
      if ((hold & 0xffff) != ((hold >> 16) ^ 0xffff))
    {
      strm->msg = (char *) "invalid stored block lengths";
      state->mode = BAD;
      break;
    }
      state->length = ((unsigned int) hold) & 0xffff;
      ;
      do
    {
      hold = 0;
      bits = 0;
    }
    while (0);
      while (state->length != 0)
    {
      copy = state->length;
      do
      {
        if (have == 0)
        {
          have = in(in_desc, &next);
          if (have == 0)
          {
            next = 0;
            ret = -5;
            goto inf_leave;
          }
        }
      }
      while (0);
      do
      {
        if (left == 0)
        {
          put = state->window;
          left = state->wsize;
          state->whave = left;
          if (out(out_desc, put, left))
          {
            ret = -5;
            goto inf_leave;
          }
        }
      }
      while (0);
      if (copy > have)
        copy = have;
      if (copy > left)
        copy = left;
      memcpy(put, next, copy);
      have -= copy;
      next += copy;
      left -= copy;
      put += copy;
      state->length -= copy;
    }

      ;
      state->mode = TYPE;
      break;

    case TABLE:
      do
    {
      while (bits < ((unsigned int) 14))
        do
      {
        do
        {
          if (have == 0)
          {
            have = in(in_desc, &next);
            if (have == 0)
            {
              next = 0;
              ret = -5;
              goto inf_leave;
            }
          }
        }
        while (0);
        have--;
        hold += ((unsigned long) (*(next++))) << bits;
        bits += 8;
      }
      while (0);

    }
    while (0);
      state->nlen = (((unsigned int) hold) & ((1U << 5) - 1)) + 257;
      do
    {
      hold >>= 5;
      bits -= (unsigned int) 5;
    }
    while (0);
      state->ndist = (((unsigned int) hold) & ((1U << 5) - 1)) + 1;
      do
    {
      hold >>= 5;
      bits -= (unsigned int) 5;
    }
    while (0);
      state->ncode = (((unsigned int) hold) & ((1U << 4) - 1)) + 4;
      do
    {
      hold >>= 4;
      bits -= (unsigned int) 4;
    }
    while (0);
      if ((state->nlen > 286) || (state->ndist > 30))
    {
      strm->msg = (char *) "too many length or distance symbols";
      state->mode = BAD;
      break;
    }
      ;
      state->have = 0;
      while (state->have < state->ncode)
    {
      do
      {
        while (bits < ((unsigned int) 3))
          do
        {
          do
          {
            if (have == 0)
            {
              have = in(in_desc, &next);
              if (have == 0)
              {
                next = 0;
                ret = -5;
                goto inf_leave;
              }
            }
          }
          while (0);
          have--;
          hold += ((unsigned long) (*(next++))) << bits;
          bits += 8;
        }
        while (0);

      }
      while (0);
      state->lens[order[state->have++]] = (unsigned short) (((unsigned int) hold) & ((1U << 3) - 1));
      do
      {
        hold >>= 3;
        bits -= (unsigned int) 3;
      }
      while (0);
    }

      while (state->have < 19)
      state->lens[order[state->have++]] = 0;

      state->next = state->codes;
      state->lencode = (const code *) state->next;
      state->lenbits = 7;
      ret = inflate_table(CODES, state->lens, 19, &state->next, &state->lenbits, state->work);
      if (ret)
    {
      strm->msg = (char *) "invalid code lengths set";
      state->mode = BAD;
      break;
    }
      ;
      state->have = 0;
      while (state->have < (state->nlen + state->ndist))
    {
      for (;;)
      {
        here = state->lencode[((unsigned int) hold) & ((1U << state->lenbits) - 1)];
        if (((unsigned int) here.bits) <= bits)
          break;
        do
        {
          do
          {
            if (have == 0)
            {
              have = in(in_desc, &next);
              if (have == 0)
              {
                next = 0;
                ret = -5;
                goto inf_leave;
              }
            }
          }
          while (0);
          have--;
          hold += ((unsigned long) (*(next++))) << bits;
          bits += 8;
        }
        while (0);
      }

      if (here.val < 16)
      {
        do
        {
          hold >>= here.bits;
          bits -= (unsigned int) here.bits;
        }
        while (0);
        state->lens[state->have++] = here.val;
      }
      else
      {
        if (here.val == 16)
        {
          do
          {
            while (bits < ((unsigned int) (here.bits + 2)))
              do
            {
              do
              {
                if (have == 0)
                {
                  have = in(in_desc, &next);
                  if (have == 0)
                  {
                    next = 0;
                    ret = -5;
                    goto inf_leave;
                  }
                }
              }
              while (0);
              have--;
              hold += ((unsigned long) (*(next++))) << bits;
              bits += 8;
            }
            while (0);

          }
          while (0);
          do
          {
            hold >>= here.bits;
            bits -= (unsigned int) here.bits;
          }
          while (0);
          if (state->have == 0)
          {
            strm->msg = (char *) "invalid bit length repeat";
            state->mode = BAD;
            break;
          }
          len = (unsigned int) state->lens[state->have - 1];
          copy = 3 + (((unsigned int) hold) & ((1U << 2) - 1));
          do
          {
            hold >>= 2;
            bits -= (unsigned int) 2;
          }
          while (0);
        }
        else
          if (here.val == 17)
        {
          do
          {
            while (bits < ((unsigned int) (here.bits + 3)))
              do
            {
              do
              {
                if (have == 0)
                {
                  have = in(in_desc, &next);
                  if (have == 0)
                  {
                    next = 0;
                    ret = -5;
                    goto inf_leave;
                  }
                }
              }
              while (0);
              have--;
              hold += ((unsigned long) (*(next++))) << bits;
              bits += 8;
            }
            while (0);

          }
          while (0);
          do
          {
            hold >>= here.bits;
            bits -= (unsigned int) here.bits;
          }
          while (0);
          len = 0;
          copy = 3 + (((unsigned int) hold) & ((1U << 3) - 1));
          do
          {
            hold >>= 3;
            bits -= (unsigned int) 3;
          }
          while (0);
        }
        else
        {
          do
          {
            while (bits < ((unsigned int) (here.bits + 7)))
              do
            {
              do
              {
                if (have == 0)
                {
                  have = in(in_desc, &next);
                  if (have == 0)
                  {
                    next = 0;
                    ret = -5;
                    goto inf_leave;
                  }
                }
              }
              while (0);
              have--;
              hold += ((unsigned long) (*(next++))) << bits;
              bits += 8;
            }
            while (0);

          }
          while (0);
          do
          {
            hold >>= here.bits;
            bits -= (unsigned int) here.bits;
          }
          while (0);
          len = 0;
          copy = 11 + (((unsigned int) hold) & ((1U << 7) - 1));
          do
          {
            hold >>= 7;
            bits -= (unsigned int) 7;
          }
          while (0);
        }
        if ((state->have + copy) > (state->nlen + state->ndist))
        {
          strm->msg = (char *) "invalid bit length repeat";
          state->mode = BAD;
          break;
        }
        while (copy--)
          state->lens[state->have++] = (unsigned short) len;

      }
    }

      if (state->mode == BAD)
      break;
      if (state->lens[256] == 0)
    {
      strm->msg = (char *) "invalid code -- missing end-of-block";
      state->mode = BAD;
      break;
    }
      state->next = state->codes;
      state->lencode = (const code *) state->next;
      state->lenbits = 9;
      ret = inflate_table(LENS, state->lens, state->nlen, &state->next, &state->lenbits, state->work);
      if (ret)
    {
      strm->msg = (char *) "invalid literal/lengths set";
      state->mode = BAD;
      break;
    }
      state->distcode = (const code *) state->next;
      state->distbits = 6;
      ret = inflate_table(DISTS, state->lens + state->nlen, state->ndist, &state->next, &state->distbits, state->work);
      if (ret)
    {
      strm->msg = (char *) "invalid distances set";
      state->mode = BAD;
      break;
    }
      ;
      state->mode = LEN;

    case LEN:
      if ((have >= 6) && (left >= 258))
    {
      do
      {
        strm->next_out = put;
        strm->avail_out = left;
        strm->next_in = next;
        strm->avail_in = have;
        state->hold = hold;
        state->bits = bits;
      }
      while (0);
      if (state->whave < state->wsize)
        state->whave = state->wsize - left;
      inflate_fast(strm, state->wsize);
      do
      {
        put = strm->next_out;
        left = strm->avail_out;
        next = strm->next_in;
        have = strm->avail_in;
        hold = state->hold;
        bits = state->bits;
      }
      while (0);
      break;
    }
      for (;;)
    {
      here = state->lencode[((unsigned int) hold) & ((1U << state->lenbits) - 1)];
      if (((unsigned int) here.bits) <= bits)
        break;
      do
      {
        do
        {
          if (have == 0)
          {
            have = in(in_desc, &next);
            if (have == 0)
            {
              next = 0;
              ret = -5;
              goto inf_leave;
            }
          }
        }
        while (0);
        have--;
        hold += ((unsigned long) (*(next++))) << bits;
        bits += 8;
      }
      while (0);
    }

      if (here.op && ((here.op & 0xf0) == 0))
    {
      last = here;
      for (;;)
      {
        here = state->lencode[last.val + ((((unsigned int) hold) & ((1U << (last.bits + last.op)) - 1)) >> last.bits)];
        if (((unsigned int) (last.bits + here.bits)) <= bits)
          break;
        do
        {
          do
          {
            if (have == 0)
            {
              have = in(in_desc, &next);
              if (have == 0)
              {
                next = 0;
                ret = -5;
                goto inf_leave;
              }
            }
          }
          while (0);
          have--;
          hold += ((unsigned long) (*(next++))) << bits;
          bits += 8;
        }
        while (0);
      }

      do
      {
        hold >>= last.bits;
        bits -= (unsigned int) last.bits;
      }
      while (0);
    }
      do
    {
      hold >>= here.bits;
      bits -= (unsigned int) here.bits;
    }
    while (0);
      state->length = (unsigned int) here.val;
      if (here.op == 0)
    {
      ;
      do
      {
        if (left == 0)
        {
          put = state->window;
          left = state->wsize;
          state->whave = left;
          if (out(out_desc, put, left))
          {
            ret = -5;
            goto inf_leave;
          }
        }
      }
      while (0);
      *(put++) = (unsigned char) state->length;
      left--;
      state->mode = LEN;
      break;
    }
      if (here.op & 32)
    {
      ;
      state->mode = TYPE;
      break;
    }
      if (here.op & 64)
    {
      strm->msg = (char *) "invalid literal/length code";
      state->mode = BAD;
      break;
    }
      state->extra = ((unsigned int) here.op) & 15;
      if (state->extra != 0)
    {
      do
      {
        while (bits < ((unsigned int) state->extra))
          do
        {
          do
          {
            if (have == 0)
            {
              have = in(in_desc, &next);
              if (have == 0)
              {
                next = 0;
                ret = -5;
                goto inf_leave;
              }
            }
          }
          while (0);
          have--;
          hold += ((unsigned long) (*(next++))) << bits;
          bits += 8;
        }
        while (0);

      }
      while (0);
      state->length += ((unsigned int) hold) & ((1U << state->extra) - 1);
      do
      {
        hold >>= state->extra;
        bits -= (unsigned int) state->extra;
      }
      while (0);
    }
      ;
      for (;;)
    {
      here = state->distcode[((unsigned int) hold) & ((1U << state->distbits) - 1)];
      if (((unsigned int) here.bits) <= bits)
        break;
      do
      {
        do
        {
          if (have == 0)
          {
            have = in(in_desc, &next);
            if (have == 0)
            {
              next = 0;
              ret = -5;
              goto inf_leave;
            }
          }
        }
        while (0);
        have--;
        hold += ((unsigned long) (*(next++))) << bits;
        bits += 8;
      }
      while (0);
    }

      if ((here.op & 0xf0) == 0)
    {
      last = here;
      for (;;)
      {
        here = state->distcode[last.val + ((((unsigned int) hold) & ((1U << (last.bits + last.op)) - 1)) >> last.bits)];
        if (((unsigned int) (last.bits + here.bits)) <= bits)
          break;
        do
        {
          do
          {
            if (have == 0)
            {
              have = in(in_desc, &next);
              if (have == 0)
              {
                next = 0;
                ret = -5;
                goto inf_leave;
              }
            }
          }
          while (0);
          have--;
          hold += ((unsigned long) (*(next++))) << bits;
          bits += 8;
        }
        while (0);
      }

      do
      {
        hold >>= last.bits;
        bits -= (unsigned int) last.bits;
      }
      while (0);
    }
      do
    {
      hold >>= here.bits;
      bits -= (unsigned int) here.bits;
    }
    while (0);
      if (here.op & 64)
    {
      strm->msg = (char *) "invalid distance code";
      state->mode = BAD;
      break;
    }
      state->offset = (unsigned int) here.val;
      state->extra = ((unsigned int) here.op) & 15;
      if (state->extra != 0)
    {
      do
      {
        while (bits < ((unsigned int) state->extra))
          do
        {
          do
          {
            if (have == 0)
            {
              have = in(in_desc, &next);
              if (have == 0)
              {
                next = 0;
                ret = -5;
                goto inf_leave;
              }
            }
          }
          while (0);
          have--;
          hold += ((unsigned long) (*(next++))) << bits;
          bits += 8;
        }
        while (0);

      }
      while (0);
      state->offset += ((unsigned int) hold) & ((1U << state->extra) - 1);
      do
      {
        hold >>= state->extra;
        bits -= (unsigned int) state->extra;
      }
      while (0);
    }
      if (state->offset > (state->wsize - ((state->whave < state->wsize) ? (left) : (0))))
    {
      strm->msg = (char *) "invalid distance too far back";
      state->mode = BAD;
      break;
    }
      ;
      do
    {
      do
      {
        if (left == 0)
        {
          put = state->window;
          left = state->wsize;
          state->whave = left;
          if (out(out_desc, put, left))
          {
            ret = -5;
            goto inf_leave;
          }
        }
      }
      while (0);
      copy = state->wsize - state->offset;
      if (copy < left)
      {
        from = put + copy;
        copy = left - copy;
      }
      else
      {
        from = put - state->offset;
        copy = left;
      }
      if (copy > state->length)
        copy = state->length;
      state->length -= copy;
      left -= copy;
      do
      {
        *(put++) = *(from++);
      }
      while (--copy);
    }
    while (state->length != 0);
      break;

    case DONE:
      ret = 1;
      goto inf_leave;

    case BAD:
      ret = -3;
      goto inf_leave;

    default:
      ret = -2;
      goto inf_leave;

  }


  inf_leave:
  if (left < state->wsize)
  {
    if (out(out_desc, state->window, state->wsize - left) && (ret == 1))
      ret = -5;
  }

  strm->next_in = next;
  strm->avail_in = have;
  return ret;
}

