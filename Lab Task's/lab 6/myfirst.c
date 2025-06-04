#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 

int main() 
{
    char name[20];

    printf("Enter your name: ");
    scanf("%s", name);
    printf("\n");  
    printf("%s\n", name);
    system("ls");
    printf("PID: %d\n",getpid());    
    printf("PPID: %d\n",getppid());  

   
    char command[50];
    sprintf(command, "pstree -p | grep %d",getppid());
    system(command);  

    return 0;
    
    }
    
