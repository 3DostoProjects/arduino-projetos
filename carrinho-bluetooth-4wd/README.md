# Carrinho 4WD por Bluetooth

Carrinho de 2 ou 4 motores controlado pelo celular.

## Objetivo

Dirigir o carrinho por um aplicativo Bluetooth que envia as letras F, B, L, R e S.

## Material

- Arduino Uno
- Módulo Bluetooth HC-05 ou HC-06
- Ponte H L298N
- 2 ou 4 motores com chassi e bateria

## Ligações

| Componente | Pino |
| --- | --- |
| Bluetooth TX e RX | 0 (RX) e 1 (TX) |
| Motores da esquerda | 6 e 7 |
| Motores da direita | 8 e 9 |
| GND da ponte H | GND do Arduino |

## Bibliotecas

Não precisa instalar bibliotecas além das que já vêm com a placa.

## Como usar

1. Tire os fios dos pinos 0 e 1 antes de carregar o código e recoloque depois.
2. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
3. Pareie o celular com o módulo e use um aplicativo de carrinho RC por Bluetooth.

## Observações

Comandos: F frente, B ré, L esquerda, R direita, S parar.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
