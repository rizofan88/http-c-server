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

#define PATH "/var/tmp/dsocket"
#define TCP_PROTOCOL 6

void http_tcp_socket_connect();
void socket_unix_connect();
void http_tcp_fill_request_header(SHandle *handle, char *r);


int main(void)
{
    //http_tcp_socket_connect();
    //socket_unix_connect();
    
    SHandle *handle = http_tcp_handle_create();
    
    handle->type = SH_TYPE_WRITE;
    char *req = "GET / HTTP/1.1\r\n";

    http_tcp_request_header_fill(handle, req);

    int fd_s = http_tcp_socket_stream_create(handle);
    if(fd_s < 0)
    {
        err(EXIT_FAILURE, "Could get socket stream.\n");
    }

    http_tcp_socket_stream_destroy(handle);
    free(handle);
    
}


void http_tcp_socket_connect(void)
{

    struct sockaddr_in address; 
    memset(&address, 0, sizeof(address));

    int soc = socket(AF_INET, SOCK_STREAM, TCP_PROTOCOL);
    if(soc < 0) {
        err(EXIT_FAILURE, "socket");
    }

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    struct sockaddr_in me;
    me.sin_family = AF_INET;
    me.sin_port = htons(8050);
    me.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    bind(soc, (struct sockaddr *) &me, sizeof(me));

    if(connect(soc, (struct sockaddr *)&address, sizeof(address)) != 0)
    {
        err(EXIT_FAILURE, "connect");
    }
    printf("Connected\n");
    
    char buf[4096];
    size_t bytes = read(soc, buf, sizeof(buf));
    if(bytes <= 0)
    {
        err(EXIT_FAILURE, "read");
    }
    printf("%s", buf); 
    
    char *to_write = "Hello BRUV, you up or?\n";
    size_t len = strlen(to_write);
    printf("size of written should be: %zu\n", len);


    size_t n = write(soc, to_write, len);
    printf("size actually wrote is: %zu\n", n);

    close(soc);  

}

void socket_unix_connect(void) 
{
    
    struct sockaddr_un address;
    memset(&address, 0, sizeof(address));

    int dsocket = socket(AF_UNIX, SOCK_STREAM, 0);

    address.sun_family = AF_UNIX;
    strncpy(address.sun_path, PATH, sizeof(PATH) - 1);

    if(connect(dsocket, (struct sockaddr *)&address, sizeof(address)) != 0 )
    {
        err(EXIT_FAILURE, "connect");
    }
    
    // read message
    char buf[4096];
    size_t bytes = read(dsocket, buf, sizeof(buf));
    if(bytes <= 0)
    {
        err(EXIT_FAILURE, "read");
    }
    printf("%s", buf); 

    // write back
    char *to_write = "Hello BRUV, you up or what?\n";
    size_t len = strlen(to_write);
    printf("size of written should be: %zu\n", len);
    size_t n = write(dsocket, to_write, len);
    printf("size actually wrote is: %zu\n", n);

    close(dsocket);
}
