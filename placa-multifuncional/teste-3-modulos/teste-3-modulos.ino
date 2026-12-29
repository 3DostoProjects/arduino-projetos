/*
 * Testes da placa multifuncional
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* CÓDIGO PARA FINS DE ESTUDO NA PLACA MULTIFUNCIONAL */

/* BIBLIOTECAS */
#include "musica.h"
#include "piscaled.h"
#include "medidas.h"
#include "potenciometro.h"

/* PINOS E CONSTANTES */
#define ledvm 12
#define sw2 3
#define sw1 2
#define pot A0
#define buzzer 5

/* PROTÓTIPO DAS FUNÇÕES */
void campainha();

/* SETUP */
void setup() {

  Serial.begin(9600);
  delay(500);
  Serial.print("Iniciando a porta serial com sucesso!\n\n");

  pinMode(ledvm, OUTPUT);
  pinMode(ledaz, OUTPUT);
  digitalWrite(ledvm, LOW);
  digitalWrite(ledaz, LOW);
  pinMode(sw1, INPUT_PULLUP);
  pinMode(sw2, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);

}  //end setup


/* LOOP */
void loop() {

  medidas();
  potenciometro();
  piscaled();
  musica();
  campainha();

}  //end loop


/* FUNÇÕES */
void campainha() {
  if (digitalRead(sw2) == LOW)
    digitalWrite(buzzer, 1);
  else
    digitalWrite(buzzer, 0);
}
