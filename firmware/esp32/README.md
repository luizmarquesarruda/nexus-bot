# Firmware ESP32

Firmware do controlador embarcado do NEXUS BOT.

## Responsabilidades do controlador principal

- Controle dos motores via driver externo.
- Leitura de sensores e encoders.
- Watchdog e parada segura por timeout.
- Sensores anticolisão e estado seguro.
- Coordenação de GPS, NFC, sensores ambientais, radar HLK-LD2410C e Pan-Tilt.
- Monitoramento de bateria e diagnóstico.
- Feedback pelo buzzer piezo passivo.

## Módulos implementados

- `src/interaction/InteractionController.h/.cpp`: núcleo portátil C++11 de eventos e feedback não bloqueante.
- `src/presence/PresenceController.h/.cpp`: filtro temporal portátil C++11 para presença confirmada, ausência com histerese e detecção de amostra stale.
- `tests/firmware/interaction_controller_test.cpp`: testes host-side da camada de interação.
- `tests/firmware/presence_controller_test.cpp`: testes host-side do filtro de presença.

O módulo de interação não depende de Arduino-ESP32 ou ESP-IDF e não tem acesso ao driver de motores. O hardware é abstraído pela interface `BuzzerOutput`. O controlador de presença recebe observações normalizadas; ele não faz parsing UART e não chama câmera, servo, buzzer ou motores.

## Próximos módulos previstos

- Transporte UART e parser de quadros do Hi-Link HLK-LD2410C.
- Orquestrador NexusApp e roteamento de eventos.
- Supervisor de segurança e integração do corte físico.
- Controle de tração, encoders e anticolisão.
- Integração da ESP32-CAM, protocolo de vídeo e Pan-Tilt.
- GPS, PN532/NFC, energia e diagnóstico.

## Regras de segurança

- Motores iniciam desabilitados.
- O circuito físico de emergência e a lógica anticolisão permanecem independentes dos módulos de interação/presença.
- Nenhum evento de radar, NFC, câmera, rede ou buzzer autoriza movimento.
- Perda de comunicação deve levar o controlador de movimento ao estado seguro.
- Não retomar movimento automaticamente após reconexão.
- O radar HLK-LD2410C não é sensor anticolisão e não deve controlar a tração.
- O buzzer não é um alarme de segurança substituto; o corte físico da tração deve ocorrer antes e independentemente do feedback sonoro.

## Estado de validação

- [x] Núcleo de interação portátil escrito.
- [x] Filtro temporal de presença portátil escrito.
- [x] Testes host-side dos dois módulos escritos.
- [ ] CI após a inclusão dos testes de presença.
- [ ] Framework, modelo exato de ESP32, pinagem e buzzer selecionados.
- [ ] Transporte UART/parser real do HLK-LD2410C implementado e testado com quadros reais.
- [ ] Adaptador PWM/LEDC implementado.
- [ ] Integração com eventos reais de sensores, câmera e atuadores.
- [ ] Compilação para a placa e ensaio físico.

Não existe ainda um firmware completo pronto para gravar. Tudo que não foi executado na placa real permanece **não validado**.
