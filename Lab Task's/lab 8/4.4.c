#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
int main(int argc, char* argv[])
{
   if (argc != 2)
  {
   printf("Error: Run like this: ");
   printf("%6s name-of-existing-file\n", argv[0]);
   return 1;
}
char *path = argv[1];
int fd = open(path, O_RDONLY);
if (fd == -1)
 {
   printf("File does not exist\n");
   return 1;
  }
char buffer[200];
   read(fd, buffer, sizeof(buffer)-1);
   printf("Contents of File are:\n");
   printf("%s\n", buffer);
   close(fd);
   return 0;
}


/*
This program reads a file and shows its content on the screen First it checks if the user has given a filename when running the program. If not it shows a message telling them how to use it correctly. Then it tries to open the file in read-only mode. If the file doesn’t exist it shows an error and stops. If the file is found the program creates space (a buffer) to store the file's content. It then reads the file’s data into this buffer and displays it on the screen the program closes the file to free up memory.






*/
