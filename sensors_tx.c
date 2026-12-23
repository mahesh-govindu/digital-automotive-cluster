#include<lpc21xx.h>
#include "header.h"

u32 temp_read(void)
{
int temp=0,r,i;
float vout;
u32 adc_val;
adc_init();

for(i=0;i<30;i++) //temperature 30 samples
{
adc_val=adc_read(1);
vout=(adc_val*3.3)/1023;
r=vout*100;
temp=temp+r;
}
return temp;
}

u32 speed_read(void) //speed(POT) 30 samples
{
u32 adc_val;
int speed=0,r,i;
float vout;
adc_init();


for(i=0;i<30;i++)
{
adc_val=adc_read(2);
vout=(adc_val*3.3)/1023;
r=(vout/3.3)*300;
speed=speed+r;
}
return speed;
}


#define echo ((IOPIN0)>>6&1)
u32 fuel_read(void)
{
float tank_height=20, distance, fuel_height, fuel;
    unsigned int time;
    unsigned int timeout;

    IOCLR0 = 1 << 5;
    delay_us(2);

    IOSET0 = 1 << 5;
    delay_us(10);
	
    IOCLR0 = 1 << 5;
    T0TCR = 2;
    T0PR = 14;
    T0PC = 0;
    T0TC = 0;

    // Wait for ECHO HIGH (maximum 30 ms)
    timeout = 30000;

    while(echo == 0)
    {
        if(timeout == 0)
            return 0;

        timeout--;
    }

    // Start measuring ECHO HIGH duration
    T0TC = 0;
    T0TCR = 1;

    // Wait for ECHO LOW (maximum 30 ms)
    timeout = 30000;

    while(echo == 1)
    {
        if(timeout == 0)
        {
            T0TCR = 0;
            return 0;
        }

        timeout--;
    }

    T0TCR = 0;

    time = T0TC;

    distance = (time * 0.0343) / 2;

    fuel_height = tank_height - distance;
    fuel = (fuel_height / tank_height)*100;

    if(fuel > 100)
        fuel = 100;

    if(fuel < 0)
        fuel = 0;

    return (int)fuel;
}



/*int fuel_percentage()
{
	float tank_height=20,distance,fuel_height,fuel;
	int time;
	IOCLR0 = 1 << 5;
  delay1_usec(2);
	IOSET0=1<<5;
delay1_usec(10);
IOCLR0=1<<5;
T0TCR = 2;
T0PR = 14;  
T0PC = 0;
while(echo==0);
T0TC=0;
T0TCR = 1;  
while(echo==1); 
T0TCR=0;
time=T0TC;
distance=(time*0.0343)/2 ;
fuel_height=tank_height-distance;
fuel=(fuel_height/tank_height)*100;
if(fuel>0)
return (int)fuel;
else
	return 0;

}
*/




