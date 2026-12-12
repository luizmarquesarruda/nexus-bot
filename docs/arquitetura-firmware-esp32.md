# Arquitetura do firmware — ESP32 principal do NEXUS

**Status:** arquitetura de software inicial registrada; controlador portátil de presença implementado e testável em host. Firmware executável na placa, drivers físicos e pinagem continuam **não validados**.

## 1. Princípios

1. O ESP32 convencional é a autoridade local de movimento e segurança.
2. Sensores publicam observações; não comandam diretamente motores ou atuadores.
3. A camada de aplicação coordena eventos, sem conter detalhes elétricos ou protocolos de sensores.
4. Tarefas críticas são não bloqueantes e têm orçamento de tempo explícito.
5. Falha de radar, câmera, GPS, NFC ou comunicação externa não pode desabilitar a parada segura.
6. Motores iniciam desabilitados e só recebem comandos após autoteste, segurança válida e autorização explícita.
7. Nenhuma retomada automática de movimento após timeout, reset ou reconexão.
8. Implementações dependentes da placa ficam atrás de interfaces HAL, até o modelo e pinagem serem confirmados.

## 2. Topologia de controladores

- **ESP32 convencional:** firmware principal, sensores, tração, segurança, energia, interação e coordenação.
- **ESP32-CAM independente:** captura e transmissão de vídeo. Não controla motores, não executa emergência e não é requisito para a locomoção básica.
- **Hi-Link HLK-LD2410C:** radar de presença 24 GHz ligado à UART do ESP32 principal; GPIO OUT opcional. Não é um segundo controlador.
- **Um Pan-Tilt:** orienta exclusivamente a câmera; o radar permanece fixo na estrutura.

## 3. Organização de código alvo

A árvore abaixo é o destino incremental. Somente os módulos explicitamente marcados como implementados existem nesta etapa; os demais serão criados quando houver requisitos de hardware suficientes.

```text
firmware/esp32/
  include/
    board/BoardConfig.h          # pendente: placa e pinagem exatas
    hal/                          # contratos de GPIO, UART, PWM, clock
  src/
    app/NexusApp                  # orquestra inicialização e ciclos
    core/                         # relógio monotônico, tipos e eventos
    safety/SafetySupervisor       # emergência, intertravamentos, watchdog
    motion/MotionController       # setpoints, rampas, timeout e estado seguro
    sensors/
      hlk_ld2410c/                # transporte UART e parser de quadros
      gps/
      nfc/
      environmental/
      encoders/
      obstacle/
    presence/
      PresenceController.h/.cpp  # IMPLEMENTADO: filtro temporal de presença
    camera/CameraLink             # contrato ESP32 ↔ ESP32-CAM; pendente
    actuators/PanTiltController   # limites e posição; pendente
    power/PowerMonitor            # medição e alarmes; pendente
    interaction/                  # IMPLEMENTADO: fila e feedback por buzzer
    diagnostics/
  tests/firmware/
    interaction_controller_test.cpp
    presence_controller_test.cpp  # IMPLEMENTADO: testes host-side
```

Não criar ainda um main.cpp, platformio.ini ou sdkconfig presumindo Arduino-ESP32/ESP-IDF, placa ou pinos. A seleção do framework e do modelo de placa é uma decisão de arquitetura necessária antes do primeiro firmware integrado.

## 4. Fluxo de presença — HLK-LD2410C

```text
HLK-LD2410C
    │ UART (GPIO OUT opcional)
    ▼
HLKLD2410C transport/parser [PENDENTE]
    │ RadarObservation validada
    ▼
PresenceController [IMPLEMENTADO]
    │ Detected / Cleared / sensor stale
    ▼
NexusApp / Event routing [PENDENTE]
    ├── InteractionController → buzzer passivo
    └── CameraLink → ESP32-CAM → localização visual
                                  │
                                  ▼
                         PanTiltController
```

O parser do HLK-LD2410C ainda não está implementado. Ele deverá validar quadro completo, cabeçalho/rodapé, comprimento e campos antes de produzir RadarObservation. Não tratar bytes parciais, ruído ou timeout como ausência. O baud rate, formato de quadro e mapeamento dos campos devem ser confirmados com o manual correspondente à revisão física do módulo antes de escrever o parser.

