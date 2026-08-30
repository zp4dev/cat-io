#include <stdlib.h>

int main (int argc,char *args[]) {
    if(argc != 3) {
        write(1,"Usage: <filename> <MAX_SIZE>\n",29);
        return 1;
    }
    return 0;
}