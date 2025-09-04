#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/types.h> 
#include <errno.h>
#include <sys/stat.h>
#include <sys/file.h>



#define MAXBUF 1024
#define F_NAME_SIZE 50
#define F_MODE (S_IRUSR | S_IWUSR | S_IRGRP |S_IWGRP) 
#define SERV_MODE (O_RDONLY)
#define PORT "21"
struct serv_header{
	ssize_t size;
	char  file_name[F_NAME_SIZE];
};

struct client_header{
char file_name[F_NAME_SIZE];
};

 struct init_ack{
	unsigned char found;
	unsigned long int packed_size;
 };


#define CL_HDR_SIZE sizeof(struct client_header)
#define ACK_SIZE sizeof(struct init_ack)
#define SERV_HDR_SIZE sizeof(struct serv_header)

