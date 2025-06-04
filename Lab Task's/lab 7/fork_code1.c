#include <unistd.h>
#include <stdio.h>

int main()
{
int p;
p = fork();
printf("Job Done\n");
printf("Value of P is %d\n", p);
}
