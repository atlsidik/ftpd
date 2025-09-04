#include "pack.h"
#include "msg.h"
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdlib.h>
#define init_hints(h) memset((h),0,(sizeof(struct addrinfo)));\
						(h)->ai_family=(AF_UNSPEC);\
						(h)->ai_flags=(AI_PASSIVE);\
						(h)->ai_socktype=(SOCK_STREAM)

void * get_in_addr(struct sockaddr* socka){
	if(socka->sa_family == AF_INET )
		return &(((struct sockaddr_in *) socka)->sin_addr);

	return &(((struct sockaddr_in6 *)socka) ->sin6_addr);
}

 
int main(int argc, char * argv[]){
	
	if(argc !=3){
		fprintf(stderr,"usage:\tclient <server_ip> <filename>");
		exit(1);
	}


	struct addrinfo hints,*res,*p;
	int rv, sockfd,write_fd;
	char recv_buf[MAXBUF], addr_str[INET6_ADDRSTRLEN];
	unsigned char ack_buf[ACK_SIZE];
	struct init_ack avail_info;
	struct client_header req_hdr;
	ssize_t n, len;

	init_hints(&hints);
		
	printf("after init hints\n");		if((rv=getaddrinfo(argv[1], PORT,&hints, &res)) ==-1){
			fprintf(stderr,"getaddrinfo() fail:%s\n",gai_strerror(rv));
			exit(1);
		}
		printf("done with getaddr\n");

		for(p=res; p!=NULL;p =p->ai_next){
			if((sockfd= socket(p->ai_family,p->ai_socktype,p->ai_protocol) ) ==-1){
				perror("client:\tsocket()");
				continue;
			}

			inet_ntop(p->ai_family,get_in_addr((struct sockaddr *)p->ai_addr),addr_str,sizeof (addr_str) ) ;

			printf("attempting to connect to %s\n...",addr_str);

			if(connect(sockfd, p->ai_addr, p->ai_addrlen) ==-1){
				perror("client: connect()");
				close(sockfd);
				continue;
			}
				
			break;
		}
		
			freeaddrinfo(res);
		if(p == NULL){
			fprintf(stderr,"client:\tCouldnt connect to server %s\n",addr_str);
			exit(1);
		}else
			printf("client:\tConnexted to server %s\n",addr_str);

		
		strncpy(req_hdr.file_name,argv[2],F_NAME_SIZE);

		if(send(sockfd,req_hdr.file_name,F_NAME_SIZE,0) <0){
			perror("client:\t file name send() fail");
			close(sockfd);
			exit(1);
		}
 
		if( (len= recv(sockfd,ack_buf, ACK_SIZE,0))<0){
			perror("client:\tack recv fail()");
			close(sockfd);
			exit(1);
		}

		unpack(ack_buf,"cL",&avail_info.found,&avail_info.packed_size);
		
		if(avail_info.found=='0'){
			fprintf(stderr,"client:\tFile not available on server\n");
			close(sockfd);
			exit(1);
		}

		if(creat(argv[2],F_MODE) <0){
			perror("client:\tcreat()");
			close(sockfd);
			exit(1);
		}
		
		if ((write_fd=open(argv[2],O_WRONLY) ) <0) {
			perror("client:\topen() failed");
			unlink(argv[2]);
			close(sockfd);
			exit(1);
		
		}
		
		while( (n=recv(sockfd, recv_buf, MAXBUF,0) ) >0){
			write(write_fd,recv_buf,n);
			memset(recv_buf,0, MAXBUF);
		}

		

}





