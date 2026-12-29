/*
 * Testes da placa multifuncional
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* LED AZUL */

/* PINOS E CONSTANTES */
#define ledaz 13

/* VARIÁVEIS GLOBAIS */
unsigned long int tempoAnterior2 = 0;

/* FUNÇÃO */
void piscaled(void) {
  if (millis() - tempoAnterior2 >= 2000) {
    tempoAnterior2 = millis();

    digitalWrite(ledaz, !digitalRead(ledaz));

    if (digitalRead(ledaz) == HIGH) {
      Serial.print("Azul -> ");
      Serial.print("Ligado: ");
      Serial.print(digitalRead(ledaz));
    } else {
      Serial.print("Azul -> ");
      Serial.print("Desligado: ");
      Serial.print(digitalRead(ledaz));
    }
    Serial.print("\n------------------------\n");
  }
}
