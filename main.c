#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
//Error handle
bool error_handle(int fd,char *buffer) {
    return (fd != 3 || buffer == NULL);
}
int main (int argc,char *argv[]) {
    if(argc < 3) {
        write(1,"Usage: <file 1> <file 2> ...\n",27);
        return 1;
    }
    int i = 1;
    while(i < argc) {
        int fd = open(argv[i],O_RDONLY);
        char *buffer = malloc(1024);
        int n;
        if (!error_handle(fd,buffer)) {
            while ( (n = read(fd,buffer,1024)) ) {
                write(1,buffer,n);
            }
        }
        else {
            write(1,"Sorry,we can't open this file\n",30);
            close(fd);
            
        }
        i++;
        close(fd);
        free(buffer);
    }
    return 0;
}