#include "stdint.h"
#include "stdbool.h"
#include <stdio.h>

#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "inc/hw_gpio.h"
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "lcd.h"
#include "lib.h"

int second, minute, hour;
char buf[9], flag[3];


void clock_reset () {
    LCD_GoTo(2, 0);
    sprintf(buf, "%02d:%02d:%02d", hour, minute, second);
    LCD_Print(buf, 2, 1);
}

void clock_set(uint8_t  _hour, uint8_t  _minute, uint8_t  _second) {
    hour = _hour;
    minute = _minute;
    second = _second;
}

void timer_isr () {
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    second++;
    if (second == 60) {
        second = 0;
        minute++;
        if (minute == 60) {
            minute = 0;
            hour++;
            if (hour == 24) {
                hour = 0;
                minute = 0;
                second = 0;
            }
        }
    }
    sprintf(buf, "%02d:%02d:%02d", hour, minute, second);
    LCD_Print(buf, 2, 1);
}

void portf_isr () {
    GPIOIntClear(GPIO_PORTF_BASE, GPIO_FALLING_EDGE);
}

void main() {
    SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_OSC_MAIN);

    IntMasterEnable();
    IntEnable(INT_TIMER0A);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet());

    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntRegister(TIMER0_BASE, TIMER_A, timer_isr);
    TimerEnable(TIMER0_BASE, TIMER_A);

    second = 0; minute = 0; hour = 0;

    LCD_Init();
    clock_start();
    clock_reset();

    delay_ms(6000);
    clock_set(0, 0, 57);
    delay_ms(6000);
    clock_set(1, 59, 57);
    delay_ms(6000);
    clock_set(23, 59, 57);

    while (1) {}
}
