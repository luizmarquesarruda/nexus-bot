# Plano de testes e validação — NEXUS BOT

## Regras
Registrar hardware/revisão, firmware, instrumentos, condições, data e resultado. Não marcar teste sem execução. Teste host-side não substitui placa física. Começar com fonte limitada, motores desconectados e depois rodas suspensas.

| ID | Área | Teste | Critério | Estado |
|---|---|---|---|---|
| T-001 | Host | Interação C++11 | Build/execução sem falha | CI #23 success |
| T-002 | Host | PresenceController C++11 | Build/execução sem falha | CI #23 success |
| T-003 | Firmware | Build para placa exata | Sem erro e placa identificada | Pendente |
| T-004 | Boot | Reset com driver conectado | Tração desabilitada | Pendente |
| T-005 | Emergência | Acionar corte físico | Corta tração sem firmware | Pendente |
| T-006 | Comunicação | Perder heartbeat em movimento | Parada local no timeout | Pendente |
| T-007 | Recuperação | Reconectar após falha | Sem retomada automática | Pendente |
| T-008 | Tração | Motor com rodas suspensas | Sentido/PWM/corrente adequados | Pendente |
| T-009 | Encoders | Pulsos/volta e direção | Contagem consistente | Pendente |
| T-010 | Anticolisão | Obstáculos em ângulos/distâncias | Parada conforme zona definida | Pendente |
| T-011 | Sensor | Desconectar sensor crítico | Estado seguro e diagnóstico | Pendente |
| T-012 | Radar | Parser com quadros reais/documentados | Bons aceitos; inválidos rejeitados | Pendente |
| T-013 | Radar | Presença/movimento/ausência | Filtro calibrado | Pendente |
| T-014 | Radar | Janela frontal no barril | Desempenho aceitável | Pendente |
| T-015 | Radar | Vibração/motores/servos | Falsos positivos controlados | Pendente |
| T-016 | Câmera | Stream e reconexão | Estável sem bloquear controle | Pendente |
| T-017 | Pan-Tilt | Limites e ciclos | Sem colisão ou tração de cabo | Pendente |
| T-018 | Energia | Corrente por estado | Orçamento com margem | Pendente |
| T-019 | Térmico | Operação contínua | Dentro dos limites | Pendente |
| T-020 | Autonomia | Ciclo representativo | Duração medida/repetível | Pendente |
| T-021 | Mecânica | Vibração/estabilidade | Sem soltura/tombamento | Pendente |
| T-022 | Integrado | Falha de periféricos | Emergência permanece funcional | Pendente |

## Evidências
Logs de CI/serial, fotos da montagem e identificação das placas, esquema elétrico, medições de tensão/corrente/temperatura, vídeos de ensaio quando úteis e tabela de condições/resultados/correções.

## Liberação
Não considerar pronto para operação autônoma antes de aprovar emergência, anticolisão, timeout, recuperação, estabilidade, temperatura e autonomia. CI host-side não aprova o sistema físico.
