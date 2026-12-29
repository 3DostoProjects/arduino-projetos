/*
 * ATtiny85: velocidade dos LEDs no potenciômetro
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* CODIGO PARA O ATTINY85 
O DELAY DOS 3 LEDS VARIA EM FUNCAO DO VALOR LIDO ATRAVES DO POTENCIOMETRO
NA PORTA ANALOGICA 3 (0 A 1023)
*/

int led[] = { 0, 1, 2 };

int pot = 0;

void setup() {

  pinMode(0, OUTPUT);
  pinMode(1, OUTPUT);
  pinMode(2, OUTPUT);

}  //end setup

void loop() {

  pot = analogRead(3);

  for (int i = 0; i <= 2; i++) {
    digitalWrite(led[i], HIGH);
    delay(pot);
    digitalWrite(led[i], LOW);
    delay(pot);
  }

}  //end loop
