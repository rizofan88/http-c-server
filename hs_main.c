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

/* OVERVIEW */
/*
 * hs_main.c has all the function definitions for both client and server
 * to listen on a server compile server.c with hs_main.c and s_string.c
 * to connect to that open server compile client.c with hs_main.c and s_string.c
 *
 * Now server will not respond with anything if not correct request (at least
 * method, path and version)
 * It should also check the method with available tokens, path is a separate thing
 * and http version should also do some checking
 *
 * it should check that header ends with CRLF and you should make so error responses
 * for bad requests instead of just exiting with error.
 *
 * The info page says you should parse after that headers in a hash table 
 *
 * So next is error response instead of error, just a general bad request,
 * then add header to request
 *
 * IMPORTANT: change header to request_line and status_line because header is something
 * else!!! 
 *
 * Make validate request pass a Response struct so header fill (status fill) can just use the struct
 * to fille the write_buf
 *
*/


void socket_unix_create(void);
int http_tcp_socket_stream_create(SHandle *handle);

/* port uint16 */
/* addr uint32 */

SHandle *http_tcp_handle_create(void)
{
    SHandle *handle;
    char *buf = malloc(4096 * sizeof(*buf));
    memset(buf, 0, 4096);

    char *write_buf = malloc(4096 * sizeof(*write_buf));
    memset(write_buf, 0, 4096);

    handle = malloc(sizeof(*handle));
    if(handle == NULL)
    {
        err(EXIT_FAILURE, "Could not allocate handle");
    }
    memset(handle, 0, sizeof(*handle));
    handle->ip = htonl(INADDR_LOOPBACK);
    handle->port = htons(8080);
    handle->type = SH_TYPE_READ;
    handle->socket = 0;
    handle->accepted = 0;
    handle->read_buf = buf;
    handle->write_buf = write_buf;
    handle->read_buf_size = 4096;
    handle->write_buf_size = 4096;

    return handle;
}

void http_tcp_socket_stream_destroy(SHandle *handle)
{
    if(handle->type == SH_TYPE_READ)
    {
        close(handle->socket);
        close(handle->accepted);
    }
    if(handle->type == SH_TYPE_WRITE)
    {
        close(handle->socket);
    }

}


int http_tcp_socket_stream_create(SHandle *handle)
{
    struct sockaddr_in address; 
    memset(&address, 0, sizeof(address));

    int soc = socket(AF_INET, SOCK_STREAM, TCP_PROTOCOL);
    if(soc < 0) {
        err(EXIT_FAILURE, "socket");
    }
    handle->socket = soc;
    
    address.sin_family = AF_INET;
    address.sin_port = handle->port;
    address.sin_addr.s_addr = handle->ip;
    
    if(handle->type == SH_TYPE_READ)
    {
        if( bind(soc, (struct sockaddr *)&address, sizeof(address)) != 0)
        {
            err(EXIT_FAILURE, "bind");
        }
        
        if(listen(soc, 20) < 0) 
        {
            err(EXIT_FAILURE, "listen");
        }
        
        struct sockaddr_in peer;
        socklen_t len;
        int cfd = accept(soc, (struct sockaddr *)&peer, &len);
        handle->accepted = cfd; // later we destroy

        ssize_t n = read(cfd, handle->read_buf, handle->read_buf_size);
        if(n == -1)
        {
            err(EXIT_FAILURE, "read");
        } 
        printf("Read %zu bytes from client.\n", n); 

        Request *req = http_tcp_request_line_validate(handle->read_buf);
        if(req)
        {
            http_tcp_response_status_line_fill(handle, req);
            write(cfd, handle->write_buf, handle->write_buf_size); 
        }

    }
    else
    {
        /* identity for myself */
        struct sockaddr_in me;
        me.sin_family = AF_INET;
        me.sin_port = htons(8050);
        me.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        bind(soc, (struct sockaddr *) &me, sizeof(me));

        /* establish connection */
        if(connect(soc, (struct sockaddr *)&address, sizeof(address)) != 0)
        {
            err(EXIT_FAILURE, "connect");
        }
        printf("Connected\n");
        
        
        size_t n = write(soc, handle->write_buf, handle->write_buf_size);
        printf("size actually wrote is: %zu\n", n);
        
        size_t bytes = read(soc, handle->read_buf, handle->read_buf_size);
        if(bytes <= 0)
        {
            err(EXIT_FAILURE, "read");
        }
        printf("%s", handle->read_buf); 

        close(soc);  

    }
    
}

