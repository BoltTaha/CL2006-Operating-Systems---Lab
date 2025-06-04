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
   printf("%6s name-of-new-file\n", argv[0]);
   return 1;
   }
   char *path = argv[1];
   int i = 0;
   while(i<2)
   {
    int fd = open(path, O_WRONLY | O_CREAT);
    printf("Created! Descriptor is %d\n", fd);
    close(fd);
    i++;
    }
    return 0;
}


/*
When the program run without changing anything the output will be:

Created! Descriptor is 3  
Created! Descriptor is 3  

This happens because the program is opening the same file twice inside a loop. The first time open() is called the system assigns it file descriptor 3 (since 0, 1, and 2 are already reserved for standard input, output, and error). After the file is opened it is immediately closed using close(fd);. Since the file descriptor is now free the next time open() runs the system reuses the same number (3). Thats why we see the same output twice.


if we comment out close(fd); and run program again the output will be

Created! Descriptor is 3  
Created! Descriptor is 4  


The first time open() runs the system assigns file descriptor 3 to the file This time we did not close the file descriptor 3 is still in use. When open() is called again in the second loop iteration, the system does not reuse 3 because it is still occupied. Instead it assigns the next available file descriptor (4) to the new file opening. This is why the second output is 4 instead of 3.


Closing the files is very important beacuse each process can have up to 1024 open files at a time. if we never close file descriptors the program might run out of them and wont be able to open more files.


*/
