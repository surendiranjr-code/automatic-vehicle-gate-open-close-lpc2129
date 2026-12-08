//buzzer
void buzzer (void);
void buzzer(void)
{
	IODIR0|=1<<17;
	IOCLR0=1<<17;
	delay_millisecond(200);
	IOSET0=1<<17;
}
