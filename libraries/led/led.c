//#define __DELAY_BACKWARDS_COMPATIBLE__
#include <stdint.h>
#include <led.h>
#include <avr/io.h>
#include <util/delay.h> 
#include  "stdlib.h"
#include <time.h>
#include <stdio.h>


void enableLeds(uint8_t mask){
    DDRB = mask;
}

void enableLed(int led){
    uint8_t bitPositie = 0b00000010 << led;
    DDRB = bitPositie;
}

void enableAllLeds(void){
    DDRB = 0b00111100;
}

void lightUpLed(int led){ 
    uint8_t lightUp = 0b00000010 << led;
    DDRB = lightUp;
    lightUp = ~lightUp;
    PORTB = lightUp;
}

void lightUpLeds(uint8_t mask){
PORTB = mask;
}

void lightUpAllLeds(void){
PORTB = 0b00000000;
}

void lightDownLed(int led){
    uint8_t lightDown = 0b00111101 << led;
    lightDown = ~lightDown;
    PORTB = lightDown;
}

void lightDownLeds(uint8_t mask){
    PORTB = mask;
}

void lightDownAllLeds(void){
PORTB = 0b00111100;
}

void dimLed(int lednumber, int percentage, int duration){
    DDRB = 0b00111100;
    uint8_t mask =  0b00000010 << lednumber;
    mask = ~mask;
    for (int i = 0; i <= duration; i++){
        int time_on = percentage*100;
        int time_of = (100-percentage)*100;

        PORTB = mask;
        _delay_us(time_on);

         PORTB = 0b00111100;
         _delay_us(time_of);
    }};


    void dimLed2(int lednumber, int percentage, int duration){
        DDRB = 0b00111100;
        uint8_t mask =  0b00000010 << lednumber;
        mask = ~mask;
        for (int i = 0; i <= duration; i++){
            int time_on = percentage*10;
            int time_of = (100-percentage)*10;

            PORTB = mask;
            _delay_us(time_on);

                PORTB = 0b00111100;
            _delay_us(time_of);
        }};


void chaos(void){
    srand(time(NULL));
while (2) {
int led = 1 + (rand()% 4);
int period = 1 + (rand() % 100);
dimLed2(led,100,period);}}

void omDeBeurt(void){
    DDRB = 0b00111100;
    uint8_t mask = 0b00000100;
    for ( int i = 0; i < 10; i++){
        if (mask == 0b01000000){
            mask = 0b00000100;
        }
        mask = ~mask;
    PORTB = mask;
    _delay_ms(1000);
    mask = ~mask;
    mask = mask << 1;}
}

void EenLicht10x(){
    DDRB = 0b00111100;
    for (int i = 0; i <= 10 ; i++){
    PORTB = 0b00111000;
    _delay_ms(500);
    PORTB = 0b00111100;
    _delay_ms(500);}
}

void Custom10x(int led, int keer){
    DDRB = 0b00111100;
    uint8_t mask = 0b00000010;
    mask = mask << led;
    mask = ~mask;
    for (int i = 0; i < keer ; i++){
    PORTB = mask;
    _delay_ms(500);
    PORTB = 0b00111100;
    _delay_ms(500);}
}

void langerEnLanger(int led){
    DDRB = 0b00111100;
    uint8_t mask = 0b00000010;
    mask = mask << led;
    mask = ~mask;
    for (int i = 10; i <= 1000 ; i+=50){
        PORTB = mask;
        for(int a = 0; a <= i; a++){
        _delay_ms(1);}
        PORTB = 0b00111100;
        for(int a = 0; a <= i; a++){
        _delay_ms(1);}}
}

void ArrayLightUp(void){
    srand(time(NULL));
    int volgorde[10];
    for (int i = 0; i< 10; i++){
        volgorde[i] = 1 + (rand()% 4);
    }

    for(int t = 0; t < 10; t++){
        lightUpLed(volgorde[t]);
        _delay_ms(500);
    }
}