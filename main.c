//////main
#include<lpc21xx.h>
#include"lcdheader.h"
#include"buzzer.h"
#include"servomotor.h"
#include"led.h"
int main()
{
	unsigned int In=0;
	unsigned int Out=0;
	PINSEL0=0x0;
	IODIR0&=~(1<<14)|(1<<15);
	IODIR0|=(1<<10)|(1<<11)|(1<<12);

	LCD_INIT();
	servomotor();

	LCD_COMMAND(0X80);
	LCD_STR("VEHICLE GATE DETECTION SYSTEM USING LPC2129");
	delay_ms(3000);
	while(1)
	{
		if(((IOPIN0>>14)&1)==0)
		{
			if(In<6)
			{
				buzzer();
				gateopen();
				In++;

				LCD_INIT();
				LCD_COMMAND(0x80);
				LCD_STR("In:");
				LCD_DATA((In/10)+48);
				LCD_DATA((In%10)+48);

				LCD_COMMAND(0xC0);
				LCD_STR("Out:");
				LCD_DATA((Out/10)+48);
				LCD_DATA((Out%10)+48);

				LCD_COMMAND(0x94);
				LCD_STR("GATE STATUS=OPEN");
				green_led();

				delay_ms(5000);
				gateclose();
				LCD_COMMAND(0X94);
				LCD_STR("GATE STATUS=CLOSED");
				red_led();
 			}

			else
			{
				LCD_INIT();
				LCD_STR("NO SPACE AVAILABLE");
			}
		while(((IOPIN0>>14)&1)==0);
		}

		else if(((IOPIN0>>15)&1)==0)
		{
			buzzer();

			LCD_INIT();
			In--;
			Out++;

			LCD_COMMAND(0x80);
			LCD_STR("In:");
			LCD_DATA((In/10)+48);
			LCD_DATA((In%10)+48);

			LCD_COMMAND(0xC0);
			LCD_STR("Out:");
			LCD_DATA((Out/10)+48);
			LCD_DATA((Out%10)+48);

			gateopen();
			LCD_COMMAND(0x94);
			LCD_STR("GATE STATUS=OPEN");
			green_led();

			delay_ms(5000);

			gateclose();
			LCD_COMMAND(0X94);
			LCD_STR("GATE STATUS=CLOSE");
			red_led();
 		}
 		while(((IOPIN0>>15)&1)==0);
 	}
 }
