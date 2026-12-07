typedef unsigned long size_t;
typedef int int32_t;
typedef int32_t i32;
typedef i32 fe[10];
static void fe_0(fe h)
{
  for (size_t _i_ = 0; _i_ < 10; _i_++)
    h[_i_] = 0;

}

static void fe_1(fe h)
{
  h[0] = 1;
  for (size_t _i_ = 0; _i_ < 9; _i_++)
    (h + 1)[_i_] = 0;

}

typedef struct 
{
  fe X;
  fe Y;
  fe Z;
  fe T;
} ge;
void ge_zero(ge *p)
{
  fe_0(p->X);
  fe_1(p->Y);
  fe_1(p->Z);
  fe_0(p->T);
}