Request *http_tcp_request_line_validate(char *r)
{
    if(r == NULL)
    {
        printf("No request to validate.\n");
        return NULL;
    }

    /* allocate request struct  */
    Request *req = malloc(sizeof(req));
    memset(req, 0, sizeof(*req));

    /* get token count */
    size_t n_tokens = s_get_word_count_by_delimiter(r, ' ');
    if(n_tokens < 3)
    {
        printf("Header is missing information.\n");
        return NULL;
    }

    /* get valid methods */
    Methods methods = http_tcp_make_methods(void);
    
    StringView sv = s_sv(r);

    size_t word_count = 0;
    size_t i;
    boolean valid_request = TRUE;
    boolean valid_token = FALSE;
    booloean valid_path = FALSE;
    booloean valid_version = FALSE;
    
    /* while there are still words to check */
    while(sv->count > 0 && valid_request)
    {
        StringView word = s_sv_split_by_delimiter(&sv, ' ');

        /* we will make a switch depending on what we expect of each token */
        switch(word_count)
        {
            /* if `word_count = 0` then we're validating a method */
            case 0:
                for(i = 0; i < methods.count; i++)
                {
                    StringView m = s_sv(methods.tokens[i]);

                    if(s_sv_cmp(&word, &m))
                    {
                        valid_token = TRUE;
                    }

                }
                if(!valid_token) valid_request = FALSE;
                break; 
            /* otherwise we check that path is at least one character and doesn't contain spaces */
            case 1:
                if(sv->count > 1 && !s_sv_contains(&word,' '))
                {
                    valid_path = TRUE;
                }
                if(!valid_path) valid_request = FALSE;
                break;
            case 2:
                /* we are only accepting 1.1 version, else reject  */
                StringView version = s_sv(VERSION);

                s_sv_cmp(&word, &version)? valid_protocol = TRUE : valid_protocol == FALSE;
        }
    }


    /* get sections of header */
    char (*tokens)[100] = s_split(r, ' ');

    /* validate that request ends with CRLF */
    boolean ends = s_ends_with(r, CRLF);
    if(!ends)
    {
        printf("Invalid request-line\n");
        free(tokens);
        free(req);
        return NULL;
    } 
    
    /* if we get here then request is valid, parse request and return response? */
    /* copy each part of the request-line to get request info */
    printf("\nRequest Validated.\n");
    size_t len_get = s_strlen(tokens[0]);
    s_strcopy(req->method, tokens[0], len_get);
    len_get = s_strlen(tokens[1]);
    s_strcopy(req->target, tokens[1], len_get);
    len_get = s_strlen(tokens[2]);
    s_strcopy(req->version, tokens[2], len_get); 

    printf("Method token is : %s\n", req->method);
    printf("Target token is : %s\n", req->target);
    printf("Version token is : %s\n", req->version);
    
    free(tokens);
    free(req);
    return req;
}

void http_tcp_response_status_line_fill(SHandle *handle, Request *req)
{
    if(req)
    {
        char *res = "HTTP/1.1 200 OK";
        size_t len = s_strlen(res);
        s_strcopy(handle->write_buf, res, len);
        handle->write_buf_size = len;
    }

}

void http_tcp_request_line_fill(SHandle *handle, char *r)
{
    size_t len = strlen(r);
    s_strcopy(handle->write_buf, r, len); 
    handle->write_buf_size = len;
    printf("size of written should be: %zu\n", len);
}

void socket_unix_create(void) 
{

    int server_socket = socket(AF_UNIX, SOCK_STREAM, 0);
    if(server_socket < 0) {
        err(EXIT_FAILURE, "socket");
    }

    unlink(PATH);
    struct sockaddr_un addr;
    
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, PATH, sizeof(addr.sun_path) - 1); /* don't copy null terminator  */

    
    if(bind( server_socket, (struct sockaddr *) &addr, sizeof(addr)) == -1) 
    {
        err(EXIT_FAILURE, "bind");
    }
    if(listen(server_socket, 0) != 0)
    {
        err(EXIT_FAILURE, "listen");
    }
    
    int cfd = accept(server_socket, NULL, NULL);
    if(cfd == -1) {
        err(EXIT_FAILURE, "accept");
    }

    // write message first
    write(cfd, "Welcome connector!\n", 20);

    // then read request
    char buf[4096];
    size_t bytes = read(cfd, buf, sizeof(buf));
    if(bytes <= 0)
    {
        err(EXIT_FAILURE, "read");
    }

    printf("Bytes read from client: %zu\n", bytes);

    close(server_socket);
    close(cfd);

}

Methods http_tcp_make_methods(void)
{
    Methods meth;
    
    const char *methods[] = {
        "GET",
        "HEAD",
        "POST",
        "PUT",
        "DELETE",
        "CONNECT",
        "OPTIONS",
        "TRACE"
    };

    meth.tokens = methods;
    meth.count = sizeof(*methods) / sizeof(*methods[0]);
}

void *arena_alloc(Arena *arena, size_t size)
{
    void *ptr;

    if(arena->used > arena->size + size)
    {
        printf("No more arena.\n");
        return NULL;
    }
    
    ptr = arena->start + size;
    arena->used += size;

    return ptr;
}
