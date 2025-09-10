#include "pack.h"
#include "msg.h"
#include <errno.h>
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/wait.h>
  

#define SERV_BASE "/Users/sidikabass/Downloads/"
#define PORT "21"
#define BACKLOG 10

void sigchld_handler(int s){
	(void) s;
	int saved_errno = errno;

	while(waitpid(-1,NULL, WNOHANG)>0);

	errno = saved_errno;
}

void * get_in_addr(struct sockaddr *socka){
	if(socka ->sa_family ==AF_INET)
		return &(((struct sockaddr_in *)socka)->sin_addr);
	
	return &(((struct sockaddr_in6*)socka)->sin6_addr);
}

void init_hints(struct addrinfo * h){
	memset(h,0,sizeof (struct addrinfo));
	h->ai_family=AF_UNSPEC;
	h->ai_flags=AI_PASSIVE;
	h->ai_socktype=SOCK_STREAM;

}
void sigalrm_handler(){}


int main(void){
	
	ssize_t n,len;
	int i,rv, sockfd, con_fd;
	struct addrinfo *res,*p,hints;
	socklen_t sin_size;
	struct sigaction sig_c,sig_a;
	int yes =1;
	struct serv_header rec_header;
	struct init_ack reply;
	

	init_hints(&hints);

	if((rv= getaddrinfo(NULL, PORT, &hints,&res) )!=0){
		fprintf(stderr, "getaddrinfo failed: %s\n",gai_strerror(rv));
		return 1;
	}
		
//	char *s = "herc.png";
	//	printf("%s%s",SERV_BASE,s);

	for( p =res ;p!=NULL; p= p->ai_next){
		if((sockfd= socket(p->ai_family, p->ai_socktype , p->ai_protocol)) ==-1){
			perror("server:\tsocket()fail:");
			continue;
		}

		if(setsockopt(sockfd, SOL_SOCKET,SO_REUSEADDR, &yes,sizeof(int)) ==-1){
			perror("server : setsockopt:");
			close(sockfd);
			exit(1);
		}
		
		if( bind(sockfd,p->ai_addr, p->ai_addrlen) ==-1){
			close(sockfd);
			perror("server : bind():");
			continue;
		}
		break;
	}
		
	freeaddrinfo(res);
	if(p==NULL){
		fprintf(stderr,"could not bind to socket\n");
		 exit(1);
	}

	if(listen(sockfd, BACKLOG) == -1){
		perror("server :lisen()");
		close(sockfd);
		exit(1);
	}

	sig_c.sa_handler = sigchld_handler;
	sigemptyset(&sig_c.sa_mask); 
	sig_c.sa_flags = SA_RESTART;

	if(sigaction(SIGCHLD, &sig_c, NULL) ==-1){
		perror("server\tsigaction failed");
		close(sockfd);
		exit(1);
	}
	


	while(1){
	struct sockaddr_storage	them;
		sin_size = sizeof them;
		fprintf(stdout,"waiting for incoming connections...\n");
		con_fd =accept(sockfd, (struct sockaddr *)&them,&sin_size);

		if(con_fd ==-1){
			perror("server:\taccept");
			continue;
		}
	    char addr_str[INET6_ADDRSTRLEN],abs_f_name[100];
		inet_ntop(them.ss_family, get_in_addr((struct sockaddr *)&them),addr_str,sizeof (addr_str) );


		printf("server : connected to client %s\n",addr_str);

		if(!fork()){
			close(sockfd);
			struct client_header req_name;
			struct init_ack resp;
			char read_buf[MAXBUF];
			unsigned char resp_buf[sizeof (struct init_ack)];
			
			if((len=recv(con_fd,req_name.file_name,F_NAME_SIZE-1,0)) ==-1){
					perror("server:\tcouldnt get filname");
					close(con_fd);
					exit(1);
					}

			req_name.file_name[len]='\0';
			
			snprintf(abs_f_name,sizeof(abs_f_name),"%s%s",SERV_BASE,req_name.file_name);
				

			int req_fd;

			if((req_fd=open(abs_f_name,SERV_MODE))<0){
				perror("server: open()");
				resp.found='0';
				resp.packed_size=0;
				pack(resp_buf,"cL",resp.found,resp.packed_size);

				send(con_fd,resp_buf,ACK_SIZE,0);
				close(con_fd);
				exit(1);

			}
		struct stat req_stat;
		stat(abs_f_name,&req_stat);
			
		resp.packed_size = req_stat.st_size;
		resp.found='1';
		pack(resp_buf,"cL",resp.found,resp.packed_size);
		
		if( (n=send(con_fd,resp_buf,ACK_SIZE,0) ) <0){
			perror("initial ack failed");
			close(req_fd);
			close(con_fd);
			exit(1);
		}

	ssize_t tot_sent =0;	
		while((n=read(req_fd, read_buf, MAXBUF) ) >0){
			printf("read =%1zd\t\t",n);
			if( (len=send(con_fd,read_buf, n,0)) <0){
				printf("sent = %1zd\n",len);
				perror("server:send()");
					close(req_fd);
					close(con_fd);
					exit(1);
			}
				tot_sent += len; 
				printf("sent = %1zd\t\t tot=%1zd\n",len,tot_sent);
			if(len!=n){
				printf("rest\n");
				ssize_t rest = n-len,j=0;
				while(rest>0){
				
					j=send(con_fd,read_buf+len+j,rest,0);
					if(j<0)
						exit(1);
					rest-=j;
				}
			}
		//	memset(read_buf,0,MAXBUF);

		}

		sleep(15);
			
		close(req_fd);
		close(con_fd);
		//	strncat(abs_f_name,req_name.file_name,(sizeof(abs_f_name)-strlen(abs_f_name)));
		
		printf("done : sent %1zd to %s\n",tot_sent,addr_str);
		exit(0);

		}

		close(con_fd);

	}


}
