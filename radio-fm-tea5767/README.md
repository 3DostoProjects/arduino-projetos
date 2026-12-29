# Rádio FM com TEA5767 e OLED

Rádio FM com a frequência no display, em duas versões: com potenciômetro ou com botões.

## Objetivo

Montar um rádio FM simples, com ligar, trocar de estação e mudo.

## Material

- Arduino Nano
- Módulo de rádio TEA5767
- Display OLED I2C SSD1306 (endereço 0x3C)
- Versão potenciômetro: potenciômetro de 50k ou mais
- Versão botões: 3 botões

## Ligações

| Componente | Pino |
| --- | --- |
| Potenciômetro (sintonia) | A0 |
| Botão ligar/desligar | 2 |
| Botão trocar estação | 9 |
| Botão mudo | 13 |
| OLED e TEA5767 (I2C) | SDA A4, SCL A5 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library)
- [TEA5767Radio](https://github.com/simonmonk/arduino_TEA5767)
- [TEA5767 (TEA5767N.h)](https://github.com/mroger/TEA5767)

## Como usar

1. A versão com potenciômetro usa a biblioteca TEA5767Radio. A versão com botões usa a TEA5767N.
2. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
3. Na versão com botões, troque a lista station[] pelas rádios da sua cidade.

## Créditos

A versão com botões parte do rádio de Anas Kuzechie. A versão com potenciômetro parte de uma aula do canal WR Kits. As telas e a união com o OLED são a minha parte.

## Licença

O arquivo [LICENSE](../LICENSE) vale **só para a minha parte** deste projeto. Os trechos de Anas Kuzechie e WR Kits continuam sendo dos seus autores e não estão cobertos por essa licença. Para usar esses trechos fora do estudo, consulte o autor original.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
