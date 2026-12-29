# Testes da placa multifuncional

Três testes que leem luz, temperatura e umidade, tocam música e controlam LEDs na mesma placa.

## Objetivo

Aprender a fazer várias tarefas ao mesmo tempo com millis(), sem travar o programa com delay().

## Material

- Arduino Uno
- Placa (shield) multifuncional com LM35, DHT11, LDR, potenciômetro, botões, LEDs e buzzer
- Display LCD 16x2 com módulo I2C (endereço 0x27)

## Ligações

| Componente | Pino |
| --- | --- |
| Potenciômetro | A0 |
| LDR (luz) | A1 |
| LM35 (temperatura) | A2 |
| Botões SW1 e SW2 | 2 e 3 |
| DHT11 | 4 |
| Buzzer | 5 |
| LED vermelho | 12 |
| LED azul | 13 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C)
- [DHTlib (dht.h)](https://github.com/RobTillaart/DHTlib)

## Como usar

1. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
2. Abra o Monitor Serial em 9600 para ver as leituras.

## Observações

No teste 1, o LM35 deu leitura errada quando usado junto com os outros componentes, como está anotado no código.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
