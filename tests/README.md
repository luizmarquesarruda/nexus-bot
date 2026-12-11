# Estratégia de testes

## Testes de software e firmware

- Núcleo de interação: fila limitada, prioridade, preempção, TTL, timestamp futuro, rollover do relógio, deduplicação, mute e origem/prioridade inválidas.
- Parser e validação de protocolos entre módulos, quando definidos.
- Máquinas de estado e tratamento de falhas.
- Expiração de comandos e recuperação segura.
- Validação de entradas de sensores e descarte de dados antigos.

## Testes de firmware em bancada

- Boot com motores desabilitados.
- STOP prioritário e parada física independente.
- Timeout de comandos durante movimento.
- Bumper e sensor de distância.
- Encoders e controle de velocidade.
- Buzzer passivo com adaptador PWM/LEDC, após confirmar GPIO e componente.
- Reinício do ESP32 sem retomada involuntária.

## Testes integrados

- Perda de GPS, NFC ou ESP32-CAM sem comprometer a parada segura.
- Ruído elétrico dos motores na alimentação lógica e nos barramentos.
- Recuperação após falha sem retomada automática do movimento.
- Temperatura e consumo sob carga contínua.
- Verificação de que feedback/telemetria não atrasam o loop de controle.

## Critério de aceite

Nenhum teste será marcado como aprovado sem execução e registro do resultado. Testes host-side não substituem compilação na placa, teste elétrico ou ensaio físico. Itens ainda não executados devem constar como **não validados**.
