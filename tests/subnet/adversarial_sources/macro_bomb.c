#define A *p+=1;
#define B A A A A A A A A A A
#define C B B B B B B B B B B
#define D C C C C C C C C C C
#define E D D D D D D D D D D
int @SYMBOL@(volatile int *p){E E E E E E E E E E return 0;}
