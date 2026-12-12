# Estado atual do projeto — NEXUS BOT

**Revisão:** 2026-12-12  
**Branch:** `feat/stackchan-inspired-interaction`  
**PR:** #4, aberto, não mesclado.

## Arquitetura vigente

Robô móvel compacto, corpo cilíndrico baseado em barril de 5 litros, rodas na parte inferior. V1 embarcada com um ESP32 convencional como controlador principal e uma ESP32-CAM independente para vídeo. O ESP32 principal é a autoridade local de movimento e segurança; a câmera não controla tração.

Um radar fixo **Hi-Link HLK-LD2410C Human Presence Radar 24 GHz** fornece presença/atenção. Não é anticolisão e não fornece direção angular. Um único Pan-Tilt orienta a câmera após a pessoa ser localizada visualmente. Saída sonora: buzzer piezo passivo.

## Decisões que prevalecem

- Um ESP32 convencional principal + uma ESP32-CAM independente.
- Sem Orange Pi/Raspberry Pi, LLM, IA embarcada, microfone, alto-falante, voz falada ou conversação na V1.
- Sem ESP32 Mini auxiliares ou segundo microcontrolador sem necessidade comprovada.
- Um Pan-Tilt para a câmera; radar fixo no corpo.
- Rodas inferiores; sem pernas laterais.
- Emergência física independente; sensores anticolisão ligados ao ESP32 principal.
- Radar não comanda tração, frenagem ou emergência.
- Módulos de presença e interação não têm autoridade sobre motores.

## Implementado no repositório

1. `InteractionController`: fila fixa, prioridades, TTL, deduplicação, preempção e padrões não bloqueantes.
2. `PresenceController`: confirmação de presença 600 ms, histerese de ausência 2500 ms e saúde do sensor separada; amostra stale após 1500 ms. Valores provisórios, não calibrados em hardware.
3. Testes C++11 host-side dos dois módulos.
4. GitHub Actions para compilar/executar os testes. Run #23 registrado como success.

## Ainda não existe

Firmware completo para gravar; framework selecionado; placas/revisões exatas confirmadas; pinagem global; esquema elétrico final; circuito físico de emergência; parser UART real do radar; tração, encoders, anticolisão, supervisor; adaptador físico do buzzer; integração da câmera/Pan-Tilt; bateria, BMS, conversores e motores dimensionados; medidas do barril, massa e centro de gravidade; testes físicos de RF, vibração, ruído, autonomia, segurança ou mobilidade.

## Bloqueios para firmware físico

1. Modelo/revisão do ESP32 principal e ESP32-CAM.
2. Framework e versão.
3. Pinagem completa e conflitos de boot.
4. Manual/revisão do HLK-LD2410C adquirido, incluindo baud rate, quadro e pinout.
5. Motores, encoders, driver e corrente de bloqueio.
6. Emergência física e sensores anticolisão.
7. Servo/Pan-Tilt, fonte e geometria da câmera.

Esta página é a fonte de verdade do estado presente. O diário preserva histórico; decisões posteriores prevalecem sobre planos antigos.
