# Requisitos do NEXUS BOT — V1

## Objetivo
Robô móvel compacto, em corpo cilíndrico baseado em barril de 5 litros, rodas inferiores, percepção de obstáculos e presença humana, câmera orientável e feedback por buzzer.

## Requisitos funcionais
| ID | Requisito | Prioridade | Estado |
|---|---|---|---|
| FR-01 | Um ESP32 convencional como controlador principal | Obrigatório | Aprovado |
| FR-02 | ESP32-CAM independente para vídeo, sem controle de tração | Obrigatório | Aprovado |
| FR-03 | Locomoção por rodas inferiores | Obrigatório | Aprovado; mecânica pendente |
| FR-04 | Emergência física corta tração sem depender do software | Crítico | Circuito pendente |
| FR-05 | Sensores anticolisão no ESP32 principal | Crítico | Seleção pendente |
| FR-06 | Encoders para velocidade/deslocamento | Alto | Seleção pendente |
| FR-07 | GPS para referência externa | Médio | Pendente |
| FR-08 | NFC para checkpoints/identificação | Médio | Pendente |
| FR-09 | Hi-Link HLK-LD2410C para presença/atenção | Médio | Integração pendente |
| FR-10 | Visão localiza pessoa; um Pan-Tilt orienta câmera | Médio | Não validado |
| FR-11 | Buzzer passivo com padrões próprios | Médio | Lógica host-side implementada; ligação pendente |
| FR-12 | Monitoramento de bateria | Alto | Circuito pendente |
| FR-13 | Diagnóstico e estado seguro | Crítico | Implementação pendente |

## Requisitos não funcionais
- Segurança de movimento local, independente de rede, câmera, GPS, NFC ou radar de presença.
- Tração desabilitada no boot; reset/timeout leva a estado seguro; sem retomada automática.
- Dados de sensores devem ser validados, temporizados e descartados quando antigos.
- Controle crítico não pode bloquear por vídeo, logs, buzzer ou sensores lentos.
- Domínios de alimentação dimensionados e protegidos.
- Módulos testáveis e interfaces explícitas.
- Nenhum alcance, autonomia, corrente ou desempenho sem medição.

## Fora do escopo V1
Orange Pi/Raspberry Pi, IA/LLM embarcada, reconhecimento de fala, microfone, alto-falante, voz falada, conversação, ESP32 Mini auxiliares e segundo controlador adicional. Navegação autônoma avançada não é requisito até segurança, odometria e sensores estarem validados.

## Critérios de aceite do sistema
Esquema revisado; emergência física aprovada; boot seguro/watchdog/timeout; anticolisão testada; tração e encoders calibrados; falhas de sensores isoladas; câmera/Pan-Tilt sem bloquear controle; radar testado na janela e sob vibração; consumo/temperatura/autonomia medidos; versão e evidências documentadas. Estes são critérios futuros, não testes concluídos.
