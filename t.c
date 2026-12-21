#include<fcntl.h>
#include<unistd.h>
#include<stdlib.h>

int main()
{
    char *buffer = malloc(sizeof(char) * 100); 
    read(0, buffer, 10);
write(1, "Hello\n", 6);
}