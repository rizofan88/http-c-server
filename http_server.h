typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef unsigned long uin64;
typedef char boolean;

#define REQ_LINE_MAX 8192
#define METHOD_MAX 10
#define TARGET_MAX 4096
#define VERSION_MAX 10

#define TRUE 1
#define FALSE 0
#define TCP_PROTOCOL 6
#define PATH "/var/tmp/dsocket"
#define CRLF "\r\n"
#define VERSION "HTTP/1.1"
#define SP " "
#define TOKEN_COUNT 7

typedef struct Methods {
    const char **tokens;
    size_t count;
} Methods;

typedef struct Arena {
    unsigned char *start;
    size_t size;
    size_t used;
} Arena;

typedef struct Request {
    char method[METHOD_MAX];
    char target[TARGET_MAX];
    char version[VERSION_MAX];
} Request; 

typedef struct Response {
    char *TODO;
} Response;

typedef struct StartLine {
   struct Request *req;
   struct Response *res; 
} StartLine;

typedef struct HttpMessage {
    struct StartLine *start_line;
    char *headers;
    char *body;
} HttpMessage; 


typedef enum {
    SH_TYPE_READ,
    SH_TYPE_WRITE,
} SHType;

typedef struct SHandle {
    unsigned int ip;
    unsigned int port;
    SHType type;
    int socket;
    int accepted;
    char *read_buf;
    char *write_buf;
    size_t read_buf_size;
    size_t write_buf_size;
} SHandle;

SHandle *http_tcp_handle_create(void);/*  create handle struct */
int http_tcp_socket_stream_create(SHandle *handle);/*  open tcp socket stream */
void http_tcp_socket_stream_destroy(SHandle *handle);/* close tcp socket stream */
void socket_unix_create(void);/* open unix socket */
Request *http_tcp_request_line_validate(char *r);
void http_tcp_response_status_line_fill(SHandle *handle, Request *req);
void http_tcp_request_line_fill(SHandle *handle, char *r);
Methods http_tcp_make_methods(void);
void *arena_alloc(Arena *arena, size_t size);
