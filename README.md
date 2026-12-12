# NEXUS BOT

Robô móvel compacto, com controle embarcado por microcontrolador e câmera independente. A V1 prioriza movimento confiável, segurança física, identificação de pontos por NFC e localização externa por GPS quando houver céu aberto.

O corpo será cilíndrico e a locomoção será exclusivamente por rodas na parte inferior. As dimensões internas ainda precisam ser medidas; motores, rodas, bateria e estrutura não estão dimensionados.

## Arquitetura V1 aprovada

- **1 ESP32 convencional principal:** motores, encoders, sensores anticolisão, emergência, GPS, NFC, sensores ambientais, Pan-Tilt da câmera, bateria e coordenação.
- **1 ESP32-CAM independente:** captura e transmissão de vídeo. Não controla motores nem funções de segurança.
- **Sem IA embarcada e sem Orange Pi** na V1.
- **Sem três ESP32 Mini:** GPS, NFC e sensores ambientais serão conectados ao ESP32 principal.
- Um segundo ESP32 convencional só será considerado se testes demonstrarem uma limitação concreta de GPIO, processamento, barramentos ou distribuição física.
- Um único Pan-Tilt para a câmera.
- Buzzer piezo passivo com padrões sonoros próprios; sem alto-falante ou voz falada.

## Estado do projeto

- [x] Arquitetura V1 simplificada aprovada e registrada.
- [x] Controlador principal único ESP32 definido.
- [x] ESP32-CAM independente definida para vídeo.
- [x] Núcleo de interação por eventos e feedback não bloqueante criado.
- [x] Testes host-side para o núcleo de interação escritos.
- [x] Workflow GitHub Actions criado para compilar e executar os testes host-side.
- [x] Executar os testes host-side no GitHub Actions; execução registrada com sucesso no commit de 2026-12-11.
- [ ] Selecionar modelos exatos das placas e módulos.
- [ ] Medir o interior do corpo e definir massa/centro de gravidade.
- [ ] Dimensionar motores, rodas, driver e bateria.
- [ ] Definir pinagem, barramentos e alimentação.
- [ ] Implementar o restante do firmware do ESP32 principal.
- [ ] Integrar adaptador físico do buzzer e eventos reais.
- [ ] Integrar e testar GPS, NFC, sensores ambientais, radar HLK-LD2410C e Pan-Tilt.
- [ ] Validar radar HLK-LD2410C com janela do barril, vibração e movimento.
- [ ] Validar vídeo e coexistência com o controlador principal.
- [ ] Executar testes de segurança, consumo, interferência e autonomia.

## Estudos e decisões

- [Estudo de aproveitamento do M5Stack StackChan](docs/estudo-stackchan.md): padrões de interação, eventos e feedback pelo buzzer.
- [Estudo do RuView](docs/estudo-ruview.md): CSI/Wi-Fi sensing, compatibilidade, limitações e decisão de não integrar à V1.
- [Módulo de presença do firmware](firmware/esp32/src/presence/): filtro temporal e testes host-side do radar HLK-LD2410C.
- [Módulo de interação do firmware](firmware/esp32/src/interaction/README.md): contrato técnico, integração e testes.
- [Arquitetura do firmware ESP32](docs/arquitetura-firmware-esp32.md): organização modular, fluxo de presença, limites de segurança e etapas pendentes.
- [Estudo do radar HLK-LD2410C](docs/estudo-hlk-ld2410c.md): detecção de presença, integração UART/GPIO, montagem RF, limites e validação.
- [Lista de compras](docs/lista-de-compras.md): BOM por subsistema, preços consultados e pendências.

## Princípios de engenharia

1. A parada de emergência deve desabilitar fisicamente a tração e não depender de rede ou software de alto nível.
2. Sensores anticolisão ficam ligados ao ESP32 principal.
3. Falha de GPS, NFC ou câmera não pode impedir a parada segura.
4. Não adicionar microcontroladores sem necessidade demonstrada por testes.
5. Separar e dimensionar a alimentação de motores, servos e lógica.
6. Não assumir dimensões, correntes, autonomia ou compatibilidade sem medição.
7. Recursos sem teste físico devem ser identificados como **não validados**.

Consulte [o diário de bordo](docs/diario-de-bordo.md) para decisões cronológicas e [a arquitetura](docs/arquitetura.md) para responsabilidades dos módulos.
