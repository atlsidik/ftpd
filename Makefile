
.PHONY = all

all : ftpd_client ftpd_serv 

ftpd_serv : pack.o serv.c msg.h
			cc serv.c pack.o msg.h -o ftpd_serv




ftpd_client: pack.o client.c msg.h
				cc client.c pack.o msg.h -o ftpd_client 

pack.o : pack.h pack.c 
			cc -c pack.c  -o pack.o
