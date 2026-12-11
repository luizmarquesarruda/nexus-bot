# Lista de compras — NEXUS BOT

> Revisão de preços: 2026-12-11 (nova consulta durante auditoria). Valores são preços anunciados/resultados de busca, não confirmação de checkout; podem mudar por variação, estoque, cupom, frete e tributos. TikTok Shop: nesta rodada não foi possível confirmar anúncios e preços verificáveis. Não tratar esta lista como autorização automática de compra.

## Critério permanente

A cada modificação do repositório, revisar esta lista na mesma frente de trabalho: atualizar preços, disponibilidade e links; procurar alternativas mais baratas na Shopee e no TikTok Shop; comparar custo total quando disponível; registrar a data da consulta. Priorizar menor custo total que cumpra os requisitos técnicos e de segurança. Não inventar preços nem links.

## Componentes com opções encontradas

| Componente | Opção observada | Preço anunciado | Link | Situação / ressalva |
|---|---|---:|---|---|
| ESP32 principal | ESP32-WROOM-32 / DevKit (resultado de busca Shopee) | a partir de R$ 15,32 em listagem; anúncio DevKit V1 30 pinos observado a R$ 69,90 | [Busca Shopee ESP32 DevKit](https://shopee.com.br/list/Placa%20de%20Desenvolvimento/ESP32) · [Anúncio DevKit V1 30 pinos](https://shopee.com.br/Placa-ESP32-WiFi-Bluetooth-DEVKit-V1-30-Pinos-i.277189279.10937160548) | O preço de R$ 15,32 pode corresponder a variação/modelo diferente; confirmar ESP32 clássico WROOM-32, pinos, USB-UART e procedência antes de comprar. |
| ESP32-CAM independente | ESP32-CAM OV2640 2 MP | R$ 79,99 em resultado de busca; anúncio direto observado a R$ 107,26 | [Busca Shopee ESP32-CAM](https://shopee.com.br/search?keyword=ESP32-CAM+OV2640) · [Anúncio direto R$ 107,26](https://shopee.com.br/M%C3%93DULO-ESP32-CAM-COM-C%C3%82MERA-2MP-OV2640-i.1269674246.58250878897) | Conferir se inclui câmera OV2640 e se precisa comprar programador ESP32-CAM-MB separadamente. Câmera é independente e não controla tração. |
| GPS | GY-NEO-6M com antena | R$ 41,15 em resultado de produto Shopee; anúncio direto anterior a R$ 54,49 não reconfirmado nesta rodada | [Busca Shopee GPS NEO-6M](https://shopee.com.br/search?keyword=GPS+NEO-6M) · [Anúncio anteriormente observado](https://shopee.com.br/Modulo-GPS-Ublox-NEO-6M-V2-com-Antena-Gy-Gps6mv2-i.413370384.19099251080) | Valor de busca não garante estoque ou preço no checkout. Verificar antena, tensão lógica e UART. |
| NFC | PN532 NFC/RFID V3 | R$ 44,50 em resultado de produto Shopee; anúncio nacional anterior a R$ 59,00 não reconfirmado nesta rodada | [Busca Shopee PN532 V3](https://shopee.com.br/search?keyword=PN532+NFC+V3) · [Anúncio anteriormente observado](https://shopee.com.br/M%C3%B3dulo-Rfid-NFC-Pn532-V3-i.834292919.22409266457) | Confirmar modo I2C/SPI/HSU, tensão e posição dos jumpers. O preço de busca não confirma variação ou checkout. |
| Sensor anticolisão (candidato) | HC-SR04 | R$ 19,99 em resultado de busca Shopee; anúncio direto anterior a R$ 19,26 não reconfirmado nesta rodada | [Busca Shopee HC-SR04](https://shopee.com.br/search?keyword=hc+sr04) · [Anúncio anteriormente observado](https://shopee.com.br/Modulo-Ultrasonico-Hc-sr04-i.406100164.9134521606) | Não fechar quantidade nem posição antes do desenho mecânico. Echo é 5 V: usar divisor/level shifter para GPIO ESP32 de 3,3 V. Avaliar se ultrassom é adequado ao formato e ao ambiente. |
| Feedback sonoro | Buzzer passivo 5 V | R$ 10,00; kit 5 por R$ 16,90 em resultado de categoria atualizado | [Busca Shopee buzzer passivo](https://shopee.com.br/list/buzzer) | Confirmar que é passivo, corrente e acionamento. Pode exigir transistor; não ligar diretamente sem validar corrente/GPIO. |
| Pan-Tilt | Servo SG90 / MG90S | R$ 18,90 em resultado de produto Shopee para anúncio combinado SG90/MG90S; variação exata não confirmada | [Busca Shopee SG90/MG90S](https://shopee.com.br/search?keyword=SG90+MG90S) | Dois servos são apenas hipótese. Não comprar antes de definir massa da câmera, geometria e torque; confirmar modelo, ângulo e engrenagens. |
| Driver de motores | TB6612FNG | R$ 15,12 em resultado de produto Shopee; variação e corrente contínua não confirmadas | [Busca Shopee TB6612FNG](https://shopee.com.br/search?keyword=TB6612FNG) | **Aguardando especificação.** Não comprar até conhecer tensão e corrente de partida/bloqueio dos motores; o TB6612FNG pode ser insuficiente. |
| Motores com encoder | N20 / motorredutor com encoder | Sem anúncio/preço tecnicamente confirmado nesta rodada | [Busca Shopee motor N20 encoder](https://shopee.com.br/search?keyword=motor+N20+encoder) | **Aguardando medidas, massa, roda, piso e corrente de bloqueio.** Não selecionar apenas por RPM ou preço. |

## Itens ainda sem seleção e preço validado

- Bateria e células; BMS; carregamento e proteção.
- Conversores DC-DC, distribuição de energia, fusível e chave geral.
- Botão/circuito de emergência física independente do firmware.
- Rodas, rodízio, suportes, estrutura interna e peças impressas.
- Cabos, conectores, protoboard/PCB e fixadores.
- Quantidade e tipo final dos sensores anticolisão.

## Restrições antes da compra

1. Medir diâmetro interno, altura útil, gargalo/abertura, pontos de fixação e massa disponível no barril de 5 litros.
2. Definir massa estimada do robô, centro de gravidade, piso e velocidade desejada.
3. Selecionar motor com encoder e obter corrente nominal e de bloqueio; somente então escolher driver, bateria, BMS, fusível e conversores.
4. Validar alimentação separada/adequada para servos e lógica; evitar alimentar motores/servos pelo regulador da placa.
5. Preservar a parada de emergência física, independente de rede, câmera, buzzer e software.

## Orçamento

Meta histórica da V1: **R$ 800**. Ainda não há custo total confiável. Os preços desta página são opções de pesquisa, não uma cesta fechada; frete, impostos, cupons, quantidades e compatibilidade ainda precisam ser conferidos no checkout. Não somar automaticamente preços de anúncios de categoria como se fossem ofertas confirmadas.

## TikTok Shop

Não foi possível verificar anúncios específicos com preço e URL de produto nesta consulta. Manter a busca aberta para futuras revisões; não substituir por links genéricos inventados.

## Histórico de revisão

- 2026-12-11 — criada a lista inicial versionada no repositório; preços e opções pesquisados na Shopee. TikTok Shop sem resultados verificáveis nesta rodada. Motores, driver e sistema de energia permanecem pendentes de especificação.
- 2026-12-11 — revisão durante auditoria: atualizados resultados de busca para ESP32 clássico, GPS, PN532, HC-SR04, buzzer, servo e TB6612FNG. Valores de busca não equivalem a checkout; variações, frete e estoque precisam ser conferidos. TikTok Shop continuou sem anúncio verificável. RuView não foi incluído na lista por incompatibilidade com a arquitetura V1 e por exigir hardware CSI adicional.
