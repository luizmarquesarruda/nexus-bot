# Estratégia de testes — NEXUS BOT

## Testes automatizados host-side
- InteractionController: fila limitada, prioridade, preempção, TTL, timestamp futuro, rollover, deduplicação, mute, origem/prioridade inválidas e overflow.
- PresenceController: confirmação temporal, detecção transitória, histerese de ausência, retorno durante limpeza, quadro inválido, sensor stale, distância apenas como telemetria e rollover.
- Parser UART do radar: ainda não implementado; criar fixtures somente a partir do manual correto ou capturas reais identificadas.
- Testes futuros de protocolo: mensagens parciais, inválidas, expiradas, repetidas e recuperação após falha.

## Estado do CI
O workflow interaction-host-tests.yml compila C++11 com -Wall -Wextra -Werror -pedantic e executa interação e presença. Run #23 está registrado como success. Isso é validação host-side apenas.

## Testes em bancada
- Boot com motores desabilitados.
- STOP e emergência física independente.
- Timeout durante movimento e sem retomada após reconexão.
- Bumper, sensores de distância, encoders e controle de velocidade.
- Buzzer com adaptador PWM/LEDC após selecionar placa/GPIO.
- Radar com quadro real, presença/ausência, janela do barril e ensaios de vibração.
- ESP32-CAM, stream, Pan-Tilt e limites mecânicos.
- Fonte, consumo, ruído, temperatura e autonomia.

## Testes integrados
- Perda de GPS, NFC, câmera, radar ou buzzer sem comprometer emergência.
- Ruído de motores na alimentação lógica e barramentos.
- Recuperação após falha sem retomada involuntária.
- Feedback/telemetria sem atrasar controle de tração.
- Vibração, estabilidade e ciclos repetidos.

## Critério de aceite
Nenhum teste é aprovado sem execução e registro. Host-side não substitui build na placa, teste elétrico ou ensaio físico. Itens não executados permanecem **não validados**.
