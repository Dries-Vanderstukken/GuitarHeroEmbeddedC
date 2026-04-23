#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>
#include <string.h>
#include <led.h>
#include <button.h>
#include <stdlib.h>
#include <usart.h>
#include <display.h>
#include <buzzer.h>
#include <potentiometer.h>

//FREQUENCIES VAN DE VERSCHILLENDE NOTEN
#define  C3 130.81
#define  D3 146.83
#define  E3 164.81
#define  F3 174.61
#define  G3 196
#define  A3 220
#define  B3 246.94
#define  C4 261.63
#define  D4 293.67
#define  E4 329.63
#define  F4 349.23
#define  G4 392
#define  A4 440
#define  B4 493.88
#define  C5 523.25
#define  D5 587.33
#define  E5 659.26
#define  F5 698.46
#define  G5 783.99
#define  A5 880
#define  B5 987.77
//flats
#define B3FLAT 233.08
#define B4FLAT 466.16
#define B5FLAT 932.33
#define A3FLAT 207.65
#define A4FLAT 415.30
#define A5FLAT 830.61
#define E4FLAT 311.13
#define E5FLAT 622.25
#define D4FLAT 277.18


//SONG struct
typedef struct{
  int notes[32];
  double usedNotes[3];
  int length;
  int beatLength;
} SONG;


//functies
void showNote(int display, int height);
void updateScreen(SONG* song);
void playSong(SONG* song);
void startTimer();
void stopTimer();
void selectSong(int song);
void levelUp();
void previewSong(SONG* song);
void selectSong(int song);


//globale variabelen
int button_pushed = 0;
int currentBeat;
SONG* selectedSong;
int hits = 0;
int points = 0;
int level = 1; 
int levelBool = 0;
int preview = 0;


//interrupts
ISR(PCINT1_vect) {
  button_pushed = 1;
}
ISR(TIMER0_OVF_vect) {
  updateScreen(selectedSong);
}
//

//--------------Main----------------
int main(){

  //initialisatie
  initUSART();
  enableAllLeds();
  initDisplay();
  initADC();
  enableBuzzer();
  enableAllButtons();
  lightDownAllLeds();

  //timer
  TCCR0A |= _BV(WGM00) | _BV(WGM01);
  TIMSK0 |= _BV(TOIE0);

  //button 1 interrupt
  PCICR |= _BV(PCIE1);
  PCMSK1 |= _BV(PC1);

  sei();

  printf("Welkom bij Guitar Hero,\n");
  printf("Kies een level met de potentiometer en klik op knop 1 om te starten.\n");

  //begin
  int startSong = 0;
  while (!button_pushed){
    startSong = readADC()/10;
    if (startSong>9){startSong = 9;}
    writeNumberToSegment(3, startSong);
  }
  selectSong(startSong);
  level = startSong;
  printf("Je hebt gekozen voor level %d,\n", level);
  startTimer();
  previewSong(selectedSong);
  //

  //gameloop
  while(1){
    if (levelBool){
      levelUp();
    }
    playSong(selectedSong);
  }
}


//---------------Functies---------------

//Hoofdfunctie voor logica rond het spel
void playSong(SONG* song){
  currentBeat = 0;
  for(int i = 0; i<song->length; i++){
    int buttonPressed = 0;
    int buttonPressedNew = 0;
    for(int d = 0; d<song->beatLength/20; d++ ){
      if(buttonReleased(0) && buttonReleased(1) && buttonReleased(2)) {
        buttonPressedNew = 0;
      } else if(buttonPushed(0) && buttonReleased(1) && buttonReleased(2)){
        buttonPressedNew = 1;
      } else if(buttonReleased(0) && buttonPushed(1) && buttonReleased(2)){
        buttonPressedNew = 2;
      } else if(buttonReleased(0) && buttonReleased(1) && buttonPushed(2)){
        buttonPressedNew = 3;
      } else {
        buttonPressedNew = 4;
      }

      if (!buttonPressed || (d<2)){
        buttonPressed = buttonPressedNew;
      }
      //sound
      if (d>(song->beatLength/40)){
        if (buttonPressed && buttonPressed!=4){
          playTone(song->usedNotes[buttonPressed-1], 20); 
        } else {
          _delay_ms(20);
        }
      } else {
        _delay_ms(20);
      }
    }
    //check if correct
    if (song->notes[currentBeat] || buttonPressed){
      if(buttonPressed == song->notes[currentBeat]){
        hits++;
        if (hits>9){
          hits = 0;
          points++;
        }
        if (points>3){
          if (!levelBool) { printf("Level compleet!\n"); }
          levelBool = 1;
        }
      } else {
        printf("Fout!\n");
        hits = 0;
        points = 0;
      }
    }
    switch(points){
    case 0:
      lightDownAllLeds();
      break;
    case 1:
      lightUpLeds(0b00111000);
      break;
    case 2:
      lightUpLeds(0b00110000);
      break;
    case 3:
      lightUpLeds(0b00100000);
      break;
    case 4:
      lightUpAllLeds();
      break;
    }
    currentBeat++;
  }
}

