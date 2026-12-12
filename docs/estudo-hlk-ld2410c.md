# Estudo de integração — HLK-LD2410C no NEXUS BOT

**Data:** 2026-12-12  
**Componente:** Hi-Link HLK-LD2410C — radar FMCW de presença humana 24 GHz  
**Status:** aprovado para protótipo documental e inclusão na lista; compra, integração elétrica, desempenho no barril e comportamento móvel ainda **não validados**.

## 1. Objetivo no NEXUS

Adicionar percepção de presença humana para acionar uma sequência de atenção:

1. O radar fixo detecta presença/micro movimento na zona frontal.
2. O ESP32 principal recebe o estado e, via UART, dados auxiliares de distância/zonas.
3. O ESP32 publica um evento de presença para a camada de interação, com deduplicação, tempo mínimo entre eventos e temporização de ausência.
4. A ESP32-CAM independente pode ser ativada/consultada para localizar visualmente a pessoa.
5. A visão estima a posição horizontal da pessoa no quadro e o único Pan-Tilt já previsto orienta a câmera.
6. O NEXUS fornece feedback permitido pela V1 (padrão de buzzer passivo); não cumprimenta repetidamente nem inicia movimento de tração apenas por presença.

O radar não identifica pessoas, não fornece direção angular esquerda/direita e não substitui câmera, anticolisão, bumpers ou emergência física. A direção visual deve vir da câmera, não de uma inferência do radar.

## 2. Especificações de referência

| Parâmetro | Especificação publicada |
|---|---|
| Fabricante/modelo | Shenzhen Hi-Link Electronic / HLK-LD2410C |
| Tecnologia | FMCW, 24–24,25 GHz |
| Alimentação | 5 V DC; fonte com capacidade superior a 200 mA |
| Corrente média | Aproximadamente 79 mA |
| Interface | UART e saída GPIO OUT |
| Nível lógico de sinal | 3,3 V |
| Alcance configurável | 0,75–6 m, conforme manual; planejar validação prática |
| Resolução de distância | 0,75 m por zona |
| Campo de detecção | Aproximadamente ±60° |
| Configuração | Bluetooth por ferramenta/app compatível |
| Temperatura de operação | -40 a +85 °C |

A distância real depende do alvo, sensibilidade, montagem, materiais à frente da antena e ambiente. Não usar alcance nominal como garantia.

## 3. Ligação proposta

- VCC do radar em 5 V regulados, com capacidade de corrente disponível superior a 200 mA conforme manual.
- GND comum ao ESP32.
- TX do radar para RX de uma UART livre do ESP32.
- RX do radar para TX da mesma UART, se a configuração por serial for necessária.
- OUT opcional para GPIO de interrupção/estado de presença.
- Confirmar a serigrafia e o pinout da placa adquirida antes de energizar.
- Não alimentar o radar pelo pino 3V3 do ESP32.
- Reservar UART/GPIO após fechar a pinagem global; não presumir pinos neste estágio.

O manual lista UART e GPIO com nível lógico de 3,3 V. A alimentação do módulo é 5 V. Confirmar revisão e placa recebida.

## 4. Montagem mecânica e RF

- Fixar o radar rigidamente na parte frontal do barril, separado do mecanismo Pan-Tilt.
- Orientar a antena para a área frontal de interesse.
- Não instalar atrás de chapa metálica nem cobrir a antena com metal.
- Prever janela/carenagem frontal não metálica e testar o material escolhido; plástico, espessura e distância podem alterar o desempenho.
- Manter afastamento e orientação consistentes em relação a conversores, cabos de motor, servos e ESP32-CAM.
- Testar falsos positivos quando o robô gira, vibra ou se desloca. O próprio movimento do robô e reflexões no corpo metálico podem afetar a detecção.
- Ajustar zonas, sensibilidade e atraso de ausência em ambiente real.

## 5. Estados e comportamento

