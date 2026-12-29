# Super Meter: trena ultrassônica

Mede distâncias de até 4 metros, com alarme ajustável, cronômetro e temperatura na versão 4.

## Objetivo

Medir distância sem contato e tocar um alarme quando algo passa do limite escolhido no potenciômetro.

## Material

- Arduino Uno ou Nano
- Sensor ultrassônico HC-SR04
- Display LCD 16x2 com módulo I2C (endereço 0x27)
- Potenciômetro, botão e buzzer
- Só na versão 4: encoder KY-040 e termistor NTC 10K

## Ligações

| Componente | Pino |
| --- | --- |
| HC-SR04 Trigger | 9 |
| HC-SR04 Echo | 8 |
| Buzzer | 10 |
| Potenciômetro (limite do alarme) | A0 |
| Botão da luz do display | 7 |
| NTC 10K (v4) | A1 |
| Encoder CLK / DT / SW (v4) | 11 / 12 / 13 |
| LCD I2C | SDA A4, SCL A5 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C)
- [TimerOne](https://github.com/PaulStoffregen/TimerOne)
- [Thermistor (versão com a função getTemp)](https://arduino.cc/reference/en/libraries/thermistor)

## Como usar

1. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
2. Comece pela versão 3, mais simples. A versão 4 acrescenta o menu com encoder.
3. Gire o potenciômetro para escolher a distância do alarme.

## Créditos

A função que mede a distância vem do radar de Dejan Nedelkovski ([HowToMechatronics](https://howtomechatronics.com/tutorials/arduino/ultrasonic-sensor-hc-sr04/)). O menu e a leitura do encoder da versão 4 são adaptados do menu em LCD de Abraão Lacerda. O alarme ajustável, o cronômetro, a temperatura e a união de tudo são meus.

## Licença

O arquivo [LICENSE](../LICENSE) vale **só para a minha parte** deste projeto. Os trechos de Dejan Nedelkovski e Abraão Lacerda continuam sendo dos seus autores e não estão cobertos por essa licença. Para usar esses trechos fora do estudo, consulte o autor original.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
