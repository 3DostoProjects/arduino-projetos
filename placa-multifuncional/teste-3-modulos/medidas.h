/*
 * Testes da placa multifuncional
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* LDR E LM35 */

/* PINOS E CONSTANTES */
#define lm35 A2
#define ldr A1
#define buzzer 5

/* VARIÁVEIS GLOBAIS */
unsigned long int tempoAnterior1 = 0;

/* FUNÇÃO */
void medidas(void) {
  /* LM35 */
  int analogTemp35 = analogRead(lm35);
  float volts = (analogTemp35 * 5) / 1023.0;
  float celsius = volts * 100;

  /* LDR */
  int luz = analogRead(ldr);
  luz = map(luz, 0, 1023, 0, 100);

  if (millis() - tempoAnterior1 >= 2000) {
    tempoAnterior1 = millis();

    Serial.print("Int. da Luz: ");
    Serial.print(luz);
    Serial.print("%");
    Serial.print("\n");


    Serial.print("Temperatura: ");
    Serial.print((int)celsius);
    Serial.print("°C");
    Serial.print("\n------------------------\n");

    if (luz <= 60) {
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
    }
  }
}
