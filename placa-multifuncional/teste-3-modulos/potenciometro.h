/*
 * Testes da placa multifuncional
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* POTENCIÔMETRO */

/* PINOS E CONSTANTES */
#define ledvm 12
#define pot A0

/* VARIÁVEIS GLOBAIS */
unsigned long int tempoAnterior3 = 0;

/* FUNÇÃO */
void potenciometro(void) {

  int l_pot = analogRead(pot);
  float v_pot = (float)(l_pot * 5) / 1023;

  if (millis() - tempoAnterior3 >= 2000) {
    tempoAnterior3 = millis();

    Serial.print("Leitura no pot.: ");
    Serial.print(l_pot);
    Serial.print("\n");
    Serial.print("Tensao no pot.: ");
    Serial.print(v_pot);
    Serial.print(" V");
    Serial.print("\n------------------------\n");

    if (v_pot >= 3.3) {
      digitalWrite(ledvm, HIGH);
    } else
      digitalWrite(ledvm, LOW);
  }
}
