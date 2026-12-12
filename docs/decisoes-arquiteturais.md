# Registro de decisões arquiteturais (ADR)

As decisões abaixo representam a V1 vigente. O diário de bordo contém a cronologia integral.

## ADR-001 — Controlador embarcado único
Um ESP32 convencional controla sensores, segurança e tração. Não usar ESP32 Mini auxiliares sem evidência de falta de GPIO, processamento, barramento ou necessidade de distribuição física.

## ADR-002 — ESP32-CAM independente
Uma ESP32-CAM separada cuida exclusivamente de captura/transmissão de vídeo. Não controla motores nem emergência.

## ADR-003 — Sem SBC/IA na V1
Orange Pi, Raspberry Pi, LLM, IA embarcada e serviço assistant ficam fora da V1 por simplificação, custo e energia. Planos antigos de Orange Pi no diário são históricos e foram superados.

## ADR-004 — Segurança local e emergência física
ESP32 valida movimento; emergência corta fisicamente a tração sem depender do firmware. Nenhum sensor não crítico ou interface externa pode autorizar movimento.

## ADR-005 — Presença separada de anticolisão
Hi-Link HLK-LD2410C é radar de presença/atenção, não anticolisão. Não fornece direção angular. Liga ao ESP32 principal; parser aguarda confirmação do manual/revisão física.

## ADR-006 — Câmera orientada por visão
Radar fica fixo; um único Pan-Tilt orienta a câmera após localização visual da pessoa. Posição visual e estabilidade ainda não validadas.

## ADR-007 — Feedback sonoro simples
Buzzer piezo passivo, sem alto-falante, microfone ou voz falada na V1. Buzzer não substitui emergência.

## ADR-008 — Firmware modular e testável
Contratos C++11 portáteis e testes host-side antes dos drivers específicos. InteractionController e PresenceController implementados; firmware completo não existe.

## ADR-009 — Hardware após medição
Não dimensionar motores, driver, bateria, fusível ou estrutura antes de medidas e correntes reais. R$ 800 é meta histórica, não orçamento fechado.

## ADR-010 — RuView fora da V1
CSI/Wi-Fi sensing do RuView permanece pesquisa futura; exige hardware CSI e host adicionais e não substitui anticolisão.
