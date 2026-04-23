#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>
#include <led.h>
#include <button.h>
#include <stdlib.h>
#include <usart.h>

#define DELAY _delay_ms(750)

void generatePuzzle(int[10], int);
void printPuzzle(int[10], int);
void playPuzzle(int[10], int);
int readInput(int[10], int);


int button_pushed = 0;

ISR(PCINT1_vect) {
  button_pushed = 1;
}

int main(){
  initUSART();
  enableAllLeds();
  enableAllButtons();
  lightDownAllLeds();

  PCICR |= _BV(PCIE1); // enabled PCIE1: poort C
  PCMSK1 |= _BV(PC1);
  sei();

  uint8_t seed;

  printf("Druk op knop 1 om te starten!\n");
  while (!button_pushed){
    seed++;
    lightUpLed(1);
    _delay_ms(200);
    lightDownLed(1);
    _delay_ms(200);
  }

  srand(seed);

  int rands[10];
  generatePuzzle(rands, 10);

  int correct = 1;
  for(int i = 1; (i<11)&&correct; i++){
      _delay_ms(500);
      playPuzzle(rands, i);

      correct = readInput(rands, i);
      if (correct){
        printf("Correct! We gaan naar level %d\n", i+1);
        lightUpLed(1);
        _delay_ms(100);
        lightDownLed(1);
        _delay_ms(100);
        lightUpLed(1);
        _delay_ms(100);
        lightDownLed(1);
        _delay_ms(100);
      } else {
        printf("Fout! Het juiste patroon was: ");
        printPuzzle(rands,i);
        enableAllLeds();
        lightUpAllLeds();
      }
  }
  if (correct){
        printf("Proficiat, je bent de Simon Master!\n");
      }
}

void generatePuzzle(int arr[10], int arrLen){
for (int i = 0; i<arrLen; i++){
        arr[i] = (rand() % (3));
    } 
}

void printPuzzle(int arr[10], int arrLen){
  printf("[");
    for (int i = 0; i < arrLen; i++){
      printf("%d ", 3- arr[i]);
    }
    printf("]\n");
}

void playPuzzle(int arr[10], int length){
    for (int i = 0; i<length; i++){
        lightUpLed(arr[i]+2);
        DELAY;
    }
    lightDownAllLeds();
}

int readInput(int arr[10], int length){
    int bool = 1;
    int currentNum = 0;
    int nextBool = 0;
    int buttonPressed = 0;
    
    while (bool && (currentNum<length)){
        if(buttonPushed(0) && buttonReleased(1) && buttonReleased(2)){
            buttonPressed = 1;
        } else if(buttonReleased(0) && buttonPushed(1) && buttonReleased(2)){
            buttonPressed = 2;
        } else if(buttonReleased(0) && buttonReleased(1) && buttonPushed(2)){
            buttonPressed = 3;
        } else {
            buttonPressed = 0;
        }

        if (nextBool){
            if (!buttonPressed){
                nextBool = 0;
                currentNum++;
            }
        } else if (buttonPressed) {
            if (arr[currentNum] == (3-buttonPressed)){
                printf("Je drukte op knop %d, correct!\n", buttonPressed);
                nextBool = 1;
            } else {
              printf("Je drukte op knop %d, fout!\n", buttonPressed);
                bool = 0;
            }
        }
    }
    return bool;
}