/*
 * Testes da placa multifuncional
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* MUSICA*/

/* PINOS E CONSTANTES */
const int sw1 = 2;
const int buzzer = 5;

/* FUNÇÃO */
void musica(void) {
  if (digitalRead(sw1) == LOW) {
    tone(buzzer, 262, 200);  //DO
    delay(200);
    tone(buzzer, 294, 300);  //RE
    delay(200);
    tone(buzzer, 330, 300);  //MI
    delay(200);
    tone(buzzer, 349, 300);  //FA
    delay(300);
    tone(buzzer, 349, 300);  //FA
    delay(300);
    tone(buzzer, 349, 300);  //FA
    delay(300);
    tone(buzzer, 262, 100);  //DO
    delay(200);
    tone(buzzer, 294, 300);  //RE
    delay(200);
    tone(buzzer, 262, 100);  //DO
    delay(200);
    tone(buzzer, 294, 300);  //RE
    delay(300);
    tone(buzzer, 294, 300);  //RE
    delay(300);
    tone(buzzer, 294, 300);  //RE
    delay(300);
    tone(buzzer, 262, 200);  //DO
    delay(200);
    tone(buzzer, 392, 200);  //SOL
    delay(200);
    tone(buzzer, 349, 200);  //FA
    delay(200);
    tone(buzzer, 330, 300);  //MI
    delay(300);
    tone(buzzer, 330, 300);  //MI
    delay(300);
    tone(10, 330, 300);  //MI
    delay(300);
    tone(buzzer, 262, 200);  //DO
    delay(200);
    tone(buzzer, 294, 300);  //RE
    delay(200);
    tone(buzzer, 330, 300);  //MI
    delay(200);
    tone(buzzer, 349, 300);  //FA
    delay(300);
    tone(buzzer, 349, 300);  //FA
    delay(300);
    tone(buzzer, 349, 300);  //FA
    delay(300);
  } else
    noTone(buzzer);
}
