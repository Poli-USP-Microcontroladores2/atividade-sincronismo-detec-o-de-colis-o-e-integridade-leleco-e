## Proposta da atividade

A proposta da implementação de nossa equipe é fazer a comunicação entre duas placas utilizando LEDs externos auxiliares. A comunicação vai ser evidenciada pela transmissão de cores do LEDS de cada placa. A ideia é que uma placa envie uma quantidade aleatória de valores aleatórios de 1-7 (representando uma das cores de LED possiveis das placas) via UART, e a outra placa acenda o LED correspondente àquele valor. Primeiro a placa transmitora sinaliza em seu proprio LED qual a cor que está sendo transmitida, e a outra, após um delay programado, acende aquela mesma cor. Os LEDs externos ajudarão a sinalizar qual placa está transmitindo e qual placa está recebendo (aceso significa que está transmitindo, apagada significa que está recebendo). Depois de 5 segundos, os papéis trocam.

![Diagrama de transição do programa](evidencias/transicao_exemplo.png)

## Implementação do botão


## Implementação da colisão


## Implementação da integridade