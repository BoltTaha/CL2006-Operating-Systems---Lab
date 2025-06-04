#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>


int main(int argc, char* argv[])
{
   char *path = argv[1];
   int fd = open(path, O_WRONLY | O_EXCL | O_CREAT);
   if (fd == -1)
   {
     printf("Error: File not Created\n");
     return 1;
   }
      return 0;
}


/*                  

Question What is the size of the file? Why is it this size?

Answer: The size of the file is 0 bytes because in this case the open() function was used to create the file without performing any write operation. Since no data was written the file exists but remains empty.

	














*/
