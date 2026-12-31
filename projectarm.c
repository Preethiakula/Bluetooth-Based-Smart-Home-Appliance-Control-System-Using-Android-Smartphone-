#include <lpc21xx.h>
#include "header.h"

#define bulb (1<<17)
#define fan  (1<<18)
#define LED3 (1<<19)

#define sw1 ((IOPIN0>>14)&1)
#define sw2 ((IOPIN0>>15)&1)
#define sw3 ((IOPIN0>>16)&1)

unsigned char p=0,temp;

int main()
{
    unsigned int c=0,k=0;

    IODIR0=bulb|fan|LED3;
    IOSET0=bulb|fan|LED3;

    uart0_init(9600);

    while(1)
    {
        if(sw1==0)
        {
            while(sw1==0);
            p=!p;
        }

        // Bluetooth Mode
        if(p==0)
        {
            uart0_tx_string("Bluetooth mode\r\n");
            uart0_tx_string("Enter your option:\r\n");
            uart0_tx_string("1. Bulb ON\r\n");
            uart0_tx_string("2. Bulb OFF\r\n");
            uart0_tx_string("3. Fan ON\r\n");
            uart0_tx_string("4. Fan OFF\r\n");

            if(U0LSR&1)
            {
                temp=uart0_rx();
                uart0_tx(temp);

                switch(temp)
                {
                    case '1':
                        IOCLR0=bulb;
                        break;

                    case '2':
                        IOSET0=bulb;
                        break;

                    case '3':
                        IOCLR0=fan;
                        break;

                    case '4':
                        IOSET0=fan;
                        break;

                    default:
                        uart0_tx_string("Invalid option\r\n");
                }
            }
        }

        // Manual Mode
        if(p==1)
        {
            uart0_tx_string("Manual mode\r\n");

            // Bulb control using SW2
            if(sw2==0)
            {
                while(sw2==0);
                c++;

                if(c==1)
                    IOCLR0=bulb;

                if(c==2)
                {
                    IOSET0=bulb;
                    c=0;
                }
            }

            // Fan control using SW3
            if(sw3==0)
            {
                while(sw3==0);
                k++;

                if(k==1)
                    IOCLR0=fan;

                if(k==2)
                {
                    IOSET0=fan;
                    k=0;
                }
            }
        }
    }
}