#include <util/delay.h>
#include <avr/io.h>
#include <led.h>
#include <string.h>
#include <stdlib.h>

char getRandChar(void);
void showMorse(char);

int main(){
 enableAllLeds();
 lightUpAllLeds();

 //aftel
 _delay_ms(1000);
 lightDownLeds(0b00000110);
 _delay_ms(1000);
 lightDownLeds(0b00001110);
 _delay_ms(1000);
 lightDownLeds(0b00011110);
 _delay_ms(1000);
 lightDownLeds(0b00111110);
 _delay_ms(2000);

 for (int i = 0; i<10; i++){
    char c = getRandChar();
    showMorse(c);
    _delay_ms(5000);
 }

 //dansje
 lightUpLeds(0b00111110);
 _delay_ms(75);
 lightUpLeds(0b00011110);
 _delay_ms(75);

 for (int i = 0; i<10; i++){
 lightUpLeds(0b00001110);
 _delay_ms(75);
 lightUpLeds(0b00100110);
 _delay_ms(75);
 lightUpLeds(0b00110010);
 _delay_ms(75);
 lightUpLeds(0b00111000);
 _delay_ms(75);
 lightUpLeds(0b00011100);
 _delay_ms(75);
 }

 lightDownAllLeds();
}

char getRandChar(void){
    char options[] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z','0','1','2','3','4','5','6','7','8','9'};
    
    int max = strlen(options);
    int value = rand() % (max + 1);
    return options[value];
}

void showMorse(char c){
    char morse[] = "00000";
    switch (c)
    {
    case 'A':
        strcpy(morse, "sl000");
        break;
    case 'B':
        strcpy(morse, "lsss0");
        break;
    case 'C':
        strcpy(morse, "lsls0");
        break;
    case 'D':
        strcpy(morse, "lss00");
        break;
    case 'E':
        strcpy(morse, "s0000");
        break;
    case 'F':
        strcpy(morse, "ssls0");
        break;
    case 'G':
        strcpy(morse, "lls00");
        break;
    case 'H':
        strcpy(morse, "ssss0");
        break;
    case 'I':
        strcpy(morse, "ss000");
        break;
    case 'J':
        strcpy(morse, "slll0");
        break;
    case 'K':
        strcpy(morse, "lsl00");
        break;
    case 'L':
        strcpy(morse, "slss0");
        break;
    case 'M':
        strcpy(morse, "ll000");
        break;
    case 'N':
        strcpy(morse, "ls000");
        break;
    case 'O':
        strcpy(morse, "lll00");
        break;
    case 'P':
        strcpy(morse, "slls0");
        break;
    case 'Q':
        strcpy(morse, "llsl0");
        break;
    case 'R':
        strcpy(morse, "sls00");
        break;
    case 'S':
        strcpy(morse, "sss00");
        break;
    case 'T':
        strcpy(morse, "l0000");
        break;
    case 'U':
        strcpy(morse, "ssl00");
        break;
    case 'V':
        strcpy(morse, "sssl0");
        break;
    case 'W':
        strcpy(morse, "sll00");
        break;
    case 'X':
        strcpy(morse, "lssl0");
        break;
    case 'Y':
        strcpy(morse, "lsll0");
        break;
    case 'Z':
        strcpy(morse, "llss0");
        break;
    case '0':
        strcpy(morse, "lllll");
        break;
    case '1':
        strcpy(morse, "sllll");
        break;
    case '2':
        strcpy(morse, "sslll");
        break;
    case '3':
        strcpy(morse, "sssll");
        break;
    case '4':
     strcpy(morse, "ssssl");
        break;
    case '5':
        strcpy(morse, "sssss");
        break;
    case '6':
        strcpy(morse, "lssss");
        break;
    case '7':
        strcpy(morse, "llsss");
        break;
    case '8':
        strcpy(morse, "lllss");
        break;
    case '9':
        strcpy(morse, "lllls");
        break;
    }

    for (int i = 0; i < 5; i++){
        switch (morse[i])
        {
        case 's':
            lightUpAllLeds();
            _delay_ms(250);
            lightDownAllLeds();
            _delay_ms(250);
            break;
        case 'l':
            lightUpAllLeds();
            _delay_ms(750);
            lightDownAllLeds();
            _delay_ms(250);
            break;
        default:
            break;
        }
    }
}