// screen update gaat elke ~16ms af
void updateScreen(SONG* song){
  if (preview){
    writeString("lvl");
    writeNumberToSegment(3,level);
  } else {
    writeNumberToSegment(3,hits);

    if (!(song->length < currentBeat+3)){
      if (song->notes[currentBeat+2]) showNote(song->notes[currentBeat+2]-1, 2);
    }  
    _delay_us(100);  
    if (!(song->length < currentBeat+2)){
      if (song->notes[currentBeat+1]) showNote(song->notes[currentBeat+1]-1, 1);
    }
    _delay_us(100);
    if (!(song->length < currentBeat+1)){
      if(song->notes[currentBeat]) showNote(song->notes[currentBeat]-1, 0);
    }
  }
}

// height: 2 = top, 1 = mid, 0 = bot;  display: 0 = left, 1 = mid, 2 = right
void showNote(int display, int height){ 
  uint8_t notes[] = {0xF7, 0xBF, 0xFE};
  writeByteToSegment(display, notes[height]);
}

void levelUp(){
  levelBool = 0;
  preview = 1;

  printf("Level %d voltooid!\n", level);
  //speel deuntje
  double levelUp[] = {C4,G3,C4,E4,G4,C4,C5,C5,C5,G4,G4,G4,A3FLAT,C4,E4FLAT,A4FLAT,E4,A4,C5,E5FLAT,A5FLAT,A5FLAT,A5FLAT,E5,E5,E5,B3FLAT,D4,F4,B4FLAT,F4,B4,D5,F5,B5FLAT,B5FLAT,B5FLAT,F5,F5,F5,B5,B5,B5};
  for (int i = 0; i < 43; i++){
    playTone(levelUp[i], 128);
  }
  _delay_ms(375);
  //

  level++;
  if (level > 9){
    level = 0;
    printf("Proficiat, Je hebt het laatste level voltooid! We starten terug met level 0.\n");
  } else {
    printf("Op naar level %d!\n", level);
  }
  hits = 0;
  points = 0;
  selectSong(level);
  previewSong(selectedSong);
  preview = 0;
}

void previewSong(SONG* song){
  preview = 1;
  printf("Zo klinkt level %d:\n", level);
  for(int i = 0; i<song->length; i++){
    for(int d = 0; d<song->beatLength/20; d++ ){
      if (d>(song->beatLength/40)){
        if (song->notes[i]) { playTone(song->usedNotes[song->notes[i]-1], 20); } 
      } else {
        _delay_ms(20);
      }
    }
  }
  printf("Nu is het aan jou! Veel geluk!\n");
  preview = 0;
}

void selectSong(int song){
  free(selectedSong);
  SONG songMap[10] = {{{0,0,1,0,3,3,2,1,0,1,2,3,3,2,1,3,2,2,1,0,3,2,1},{C4,D4,E4},23,750}, //some random song left over from testing
                      {{0,0,3,0,2,0,1,0,0,3,0,2,0,1,0,0,1,1,1,1,2,2,2,2,3,0,2,0,1},{G4,A4,B4},29,450}, //a nursery rhyme
                      {{0,0,0,3,2,1,2,3,3,3,0,2,2,2,0,3,3,3,0,3,2,1,2,3,3,3,3,2,2,3,2,1},{C4,D4,E4},32,600}, //mary had a little lamb
                      {{0,0,1,0,2,0,0,1,0,2,0,0,1,0,2,2,2,0,3,0,3,0,0,2,2,2,0,2,0,3},{C3,G3,E4},30,400}, // last post
                      {{0,0,3,0,3,0,3,2,1,0,1,0,2,3,3,0,3,0,3,2,1,0,1,0,1,0,2,3},{C4,E4,F4},28,400}, //up n down melody idk found online
                      {{0,0,1,1,1,2,1,0,1,1,2,1,0,1,2,3,0,1,1,2,1},{B3,C4,D4},21,400}, // annother love
                      {{0,0,2,2,3,1,2,2,3,1,2,2,3,1,2,1,2,3},{B3,C4,D4},18,500}, //experience
                      {{0,0,1,0,1,0,1,0,1,0,1,2,3,1,0,1,0,1,2,3,1,0,1,0,1,2,3,1},{B3FLAT,B3,E4FLAT},31,300}, //tokyo drift (i tried)
                      {{0,0,1,2,3,2,1,3,2,3,2,1,3,2,3,2,1,2,3,2,3,2,1},{G4,C5,E5},23,250}, //rlly hard
                      {{0,0,1,3,3,3,1,3,3,1,0,2,0,2,0,1,0,0,1,3,0,3,1,3,1,0,1,1,0,1,0,1},{B3,D4FLAT,D4},32,250}}; //me gustas tu

  selectedSong = malloc(sizeof(SONG));
    memcpy(&(selectedSong->notes), &(songMap[song].notes), sizeof(songMap[song].notes));
    memcpy(&(selectedSong->usedNotes), &(songMap[song].usedNotes), sizeof(songMap[song].usedNotes));
    memcpy(&(selectedSong->length), &(songMap[song].length), sizeof(songMap[song].length));
    memcpy(&(selectedSong->beatLength), &(songMap[song].beatLength), sizeof(songMap[song].beatLength));
}

//start en stop timer
void startTimer(){
  TCCR0B |= _BV(CS02) | _BV(CS00);
}
void stopTimer(){
  TCCR0B &= ~_BV(CS02) | ~_BV(CS00);
}
//