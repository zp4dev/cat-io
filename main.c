#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
int main (int argc,char *argv[]) {
    if(argc != 3) {
        write(1,"Usage: <filename> <MAX_SIZE>\n",29);
        return 1;
    }
    int fd = open(argv[1],O_RDONLY);
    char *buffer = malloc(atoi(argv[2]));
    if(buffer == NULL || fd != 3){
        write(1,"Something went wrong!\n",22);
        free(buffer);
        close(fd);
        return 1;
    }
    ssize_t n = read(fd, buffer,atoi(argv[2]));
    if( n > 0 ) {
        write(STDOUT_FILENO,buffer,n);
    }
    close(fd);
    free(buffer);
    return 0;
}