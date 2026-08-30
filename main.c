#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
int main (int argc,char *argv[]) {
    char *buffer = malloc(argv[2]);
    if(buffer == NULL){
        write(1,"Something went wrong!\n",22);
        return 1;
    }
    if(argc != 3) {
        write(1,"Usage: <filename> <MAX_SIZE>\n",29);
        return 1;
    }
    int fd = open(argv[1],O_RDONLY);
    ssize_t n = read(fd, buffer,argv[2]);
    if( n > 0 ) {
        write(STDOUT_FILENO,buffer,n);
    }
    return 0;
}