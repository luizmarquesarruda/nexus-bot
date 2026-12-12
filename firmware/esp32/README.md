# Firmware ESP32 principal

O ESP32 convencional é a autoridade local de movimento e segurança. A ESP32-CAM é independente e não controla tração.

## Implementado
- `src/interaction/InteractionController.h/.cpp`: núcleo C++11 portátil de eventos e feedback não bloqueante.
- `src/presence/PresenceController.h/.cpp`: filtro temporal C++11 para presença, ausência com histerese e amostra stale.
- Testes host-side em `tests/firmware/`.

InteractionController usa interface abstrata `BuzzerOutput` e não controla motores. PresenceController recebe observações normalizadas; não faz parsing UART. Ambos são independentes de Arduino-ESP32/ESP-IDF.

## Ainda não implementado
- Inicialização de placa/HAL, NexusApp e SafetySupervisor.
- Transporte UART/parser do **Hi-Link HLK-LD2410C Human Presence Radar 24 GHz**.
- Emergência física, watchdog, intertravamentos, tração, encoders e anticolisão.
- GPS, PN532/NFC, sensores ambientais e monitoramento de bateria.
- Adaptador PWM/LEDC do buzzer.
- CameraLink, protocolo ESP32-CAM e PanTiltController.

## Segurança
Motores desabilitados no boot; emergência física independente; nenhum evento de radar/NFC/câmera/rede/buzzer autoriza movimento; radar não é anticolisão; perda de comunicação/reset leva a estado seguro; sem retomada automática. Buzzer nunca substitui emergência.

## CI e validação
Workflow `.github/workflows/interaction-host-tests.yml` compila C++11 com warnings como erros e executa os testes de interação e presença. Run #23 está registrado como **success** no diário. Isso valida apenas os módulos host-side incluídos no workflow.

- [x] Núcleos portáteis e testes host-side.
- [ ] Framework/versão e modelo exato da placa.
- [ ] Pinagem e esquema elétrico.
- [ ] Parser UART testado com quadros documentados/capturados.
- [ ] Firmware completo compilado para a placa.
- [ ] Integração e ensaios físicos.

Não existe firmware completo pronto para gravar. Tudo que não foi testado na placa real permanece **não validado**.
