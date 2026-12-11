# Lista de compras — NEXUS BOT

> Revisão de preços: 2026-12-11. Valores observados em anúncios/resultados da Shopee; podem mudar por variação, estoque, cupom, frete e tributos. TikTok Shop: nesta rodada não foi possível confirmar anúncios e preços verificáveis. Não tratar esta lista como autorização automática de compra.

## Critério permanente

A cada modificação do repositório, revisar esta lista na mesma frente de trabalho: atualizar preços, disponibilidade e links; procurar alternativas mais baratas na Shopee e no TikTok Shop; comparar custo total quando disponível; registrar a data da consulta. Priorizar menor custo total que cumpra os requisitos técnicos e de segurança. Não inventar preços nem links.

## Componentes com opções encontradas

| Componente | Opção observada | Preço anunciado | Link | Situação / ressalva |
|---|---|---:|---|---|
| ESP32 principal | ESP32-WROOM-32 / DevKit (resultado Shopee) | a partir de R$ 28,07–30,00 | [Busca Shopee ESP32 DevKit](https://shopee.com.br/search?keyword=Esp+32+Devkit) | Conferir se é ESP32 clássico (não C3/S2/S3), quantidade de pinos, USB-UART e procedência. Não comprar placa de variante diferente sem revisar firmware/pinagem. |
| ESP32-CAM independente | ESP32-CAM OV2640 2 MP | R$ 79,99 em resultado de busca; anúncio direto observado a R$ 107,26 | [Busca Shopee ESP32-CAM](https://shopee.com.br/search?keyword=ESP32-CAM+OV2640) · [Anúncio direto R$ 107,26](https://shopee.com.br/M%C3%93DULO-ESP32-CAM-COM-C%C3%82MERA-2MP-OV2640-i.1269674246.58250878897) | Conferir se inclui câmera OV2640 e se precisa comprar programador ESP32-CAM-MB separadamente. Câmera é independente e não controla tração. |
| GPS | GY-NEO-6M com antena | R$ 20,47 em resultado de categoria; anúncio direto observado a R$ 54,49 | [Busca Shopee GPS NEO-6M](https://shopee.com.br/list/M%C3%B3dulo%20GPS) · [Anúncio direto R$ 54,49](https://shopee.com.br/Modulo-GPS-Ublox-NEO-6M-V2-com-Antena-Gy-Gps6mv2-i.413370384.19099251080) | Preço menor ainda precisa ser confirmado na página do produto. Verificar antena, tensão lógica e disponibilidade de UART. |
| NFC | PN532 NFC/RFID V3 | R$ 22,59 em resultado de categoria; outra opção internacional R$ 34,04–34,65; anúncio nacional R$ 59,00 | [Busca Shopee PN532](https://shopee.com.br/search?keyword=PN532+NFC+V3) · [Anúncio nacional R$ 59,00](https://shopee.com.br/M%C3%B3dulo-Rfid-NFC-Pn532-V3-i.834292919.22409266457) | Confirmar modo I2C/SPI/HSU, tensão e posição dos jumpers. Preferir nacional se diferença final for pequena. |
| Sensor anticolisão (candidato) | HC-SR04 | R$ 14,99 em resultado de busca; anúncio direto observado a R$ 19,26 | [Busca Shopee HC-SR04](https://shopee.com.br/search?keyword=hc+sr04) · [Anúncio direto R$ 19,26](https://shopee.com.br/Modulo-Ultrasonico-Hc-sr04-i.406100164.9134521606) | Não fechar quantidade nem posição antes do desenho mecânico. Echo é 5 V: usar divisor/level shifter para GPIO ESP32 de 3,3 V. Avaliar se ultrassom é adequado ao formato e ao ambiente. |
| Feedback sonoro | Buzzer passivo 5 V | a partir de R$ 10,00; kit 5 por R$ 16,90 em resultado de categoria | [Busca Shopee buzzer passivo](https://shopee.com.br/list/buzzer) | Confirmar que é passivo, corrente e acionamento. Pode exigir transistor; não ligar diretamente sem validar corrente/GPIO. |
| Pan-Tilt | Servo SG90 | a partir de R$ 11,10 cada; opção MG90S metálico a partir de R$ 23,90–24,13 | [Busca Shopee SG90/MG90S](https://shopee.com.br/list/Servo%20Motor) | Dois servos são apenas hipótese. Não comprar antes de definir massa da câmera, geometria e torque; SG90 pode ser insuficiente. MG90S pode ser opção mais robusta, mas também depende do cálculo. |
| Driver de motores | TB6612FNG | Sem preço confiável reconfirmado nesta rodada | [Busca Shopee TB6612FNG](https://shopee.com.br/search?keyword=TB6612FNG) | **Aguardando especificação.** Não comprar até conhecer tensão e corrente de partida/bloqueio dos motores; o TB6612FNG pode ser insuficiente. |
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
