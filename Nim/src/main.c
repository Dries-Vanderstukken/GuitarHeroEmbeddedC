#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>
#include <button.h>
#include <stdlib.h>
#include <usart.h>
#include <display.h>
#include <potentiometer.h>

#define startAantal 21
#define maxAantal 3
int geselecteerd = 1;

void spelerBeurt(int aantal);
void computerBeurt(int aantal);
void updateScherm(int aantal, char beurt, int delay);
void gameOver(char winner, int* log, char start);

int button_pushed = 0;

ISR(PCINT1_vect) {
  button_pushed = 1;
}

int main(){
  initUSART();
  initDisplay();
  initADC();
  enableAllButtons();

  PCICR |= _BV(PCIE1); // enabled PCIE1: poort C
  PCMSK1 |= _BV(PC1);
  sei();

  int* log = calloc(22, sizeof(int));

  uint16_t seed = 0;
  while (!button_pushed){
    seed = seed + readADC();
    seed = seed % 10000;
    writeNumberAndWait(seed, 30);
  }
  writeNumberAndWait(seed, 1000);
  srand(seed);

  int huidigAantal = startAantal;
  char beurt;
  char start;
  if (rand()%2 == 0){
    beurt = start = 'c';
  } else {
    beurt = start = 'p';
  }

  int aantalBeurten = 0;
  while (huidigAantal){
    log[aantalBeurten]=huidigAantal;
    aantalBeurten++;
    if (beurt == 'c'){
      computerBeurt(huidigAantal);
      if (huidigAantal <= geselecteerd){
        huidigAantal = 0;
        updateScherm(huidigAantal, 'c', 10000);
        gameOver('p', log, start);
      } else {
        huidigAantal = huidigAantal - geselecteerd;
        updateScherm(huidigAantal, 'c', 10000);
        beurt = 'p';
      }
    } else {
      spelerBeurt(huidigAantal);
      if (huidigAantal <= geselecteerd){
        huidigAantal = 0;
        updateScherm (huidigAantal, 'p', 10000);
        gameOver('c', log, start);
      } else {
        huidigAantal = huidigAantal - geselecteerd;
        updateScherm (huidigAantal, 'p', 1);
        beurt = 'c';
      }
    }
  }
}

void spelerBeurt(int aantal){
  int bool = 0;
  geselecteerd = 1;

  while (buttonReleased(1)){
    if (buttonReleased(0) && buttonReleased(1) && buttonReleased(2)){
      bool = 0;
    }
    if (buttonPushed(0) && geselecteerd>1 && !bool){
      geselecteerd--;
      bool = 1;
    }
    if (buttonPushed(2) && geselecteerd<3 && !bool){
      geselecteerd++;
      bool = 1;
    }
    updateScherm(aantal, 'p', 1);
  }
}

void computerBeurt(int aantal){
  geselecteerd = 1;
  updateScherm(aantal, 'c', 10000);
  geselecteerd = (aantal - 1) % (maxAantal + 1);
  if (!geselecteerd){
    geselecteerd = (rand() % 3)+1;
  }
  updateScherm(aantal, 'c', 10000);
}

void updateScherm(int aantal, char beurt, int delay){
  for (int i = 0; i<delay; i++){
    writeNumberToSegment(0, geselecteerd);
    writeCharToSegment(1, beurt);
    writeNumberToSegment(2, aantal/10);
    writeNumberToSegment(3, aantal % 10);
  }
}

void gameOver(char winner, int* log, char start){
  for (int i = 1; i<22; i++){
    printf("Beurt %d: ", i);
    if (start == 'c' && (i % 2)){
      printf("Computer neemt %d, %d --> %d.\n",(log[i-1]-log[i]), log[i-1], log[i]);
    } else {
      printf("Speler neemt %d, %d --> %d.\n",(log[i-1]-log[i]), log[i-1], log[i]);
    }
    if (!log[i]){
      i = 22;
    }
  }
  free(log);

  if (winner == 'c'){
    printf("Computer Wint!\n");
    while(1){
      writeStringAndWait("YOU",1000);
      writeStringAndWait("LOSE",1000);
    }
  } else {
    printf("Speler Wint!\n");
    while(1){
      writeStringAndWait("GOOD",1000);
      writeStringAndWait("JOB",1000);
    }
  }
}