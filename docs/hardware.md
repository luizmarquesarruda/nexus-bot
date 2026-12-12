# Hardware — requisitos e seleção preliminar

Este documento distingue arquitetura aprovada, candidatos e itens pendentes. Inclusão na BOM não autoriza compra automática.

## Controladores
| Bloco | Definição | Estado |
|---|---|---|
| MCU principal | Um ESP32 convencional | Aprovado; modelo exato pendente |
| Câmera | Uma ESP32-CAM independente | Aprovada; variante/protocolo pendentes |
| ESP32 Mini auxiliares | Não usar na V1 | Fora de escopo |
| Segundo ESP32 | Só com limitação demonstrada | Não previsto |

## Periféricos previstos
| Subsistema | Candidato/interface | Observação |
|---|---|---|
| Presença | Hi-Link HLK-LD2410C, UART; GPIO OUT opcional | Presença/atenção, não anticolisão |
| Visão | ESP32-CAM | Sem autoridade de tração |
| Orientação | Um Pan-Tilt | Câmera apenas; radar fixo |
| GPS | GNSS com antena, UART | Uso externo |
| NFC | PN532, SPI ou I²C | Checkpoints |
| Ambiente | Sensores I²C/GPIO | Selecionar conforme necessidade |
| Odometria | Encoders | Velocidade/deslocamento |
| Anticolisão | Sensor(es) de distância e bumpers | No ESP32 principal |
| Som | Buzzer piezo passivo | Sem voz |
| Energia | Bateria, BMS, fusível, DC-DC e medição | Dimensionar após cargas |

## Mobilidade
Rodas inferiores em corpo cilíndrico. Não selecionar motores, rodas, driver ou bateria antes de medir espaço interno, massa, centro de gravidade, piso, velocidade, inclinação e corrente de bloqueio dos motores. Driver deve suportar corrente de bloqueio e dissipação, não apenas corrente nominal.

## Seleção e compra
Verificar modelo/revisão, datasheet, pinout, níveis lógicos, corrente de pico, dimensões, conectores, procedência, estoque e custo final com frete/tributos. Não confiar apenas em título genérico de marketplace.

Placas, sensores finais, motores, driver, bateria, proteção, estrutura e pinagem permanecem pendentes. Nenhuma validação física é declarada.
