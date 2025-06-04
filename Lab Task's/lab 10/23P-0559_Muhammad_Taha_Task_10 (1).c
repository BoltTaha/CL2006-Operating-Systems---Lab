#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<sys/types.h>

#define BUFFER_SIZE 100

int main() 
{
   int pipe1[2], pipe2[2];  // Two pipes: One for sending, one for receiving
   char message[BUFFER_SIZE];

    // Create both pipes
   if(pipe(pipe1) == -1 || pipe(pipe2) == -1) 
   {
       perror("Pipe creation failed");
       return 1;
    }

    pid_t pid = fork();  // Create a child process

    if(pid < 0)
    {
        perror("Fork failed");
        return 1;
    }

    if(pid > 0) 
    {  
        // Parent process (P1)
        close(pipe1[0]);  // Close read end of pipe1 (P1 → P2)
        close(pipe2[1]);  // Close write end of pipe2 (P2 → P1)

      while(1) 
      {
           printf("P1: ");
           fgets(message,BUFFER_SIZE,stdin);  // Get input from user
            
           write(pipe1[1],message,strlen(message) + 1);  // Send message to P2

            if(strncmp(message,"exit",4) == 0)
            { break;}  // Stop if "exit" is entered

            read(pipe2[0],message,BUFFER_SIZE);  // Read response from P2
            printf("P2 Says: %s",message);  // Display P2's message
        }

        close(pipe1[1]);  
        close(pipe2[0]);  
    } 
    else
    {  
        // Child process (P2)
        close(pipe1[1]);  // Close write end of pipe1
        close(pipe2[0]);  // Close read end of pipe2

        while(1) 
        {
            read(pipe1[0],message,BUFFER_SIZE);  // Read message from P1
            printf("P1 Says: %s",message);  

            if(strncmp(message,"exit",4) == 0) 
            {break;}  // Stop if "exit" is received

            printf("P2: ");
            fgets(message,BUFFER_SIZE,stdin);  // Get input from user
            write(pipe2[1],message,strlen(message) + 1);  // Send response to P1
        }
        close(pipe1[0]);
        close(pipe2[1]);
    }

    return 0;
}

