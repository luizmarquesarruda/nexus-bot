# Estudo de aproveitamento do StackChan no NEXUS BOT

**Data:** 2026-12-11  
**Referência principal:** [M5Stack/StackChan](https://github.com/m5stack/StackChan)  
**Documentação de hardware:** https://docs.m5stack.com/en/StackChan  
**Status:** núcleo de interação implementado em C++11 portátil; testes host-side executados no CI #23 com sucesso; integração física não validada.

## 1. Objetivo

Aproveitar padrões de projeto do StackChan — interação expressiva, eventos, sensores, telemetria e separação de responsabilidades — sem copiar sua placa CoreS3, seu corpo, seus servos ou sua arquitetura de IA.

A arquitetura vigente do NEXUS BOT permanece soberana: um ESP32 convencional controla o robô; um ESP32-CAM independente cuida exclusivamente do vídeo. Não adicionar Orange Pi, IA embarcada, microfones, alto-falante, voz falada ou placas auxiliares na V1. O buzzer piezo passivo continua sendo a única saída sonora aprovada.

## 2. O que aproveitar

| Recurso/padrão do StackChan | Adaptação para o NEXUS BOT | Decisão |
|---|---|---|
| Expressões e personalidade | Criar estados de comportamento e padrões curtos de buzzer: inicialização, pronto, atenção, obstáculo, checkpoint NFC, bateria baixa e falha | **Aproveitar**, respeitando buzzer passivo |
| Animações e feedback | Usar sinais sonoros não bloqueantes; LED de status simples somente se já houver componente/GPIO e orçamento disponíveis | **Aproveitar parcialmente**; LED depende de validação |
| Arquitetura orientada a eventos | Padronizar eventos internos com origem, tipo, timestamp, validade e prioridade | **Aproveitar** |
| Sensores de toque/proximidade | Priorizar sensores anticolisão já previstos; não adicionar touch panel dedicado | **Não copiar hardware** |
| IMU e percepção de movimento | Considerar IMU apenas se a navegação/estabilidade exigir e houver orçamento, GPIO/I²C e benefício medido | **Futuro condicionado** |
| NFC | Usar o leitor NFC já previsto para identificar checkpoints e disparar eventos/contextos locais | **Aproveitar**, sem tratar NFC como localização contínua |
| Medição de bateria | Telemetria de tensão/estado de energia com sensor apropriado, filtragem e limites de alerta | **Aproveitar** dentro do circuito já planejado |
| BLE/Wi-Fi e controle remoto | Canal futuro de diagnóstico/configuração; jamais caminho de segurança ou comando de tração sem protocolo autenticado, expiração e validação local | **Futuro condicionado** |
| OTA | Atualização futura somente com imagem assinada/verificada, rollback e modo seguro; não implementar antes de boot e recuperação confiáveis | **Futuro condicionado** |
| Câmera e visão | Manter ESP32-CAM isolada; eventos de câmera podem informar o operador, mas não comandar diretamente motores nem emergência | **Manter arquitetura atual** |
| Voz/AI Agent | Não compatível com as decisões atuais de custo e hardware | **Descartado na V1** |

## 3. Arquitetura proposta de interação

Adicionar ao firmware do ESP32 principal um módulo leve `interaction` ou `behavior_feedback`, sem acesso direto ao driver de motores.

Responsabilidades:
- Receber eventos publicados por segurança, energia, NFC, navegação e diagnóstico.
- Traduzir eventos em padrões de buzzer previamente definidos.
- Aplicar prioridade, intervalo mínimo entre alertas e deduplicação.
- Executar padrões por máquina de estados/timers não bloqueantes; nunca usar delays longos.
- Permitir silenciar alertas não críticos, sem silenciar alarmes de segurança definidos.
- Registrar o evento e o motivo do feedback para diagnóstico.

Interface conceitual:
- `publishEvent(type, source, timestamp, severity, payload)`
- `requestFeedback(patternId, priority)`
- `cancelFeedback(patternId)`

Os nomes são proposta de interface, não funções já implementadas. O módulo não pode alterar PWM de tração, habilitação de motores, emergência ou limites de segurança.

## 4. Catálogo inicial de feedback

| Evento | Padrão proposto | Prioridade |
|---|---|---|
| Inicialização concluída | Dois bipes curtos | Baixa |
| Sistema pronto | Um bipe curto | Baixa |
| Checkpoint NFC reconhecido | Dois bipes curtos distintos do pronto | Média |
| Obstáculo detectado | Sequência curta repetitiva enquanto persistir, com limite de frequência | Alta |
| Bateria em alerta | Três bipes espaçados, com repetição limitada | Alta |
| Falha de sensor/periférico | Padrão de erro distinto e registro de diagnóstico | Média/alta |
| Emergência acionada | Alerta dedicado, sem atrasar ou interferir no corte físico da tração | Crítica |

Os padrões devem ser definidos em frequências/durações depois de selecionar o buzzer e medir sua audibilidade. A tabela não é configuração elétrica validada. A parada de emergência sempre ocorre independentemente do buzzer.

## 5. Modelo de eventos

Cada evento deve conter:
- identificador/tipo estável;
- módulo de origem;
- timestamp monotônico;
- severidade/prioridade;
- validade (TTL) quando aplicável;
- dados mínimos necessários, sem payloads arbitrários;
- identificador de correlação para deduplicação.

Eventos com timestamp inválido, TTL expirado ou origem desconhecida devem ser descartados. Eventos de sensores críticos são tratados pelo módulo de segurança antes de qualquer feedback. A fila deve ter tamanho limitado e política explícita para overflow.

## 6. Segurança e limites

1. Emergência física e anticolisão continuam independentes da camada de personalidade.
2. Nenhum evento de câmera, NFC, rede ou feedback sonoro pode autorizar movimento.
3. Perda de rede, câmera, GPS, NFC ou módulo de interação não pode impedir a parada segura.
4. O feedback não pode bloquear o loop de controle nem ocupar tarefas críticas.
5. A comunicação sem fio, se adicionada no futuro, começa em leitura/diagnóstico; comandos remotos exigem autenticação, autorização, sequência, timeout e rejeição local.
6. OTA exige assinatura/verificação, partição/rollback compatível e procedimento de recuperação testado.
7. Não adicionar sensores, LEDs, servos, tela, microfones ou alto-falante sem justificar custo, GPIO, corrente e impacto na autonomia.

## 7. Plano de implementação incremental

**Etapa A — concluída documentalmente:** mapeamento, estados, eventos, riscos e critérios de aceitação registrados.

**Etapa B — código inicial criado:** `firmware/esp32/src/interaction/InteractionController.h/.cpp` implementa uma fila fixa de 8 eventos, prioridades, preempção, TTL, deduplicação por correlação, mute não crítico e padrões não bloqueantes através de uma interface abstrata de buzzer. Testes host-side foram escritos em `tests/firmware/interaction_controller_test.cpp`; execução/compilação ainda pendente.

**Etapa C — próxima:** integrar primeiro eventos de inicialização, diagnóstico e NFC; depois alertas de bateria e obstáculos. Confirmar que os eventos não atrasam o controle de tração.

**Etapa D — validação física:** medir corrente, audibilidade, frequência de alertas, comportamento sob carga, ruído elétrico e efeito na autonomia.

**Etapa E — expansão opcional:** avaliar LED de status, IMU adicional, telemetria BLE/Wi-Fi e OTA somente com evidência de necessidade e aprovação da arquitetura.

## 8. Critérios de aceitação

- Nenhuma alteração na arquitetura de dois módulos (ESP32 principal + ESP32-CAM).
- Nenhuma dependência de rede para segurança ou locomoção.
- Nenhuma chamada bloqueante no caminho de controle.
- Eventos duplicados/expirados são rejeitados.
- Overflow da fila não bloqueia o controlador e gera diagnóstico.
- Emergência e anticolisão continuam funcionando mesmo com feedback desabilitado ou travado.
- Testes unitários escritos cobrem prioridades, preempção, deduplicação, TTL, rollover, mute, validação de origem e overflow; executados no CI #23; não substituem ensaios físicos.
- Consumo e autonomia só são declarados após medição física.
- O adaptador físico PWM/LEDC ainda não foi implementado; placa, GPIO e buzzer não foram selecionados.
- Recursos não testados permanecem marcados como **não validados**.

## 9. Referências e licença

- StackChan: https://github.com/m5stack/StackChan
- Documentação oficial: https://docs.m5stack.com/en/StackChan
- StackChan BSP: https://github.com/m5stack/StackChan-BSP

Esta proposta usa o StackChan como referência arquitetural. Não copia código-fonte, bibliotecas ou arquivos de hardware. Antes de portar qualquer código no futuro, revisar a licença do repositório específico, dependências e avisos de atribuição.
