#include <stdio.h>
#include <err.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/un.h>
#include <netinet/in.h>
#include "http_server.h"
#include "stdl.h"

int main(void)
{
    // make start-line struct later
    // make str_split having a char optional delimiter instead of whitespace
    // make str_split have how many tokens to split in, or all
    // in which case it should go through all the string, count the delimiter occurences
    // and allocate that number of tokens
    SHandle *handle = http_tcp_handle_create();
    
    
    int fd_s = http_tcp_socket_stream_create(handle);
    if(fd_s < 0)
    {
        err(EXIT_FAILURE, "Could get socket stream.\n");
    }
    printf("Accepted %s\n", handle->read_buf);

    http_tcp_socket_stream_destroy(handle);
    //free(tokens);
    free(handle);
}


/* 
typedef struct Request {
    char method[METHOD_MAX];
    char target[TARGET_MAX];
    char version[VERSION_MAX];
} Request;  
*/
