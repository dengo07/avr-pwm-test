#define F_CPU 16000000UL

#include <avr/interrupt.h>
#include <avr/io.h>
#include<util/delay.h>

#define LED_PIN PD6
#define BUTTON_PIN PD2


void setPWM(uint8_t);
void updatePWM(uint8_t);

void setButtonInt(void);

volatile uint8_t dutyCycle = 0;
volatile uint8_t buttonPressed = 0;

int main(void){
  
  setButtonInt();

 

  setPWM(dutyCycle);


  DDRD |= (1<<LED_PIN);//set led pin to output

  DDRD &= ~(1<<BUTTON_PIN);//set button pin to input
  PORTD |= (1<<BUTTON_PIN);//toggle built-in pull-up resistor
  

  sei();
  while (1)
  { 
    if(buttonPressed){
        dutyCycle +=10;
        if(dutyCycle > 99){
          dutyCycle = 0;
        }
      updatePWM(dutyCycle);
      buttonPressed = 0;
    }

     _delay_ms(200);//to prevent button bouncing
  }

  return 0;
}

ISR(INT0_vect){//button interrupt
  buttonPressed = 1;
}


void setPWM(uint8_t dutyCyc){
  TCCR0B = 0;//clearing register

  TCCR0A |= ( (1 << COM0A1));
  TCCR0A |= ( (1<<WGM00) | (1<<WGM01));
  OCR0A =  (int)((255 *dutyCyc)/100);
  TCCR0B |= (1 << CS00); //prescaler
}

void updatePWM(uint8_t dutyCyc){
  OCR0A =  ((255 *dutyCyc)/100);

}


void setButtonInt(){
  EICRA |= ( (1<<ISC01));
  EIMSK |= (1<<INT0);
}
