#include <stdlib.h>
#include <stdio.h>

typedef int (*const closure)(int);

closure make_adder(int x) {
  static int ** allocated = NULL;
  static int last = 0;

  if (allocated == NULL) {
    allocated = calloc(32, sizeof(void *));
  }

  int *const arg = calloc(1, sizeof(x));
  allocated[last++] = arg;

  *arg = x;

  printf("%x\n", arg);

  int adder(int x, int y)
  {
    printf("In allocated[0] %d\n", *allocated[0]);

    return x + y;
  }

  int _foo(int y) {
    printf("%x\n", arg);

    int local = *arg;

    return adder(local, y);
  };

  return _foo;
}

int main()
{
  closure add_5 = make_adder(5);
  closure add_8 = make_adder(8);

  printf("add_5(10) = %d\n", add_5(10));
  printf("add_5(11) = %d\n", add_5(11));

  printf("add_8(10) = %d\n", add_8(10));

}
