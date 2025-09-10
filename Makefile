
.PHONY = all

all : ftpd_client ftpd_serv 

ftpd_serv : pack.o serv.o msg.h
			gcc serv.o pack.o  -o ftpd_serv

client.o : client.c 

serv.o :serv.c


ftpd_client: pack.o client.o msg.h
			gcc client.o pack.o  -o ftpd_client 

pack.o : pack.h pack.c 
			gcc -c pack.c  -o pack.o
