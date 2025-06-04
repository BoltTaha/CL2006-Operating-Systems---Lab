#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
char* get_timeStamp()
{
time_t now = time(NULL);
return asctime(localtime(&now));
}
int main(int argc, char* argv[])
{
char *filename = argv[1];
char *timeStamp = get_timeStamp();
int fd = open(filename, O_WRONLY | O_APPEND | O_CREAT, 0666);
size_t length = strlen(timeStamp);
write(fd, timeStamp, length);
close(fd);
return 0;
}

/*
Q1 What is 0666 that is specified in the open() call? What does it mean?
Answer: 
The number 0666 is used to set permissions for a new file in Linux. It is written in a special format called octal notation. The first digit (0) simply means that it is an octal number. The next three digits 666 decide who can read or write the file. Each 6 gives read and write access but not execution permission. The first 6 applies to the file's owner, the second 6 applies to the owner's group, and the third 6 applies to all other users. This means that anyone can read and write the fisle but no one can run it like a program.

Q2 What is O_APPEND doing in the same call? Run the program again and check it’s
output.
Answer:
The O_APPEND option ensures concatenation when writing to a file meaning that new data is always added at the end instead of replacing existing content. This allows multiple pieces of data to be stored one after another in the same file Every time the program runs a new timestamp is concatenated to the previous entries instead of overwriting them Without O_APPEND the new timestamp would replace the old one and only the latest entry would remain.

Q3 Modify the following line in the code and then compile and run the program and check it’s
output. What has happened?
From:
size_t length = strlen(timeStamp);
To:
size_t length = strlen(timeStamp)-5;
Answer:
When we modify this command size_t length = strlen(timeStamp); to this size_t length = strlen(timeStamp) - 5; It reduces the number of characters written to the file by 5 characters. the timeStamp string contains a full date and time often ending with a newline (\n) By subtracting 5 from the length the last five characters are cut off, so part of the timestamp does not get written. If the original timestamp was Wed Mar 13 12:45:30 2025\n, it now become Wed Mar 13 12:45:30 2. This happens because write() only writes the exact number of characters specified and does not automatically add missing characters.



*/
