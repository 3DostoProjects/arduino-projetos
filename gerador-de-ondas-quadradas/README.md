# Gerador de ondas quadradas

Gera sinais de frequência e largura ajustáveis em dois pinos.

## Objetivo

Ter uma fonte de sinal barata para testar circuitos e o osciloscópio.

## Material

- Arduino Uno ou Nano

## Ligações

| Componente | Pino |
| --- | --- |
| Saída 1 | 9 |
| Saída 2 | 10 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [TimerOne](https://github.com/PaulStoffregen/TimerOne)

## Como usar

1. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
2. Mude o valor de Timer1.initialize: 1000 gera 1 kHz e 500 gera 2 kHz.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
