///servomotor
void servomotor(void);
void gateopen(void);
void gateclose(void);

void servomotor(void)
{
	PINSEL1=1<<10;
	PWMMR0=300000-1;
	PWMMR5=15000;
	PWMMCR=0X02;
	PWMPCR=1<<13;
	PWMLER=(1<<0)|(1<<5);
	PWMTCR=0X09;
}
void gateopen(void)
{
	PWMMR5=30000;
	PWMLER=1<<5;
	delay_ms(5000);
}
void gateclose(void)
{
	PWMMR5=15000;
	PWMLER=1<<5;
	delay_ms(5000);
}
