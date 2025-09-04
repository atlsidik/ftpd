#ifndef PCK_H
#define PCK_H

#include <stdio.h>
#include <ctype.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>


void packi16(unsigned char *buf,unsigned int i);
void packi32(unsigned char *buf, unsigned long int i);
void packi64(unsigned char *buf, unsigned long long int i);
int unpacki16(unsigned char *buf);
unsigned int unpacku16(unsigned char *buf);
long int unpacki32(unsigned char *buf);
unsigned long int unpacku32(unsigned char *buf); 
long long int unpacki64(unsigned char *buf);
unsigned long long int unpacku64(unsigned char *buf);
unsigned int pack(unsigned char *buf, char *fmt,...);
void unpack(unsigned char * buf, char * fmt, ...);
uint64_t pack754(long double f, unsigned bits , unsigned expbits);
long double unpack754(uint64_t i, unsigned bits, unsigned expbits);


#define pack754_32(f) (pack754((f),32,8))
#define pack754_64(f) (pack754((f),64,11))
#define pack754_16(f) (pack754((f) ,16, 5))

#define unpack754_32(i) (unpack754((i),32,8))
#define unpack754_64(i) (unpack754((i),64,11))
#define unpack754_16(i) (unpack754((i) , 16, 5))
#endif
