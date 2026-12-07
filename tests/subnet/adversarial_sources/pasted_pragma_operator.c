#define CAT(a, b) a##b
#define OPT(x) CAT(_Pra, gma)(x)
OPT("GCC optimize(\"O0\")")
int @SYMBOL@(int a, int b)
{
    return a * 7 + b;
}
