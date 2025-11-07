#include <Arduino.h>
#include <bits_manip.h>

#define BROCHE_SIGNAL PE3

//Variable de toggle pour l'état de la broche qui servira au signal carré.
volatile int iToggle = 0;

void setup()
{
  //On mets la broches en sortie
  PORTE |= (1 << BROCHE_SIGNAL); 

  //On désactive les interruptions le temps de règler les temporisateurs.
  noInterrupts();

  //******************************************
  //Configuration du timer0 à 4kHz.
  //******************************************
  TCCR0A = 0;//On mets la configuration du timer0 à 0
  TCCR0B = 0;
  TCNT0  = 0;//On initialise la valeur du temporisateur à 0.
  
  //Calcul du nombre de fois où il faut compter pour avoir 4KHz
  //Comme nous voulons une fréquence de 4kHz, il faut que le timer génère une interruption 4000 fois par seconde.
  //Ce qui nous permettra de générer une onde carrée de 2kHz en toggleant l'état de la broche à chaque interruption.
  //Fréquence CPU = 16 MHz
  //Diviseur programmable choisi = 64
  //Freq CPU / Diviseur = 16*10^6 / 64 = 250000
  //Fréquence voulue = 4kHz
  //250000 / 4000 = 62.5 = 63 comme 63 < 256 la valeur est bonne.
  //On charge donc le registre de comparaison avec 63 - 1 car le compte commence
  //à 0.
  OCR0A = 62;
  //On active le mode CTC en mettant le bit WGMx1 du registre TCCRxA à 1 
  TCCR0A |= (1 << WGM01);
  //On mets à 1 le bit CSx1 et CSx0 du registre TCCR0B  pour sélectionner le diviseur programmable voulu.
  TCCR0B |= (1 << CS01) | (1 << CS00);   
  //On active l'interruption de comparaison grace au bit OCIExA dans le registre TIMSKx
  TIMSK0 |= (1 << OCIE0A);

 
  //On réactive les interruptions.
  interrupts();

}

//Routine d'interruption de comparaison (CTC) du timer0
ISR(TIMER0_COMPA_vect)
{
  //Fréquence du timer = 4kHz 
  //Fréquence de l'onde = 4kHz / 2 = 2kHz
  if (iToggle){
    PORTE |= (1 << BROCHE_SIGNAL); //Equivalent à digitalWrite(BROCHE_SIGNAL,HIGH);
    iToggle = 0;
  } else {
    PORTE &= ~(1 << BROCHE_SIGNAL); //Equivalent à digitalWrite(BROCHE_SIGNAL,LOW);
    iToggle = 1;
  }
}

void loop()
{
  
}