O PresenceController recebe observações normalizadas:
- valid: quadro completo e validado pelo driver;
- targetPresent: presença determinada a partir dos campos de alvo móvel/estático conforme configuração;
- distanceCm: telemetria aproximada, não direção angular nem localização lateral.

O controlador aplica:
- confirmação inicial de 600 ms;
- permanência de 2500 ms antes de declarar ausência;
- estado de saúde separado, com amostra considerada stale após 1500 ms;
- retorno de presença durante a janela de ausência cancela a limpeza;
- quadro inválido não é interpretado como ambiente vazio.

Os tempos são valores iniciais de software, não parâmetros finais do radar. Ajustar somente após ensaios com o sensor instalado no barril. A perda de dados gera falha de sensor; não deve apagar silenciosamente a última presença nem comandar tração.

## 5. Máquina de estados da presença

| Estado | Significado | Próximo comportamento |
|---|---|---|
| Absent | Sem presença confirmada | Primeira amostra positiva inicia candidato |
| Candidate | Presença ainda em validação | Confirmar após tempo mínimo ou cancelar se sumir |
| Present | Presença confirmada | Publicar um evento de entrada |
| Clearing | Amostras válidas indicam ausência | Manter presença durante histerese; retorno cancela limpeza |

As transições Detected e Cleared são consumidas pela camada de aplicação. O módulo não chama câmera, servo, buzzer ou motor diretamente.

## 6. Prioridades e agendamento

Ordem conceitual de prioridade:
1. Emergência física e supervisor de segurança.
2. Controle de tração, watchdog, encoders e anticolisão.
3. Leitura de sensores com timeout.
4. Coordenação de presença, câmera e Pan-Tilt.
5. Interação, telemetria e diagnóstico.

A ordem é de criticidade, não uma prescrição de prioridades FreeRTOS. O scheduler/tarefas só serão definidos após escolher framework, frequência de controle e periféricos. Nenhum delay() ou leitura bloqueante pode residir no ciclo crítico de tração.

## 7. Limites de segurança

- Radar HLK-LD2410C detecta presença humana; não é anticolisão e não mede obstáculos com segurança.
- O radar não fornece direção angular esquerda/direita; a câmera deverá localizar a pessoa no quadro.
- ESP32-CAM não pode emitir comandos de tração nem contornar o supervisor.
- Pan-Tilt deve ter limites mecânicos/soft limits e falha de comunicação tratada sem afetar a tração.
- O buzzer é apenas feedback, nunca substitui a emergência física.
- A parada física deve cortar a habilitação/energia da tração sem depender do firmware.
- Falha ou stale de sensor crítico de navegação/anticolisão deve levar a estado seguro; falha do radar de presença apenas desativa atenção baseada nesse sensor.

## 8. Dependências que bloqueiam o firmware de hardware

Antes de integrar drivers e gerar uma imagem para a placa, registrar:
- modelo/revisão exatos do ESP32 principal e módulo ESP32-CAM;
- framework e versão (Arduino-ESP32 ou ESP-IDF);
- pinagem completa e conflitos de boot/flash;
- driver de motor, motores, encoders e corrente de bloqueio;
- modelo de servo/Pan-Tilt e fonte separada;
- fonte 5 V do HLK-LD2410C e estratégia de terra/ruído;
- protocolo de vídeo/comandos da ESP32-CAM;
- circuito de emergência, anticolisão e medição de bateria.

Sem esses dados, gerar um firmware integrado exigiria inventar pinos, drivers e limites elétricos. Esta fase cria contratos portáteis e testes de lógica, não uma imagem pronta para gravar.

## 9. Testes automatizados e validação

Os testes host-side do PresenceController cobrem confirmação temporal, detecção transitória, atraso de ausência, cancelamento da ausência, quadro inválido, sensor stale, distância como telemetria e rollover de millis().

O workflow GitHub Actions compila com C++11, -Wall -Wextra -Werror -pedantic e executa os testes de interação e presença.

CI host-side: GitHub Actions run #23 no commit `7c6e0f70e91018550d291af1b0e12a1ee70808ff` concluiu com sucesso; compilação e execução dos testes de interação e presença aprovadas. Isso não valida hardware.

Ainda pendente:
- parser UART real e testes com quadros gravados do HLK-LD2410C;
- compilação para a placa física;
- ensaio elétrico, mecânico, RF, vibração e autonomia;
- integração de câmera, visão e Pan-Tilt.

Nenhum teste físico é declarado concluído nesta etapa.
