# Arquitetura elétrica preliminar

**Status:** requisitos conceituais definidos; não é esquema pronto para montagem. Tensões, correntes, bitolas, fusíveis e componentes dependem da seleção/medição do hardware real.

## Domínios de alimentação
1. **Tração:** bateria → fusível → circuito de corte de emergência → driver de motores.
2. **Lógica:** DC-DC regulado para ESP32 principal e sensores.
3. **Câmera:** alimentação regulada/filtrada conforme ESP32-CAM selecionada.
4. **Servos:** fonte dedicada para corrente de pico/stall; não alimentar pelo regulador da placa.
5. **Radar:** Hi-Link HLK-LD2410C em 5 V regulados, fonte com capacidade superior a 200 mA conforme referência; UART/GPIO 3,3 V. Confirmar revisão recebida.

O ESP32 não fornece corrente de motor, servo ou carga desconhecida. Planejar GND comum quando exigido, mantendo retornos de corrente dos motores fora de caminhos sensíveis.

## Proteções
- BMS compatível com química, número de células e corrente.
- Fusível próximo à bateria, dimensionado por corrente/cabos.
- Chave geral acessível e emergência física independente do firmware.
- Proteção contra inversão, curto e transientes.
- DC-DC com margem térmica/de corrente; desacoplamento local.
- Cabos/conectores dimensionados para corrente e vibração.
- Fixação da bateria e proteção de condutores.

## Estados seguros
Boot com driver desabilitado; perda de comando/heartbeat provoca parada local após timeout; reset/reconexão não restaura movimento; falha crítica de anticolisão/encoder leva a estado seguro; falha do radar desativa apenas atenção; emergência corta tração em hardware.

## Buzzer
Piezo passivo compatível com circuito; conferir corrente/tensão. Usar transistor/MOSFET se necessário. Não ligar buzzer desconhecido diretamente ao GPIO.

## Checklist
- [ ] Polaridade, tensão, continuidade e ausência de curto verificadas.
- [ ] Fusível e chave instalados.
- [ ] Fontes testadas com carga fictícia e limite de corrente.
- [ ] Driver testado inicialmente sem motores.
- [ ] Emergência testada sem firmware.
- [ ] Temperatura monitorada.
- [ ] Primeiro teste de motores com rodas suspensas.
- [ ] Chicotes presos e afastados de partes móveis.

Não dimensionar bateria, fusível, bitola, conversores ou autonomia por estimativa genérica. Medir correntes de pico e consumo por estado antes de fechar o projeto.
