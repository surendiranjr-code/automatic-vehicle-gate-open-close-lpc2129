///led
void red_led(void);
void green_led(void);
void red_led(void)
{
	IODIR0|=1<<10;
    IOCLR0 = (1<<10);
    delay_ms(500);
    IOSET0 = (1<<10);
    delay_ms(500);
}

void green_led(void)
{
    IODIR0|=1<<11;
    IOCLR0 = (1<<11);
    delay_ms(500);
    IOSET0 = (1<<11);
    delay_ms(500);
}
