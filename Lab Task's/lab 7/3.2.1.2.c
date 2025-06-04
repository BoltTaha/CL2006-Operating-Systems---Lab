
#include<stdio.h>
#include<unistd.h>

int main()

{
    int p;
     p = fork();
   if(p == 0)
{
    int q = fork();
   
    
}
   int r =  fork();


   sleep(60);
   return 0;
}
