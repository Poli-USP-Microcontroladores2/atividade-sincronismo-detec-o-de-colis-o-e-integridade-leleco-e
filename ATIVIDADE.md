## Proposta da atividade

A proposta da implementação de nossa equipe é fazer a comunicação entre duas placas utilizando LEDs externos auxiliares. A comunicação vai ser evidenciada pela transmissão de cores do LEDS de cada placa. A ideia é que uma placa envie uma quantidade aleatória de valores aleatórios de 1-7 (representando uma das cores de LED possiveis das placas) via UART, e a outra placa acenda o LED correspondente àquele valor. Primeiro a placa transmitora sinaliza em seu proprio LED qual a cor que está sendo transmitida, e a outra, após um delay programado, acende aquela mesma cor. Os LEDs externos ajudarão a sinalizar qual placa está transmitindo e qual placa está recebendo (aceso significa que está transmitindo, apagada significa que está recebendo). Depois de 5 segundos, os papéis trocam.

![Diagrama de transição do programa](evidencias/transicao_exemplo.png)

## Implementação do botão

O sincronismo por botão está representado graficamente no seguinte diagrama de transição de estados. A solução pensada para implementação do botão é definir uma hierarquia entre placas. Sempre que o botão é pressionado, as operações de ambas as placas são interrompidas e a placa definida como "Mestre" inicia a sua execução, enquanto a placa definida como "Servo" inicia sua recepção. O botão interaje com as duas placas ao mesmo tempo.

![Diagrama de transição de estados para o botão](evidencias/botao/estados_botao.png)

# Caso de teste:

Pré-condição:
- As duas placas devem estar ligadas com a UART inicializada;
- Cada placa está rodando seu código normalmente;
- O botão é fisicamente conectado a cada uma das placas;

Etapas do teste:
- Pressionar o botão;
- Ambas as placas interrompem suas funções anteriores;
- A placa "Mestre" acende seu LED externo, indicando modo de transmissão;
- A placa "Servo" apaga seu LED externo, indicando modo de recepção;
- Após suspensão (a definir), a placa "Mestre" inicia a rotina de transmissão, indicado por seu LED acendendo em alguma cor;
- Após o delay (a definir), a placa "Servo" acende o LED da mesma cor que a placa "Mestre";

Pós-condição:
- A placa "Servo" segue acendendo as mesmas cores da placa "Mestre" com delay;
- O código continua como estava;
- Após 5 segundos, os LEDs externos invertem os estados e os LEDs das placas apagam, indicando troca de funções;


## Implementação da colisão


## Implementação da integridade