# Firmware ESP32

Firmware do controlador embarcado do NEXUS BOT.

## Responsabilidades do controlador principal

- Controle dos motores via driver externo.
- Leitura de sensores e encoders.
- Watchdog e parada segura por timeout.
- Sensores anticolisão e estado seguro.
- Coordenação de GPS, NFC, sensores ambientais e Pan-Tilt.
- Monitoramento de bateria e diagnóstico.
- Feedback pelo buzzer piezo passivo.

## Módulos existentes

- `src/interaction/InteractionController.h/.cpp`: núcleo portátil C++11 de eventos e feedback não bloqueante.
- `src/interaction/README.md`: contrato de integração, regras e comando de teste host-side.

O núcleo de interação não depende de Arduino-ESP32 ou ESP-IDF e não tem acesso ao driver de motores. O hardware é abstraído pela interface `BuzzerOutput`.

## Regras de segurança

- Motores iniciam desabilitados.
- O circuito físico de emergência e a lógica anticolisão permanecem independentes do módulo de interação.
- Nenhum evento de NFC, câmera, rede ou buzzer autoriza movimento.
- Perda de comunicação deve levar o controlador de movimento ao estado seguro.
- Não retomar movimento automaticamente após reconexão.
- O buzzer não é um alarme de segurança substituto; o corte físico da tração deve ocorrer antes e independentemente do feedback sonoro.

## Estado de validação

- [x] Núcleo de interação e scheduler não bloqueante escritos.
- [x] Testes host-side escritos; execução ainda pendente de ambiente de compilação.
- [ ] Framework, modelo exato de ESP32, pinagem e buzzer selecionados.
- [ ] Adaptador PWM/LEDC implementado.
- [ ] Integração com eventos reais de NFC, bateria, obstáculos e diagnóstico.
- [ ] Compilação para a placa e ensaio físico.

A implementação do restante do firmware ainda não foi iniciada. Tudo que não foi executado na placa real permanece **não validado**.
