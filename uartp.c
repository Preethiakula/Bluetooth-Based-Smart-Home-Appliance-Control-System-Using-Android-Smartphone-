#include<lpc21xx.h>
#include"headerp.h"
void uart0_init(unsigned int baud){
unsigned int pclk,r=0;
if(VPBDIV==0)
pclk=15000000;
else if(VPBDIV==1)
pclk=60000000;
else if(VPBDIV==2)
pclk=30000000;
r=pclk/(16*baud);
PINSEL0|=0x05;
U0LCR=0x83;
U0DLL=(r&0xff);
U0DLM=((r>>8)&0xff);
U0LCR=0x03;
}
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data){
U0THR=data;
while(THRE==0);
}
#define RDR (U0LSR&1)
unsigned char uart0_rx(){
while(RDR==0);
return U0RBR;
}
void uart0_tx_string(char *ptr){
	while(*ptr!=0){
		uart0_tx(*ptr);
		ptr++;
	}
}
void uart0_tx_integer(int num){
	int a[10],i=0;
	if(num==0){
		uart0_tx('0');
	}
	if(num<0){
		uart0_tx('-');
		num=-num;
	}
	while(num>0){
		a[i]=num%10+48;
		num=num/10;
		i++;
	}
	for(i=i-1;i>=0;i--)
	uart0_tx(a[i]);
}
void uart0_rx_string(signed char *p,signed int size)
{
char ch;
int i;
for(i=0;i<size-1;i++)
{
ch=uart0_rx();
	uart0_tx(ch);
	if(ch=='\r')
		break;
	p[i]=ch;
}
p[i]='\0';
}
void  uart0_tx_float(float f){
	int i;
	if(f==0){
		uart0_tx_string("0.0");
		return;
	}
	if(f<0){
		f=-f;
		uart0_tx('-');
	}
	i=f;
	uart0_tx_integer(i);
	uart0_tx('.');
	i=(f-i)*1000000;
	uart0_tx_integer(i);
}