| Estado | Condição | Ação |
|---|---|---|
| IDLE | Sem presença confirmada | Radar monitora; câmera em estado econômico conforme arquitetura |
| PRESENCE_CANDIDATE | Primeiro evento de presença | Filtrar ruído e confirmar persistência |
| PRESENCE_CONFIRMED | Presença estável | Publicar evento único para atenção |
| VISUAL_LOCALIZATION | Presença confirmada | Obter quadro e localizar pessoa visualmente |
| CAMERA_TRACKING | Pessoa localizada | Ajustar Pan-Tilt dentro dos limites mecânicos |
| PRESENCE_HOLD | Radar ainda indica presença | Manter atenção sem repetir alertas |
| CLEAR_PENDING | Radar indica ausência | Aguardar atraso/histerese configurado |
| IDLE | Ausência confirmada | Encerrar acompanhamento e voltar à espera |

A máquina de estados deve ser não bloqueante. Adotar histerese, cooldown e TTL para evitar oscilação e repetição de eventos. A falha do radar/câmera não pode alterar a segurança da tração.

## 6. Limites da arquitetura V1

- O HLK-LD2410C liga-se diretamente ao ESP32 principal; não exige um segundo microcontrolador.
- O ESP32-CAM continua independente e dedicado a vídeo.
- O Pan-Tilt existente continua único e dedicado à câmera.
- O radar não controla motores, não é sensor anticolisão e não aciona a emergência.
- A V1 aprovada usa buzzer passivo e não inclui voz falada, microfone ou alto-falante. Conversação por voz/uso de celular interno exigiria uma revisão explícita da arquitetura e da lista de compras; não está autorizada por este estudo.
- O radar pode detectar presença estática/micro movimento, mas não identifica quem está no ambiente.

## 7. Consumo e autonomia

Com corrente média publicada de 79 mA a 5 V, a potência média estimada é cerca de 0,395 W. Se permanecer ligado continuamente, isso equivale a aproximadamente 1,9 Wh por dia no barramento de 5 V, sem contar perdas do conversor. Medir o consumo real e incluir esse valor no orçamento de energia/autonomia.

Não implementar desligamento automático do radar antes de existir outra forma confiável de acordá-lo; desligá-lo elimina a própria detecção de presença.

## 8. Plano de validação

1. Testar módulo isolado em bancada com fonte 5 V protegida e corrente monitorada.
2. Validar UART, GPIO OUT, baud rate/protocolo e dados de distância usando o manual da revisão recebida.
3. Medir detecção de pessoa em movimento e parada em diferentes distâncias.
4. Ajustar zonas, sensibilidade e atraso de ausência para o ambiente de uso.
5. Testar através da janela/carenagem prevista para o barril.
6. Testar falsos positivos com motores, servos, vibração, rotação e deslocamento do robô.
7. Testar coexistência com ESP32-CAM, Wi-Fi e conversores de energia.
8. Medir corrente, aquecimento e impacto na autonomia.
9. Confirmar que perda, travamento ou leituras inválidas do radar não afetam anticolisão, emergência ou controle de tração.

Nenhum teste de bancada ou físico é declarado concluído por esta documentação.

## 9. Referências

- Fabricante — página oficial HLK-LD2410C: https://hlktech.net/index.php?id=1095
- Fabricante — manual e parâmetros: https://r0.hlktech.com/download/HLK-LD2410C-24G/1/HLK%20LD2410C%E7%94%9F%E5%91%BD%E5%AD%98%E5%9C%A8%E6%84%9F%E5%BA%94%E6%A8%A1%E7%BB%84%E8%AF%B4%E6%98%8E%E4%B9%A6%20V1.09.pdf
- Fabricante — notícia técnica e comparação de variantes: https://www.hlktech.net/index.php?id=65

Antes da compra, conferir se o anúncio seleciona exatamente **HLK-LD2410C** (não LD2410B, LD2410S ou LD2420), se inclui pinos/cabo e se o preço final inclui frete e tributos.
