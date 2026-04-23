#include <button.h>
#include <util/delay.h>
#include <avr/io.h>


void enableButton(int button){
    DDRC &= ~_BV(PC1+button);
    PORTC |= _BV(PC1+button);
}

void enableAllButtons(void){
    DDRC &= ~_BV(PC1);
    PORTC |= _BV(PC1);
    DDRC &= ~_BV(PC2);
    PORTC |= _BV(PC2);
    DDRC &= ~_BV(PC3);
    PORTC |= _BV(PC3);
}

int buttonPushed(int button){
    if (bit_is_clear(PINC, PC1+button)){
        return 1;
    } else{
        return 0;
    }
}

int buttonReleased(int button){
    return !buttonPushed(button);
}