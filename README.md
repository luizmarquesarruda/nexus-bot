# NEXUS BOT

Robô móvel compacto, de corpo cilíndrico baseado em barril de 5 litros, com locomoção por rodas inferiores. A V1 é embarcada: um ESP32 convencional coordena o robô e uma ESP32-CAM independente fornece vídeo.

> **Estado geral:** arquitetura conceitual aprovada; implementação parcial de software; hardware, dimensões, energia, pinagem, mobilidade e integração física ainda não validados.

## Decisões vigentes da V1
- Um ESP32 convencional como controlador principal e autoridade local de movimento/segurança.
- Uma ESP32-CAM independente, dedicada à captura/transmissão de vídeo; não controla tração.
- Radar fixo **Hi-Link HLK-LD2410C Human Presence Radar 24 GHz**, ligado ao ESP32 principal, para presença/atenção; não é anticolisão e não fornece direção angular.
- Um único Pan-Tilt orienta a câmera; radar fixo no corpo.
- Rodas inferiores; sem pernas laterais.
- Buzzer piezo passivo como única saída sonora. Sem microfone, alto-falante, voz falada ou conversação na V1.
- Sem Orange Pi, Raspberry Pi, LLM, IA embarcada ou ESP32 Mini auxiliares na V1.
- Emergência física independente; sensores anticolisão no ESP32 principal.

## Estado de implementação
- [x] Arquitetura geral e limites de segurança documentados.
- [x] Núcleo portátil C++11 de interação por eventos.
- [x] Filtro temporal portátil C++11 de presença.
- [x] Testes host-side dos dois módulos.
- [x] GitHub Actions para compilar/executar testes host-side; run #23 registrado como success.
- [ ] Selecionar modelos/revisões exatos das placas.
- [ ] Medir interior do barril, massa e centro de gravidade.
- [ ] Fechar motores, rodas, driver, bateria e conversores.
- [ ] Definir circuito de emergência, pinagem e framework.
- [ ] Implementar parser UART real do HLK-LD2410C com base no manual da unidade.
- [ ] Implementar supervisor, tração, encoders e anticolisão.
- [ ] Integrar buzzer físico, ESP32-CAM, vídeo e Pan-Tilt.
- [ ] Ensaiar RF, vibração, ruído, temperatura, consumo, autonomia e segurança.

## Documentação
Consulte o [índice documental](docs/README.md). Documentos centrais: [Estado atual](docs/estado-atual.md), [Requisitos](docs/requisitos.md), [Arquitetura](docs/arquitetura.md), [Firmware](docs/arquitetura-firmware-esp32.md), [Hardware](docs/hardware.md), [Mecânica](docs/mecanica.md), [Elétrica](docs/eletrica.md), [Segurança](docs/seguranca.md), [Integração](docs/integracao.md), [Plano de testes](docs/plano-de-testes.md), [Lista de compras](docs/lista-de-compras.md) e [Diário de bordo](docs/diario-de-bordo.md).

## Princípios
1. Emergência corta fisicamente a tração, sem depender de rede, câmera ou firmware de alto nível.
2. ESP32 valida localmente todos os comandos de movimento.
3. Falhas de radar, câmera, GPS, NFC, buzzer ou comunicação não neutralizam a emergência.
4. Dados inválidos/incompletos/antigos não autorizam ação.
5. Motores iniciam desabilitados; após reset/timeout/reconexão não há retomada automática.
6. Alimentações de motores, servos e lógica são dimensionadas separadamente.
7. Não presumir pinagem, corrente, autonomia ou compatibilidade sem medição.
8. Teste host-side não equivale a build na placa nem validação física.
9. Tudo que não foi ensaiado no hardware real permanece **não validado**.

Meta histórica de orçamento: R$ 800. Não há custo total confiável enquanto motores, bateria, driver, estrutura, proteção e frete não estiverem definidos.
