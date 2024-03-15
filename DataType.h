#ifndef	__DATATYPE_H
#define	__DATATYPE_H

#include <fcntl.h>
#include <pthread.h>

#define TRUE		1
#define FALSE		0
#define	STATUS_ERR	1
#define	STATUS_OK	0
	
typedef	unsigned char	U8;
typedef	unsigned char	INT8U;
typedef unsigned short	U16,INT16U;
typedef unsigned int	U32,INT32U;
typedef	signed char		S8,INT8S;
typedef signed short	S16,INT16S;
typedef signed int		S32,INT32S;
typedef unsigned char	Bool;
typedef unsigned char	uint8;
typedef signed   char 	int8;
typedef unsigned short	uint16;
typedef signed   short	int16;
typedef unsigned long   uint32;
typedef signed   long   int32;
typedef unsigned long   DWORD;
typedef int             BOOL;
typedef unsigned char   BYTE;
typedef unsigned char   BCD;
typedef unsigned short  WORD;
typedef float           FLOAT;

#define EXTERN	extern
#define HANDLE	int

#ifndef IN
#define IN
#define OUT
#endif

typedef struct{
	INT8U cer;
	INT8U year;
	U8 month;
	U8 day;
	U8 hour;
	U8 min;
	U8 sec;
}TIME_STRUC;

typedef union
{
	INT8U	CharBuff[2];
	INT16U	IntBuff;
}TYPE_CHAR_INT ;

typedef union 
{
	INT8U	CharBuff[4];
	INT16U	IntBuff[2];
	INT32U	LongBuff;
}TYPE_CHAR_LONG;

typedef struct
{
	unsigned char LE;
	unsigned char DATA[240];

	unsigned char SW1;
	unsigned char SW2;
}ISO7816_ADPU_RESPONSE;

#endif

