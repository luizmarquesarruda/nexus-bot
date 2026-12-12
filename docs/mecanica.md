# Arquitetura mecânica preliminar

**Status:** conceito aprovado; dimensões e componentes mecânicos finais não medidos.

## Envelope
Corpo cilíndrico baseado em barril de 5 litros; rodas na parte inferior; sem pernas laterais. ESP32 e eletrônica internos. ESP32-CAM frontal. Radar Hi-Link HLK-LD2410C fixo na frente e independente do Pan-Tilt. Um único Pan-Tilt orienta a câmera.

## Medições antes do CAD final
Medir diâmetro interno em várias alturas, altura útil, abertura/gargalo, curvatura/espessura da parede, reforços, obstáculos internos, posição das rodas/eixos, massa do barril, área da bateria e acessos de manutenção. Não inferir dimensões internas pelo volume nominal.

## Centro de gravidade
Bateria e componentes pesados baixos e fixos; câmera/Pan-Tilt leves. Avaliar estabilidade em diferentes orientações, curvas, aceleração, frenagem e desníveis. Medir massa e centro de gravidade antes de selecionar torque.

## Rodas e tração
Quantidade, diâmetro e material ainda em aberto. Dimensionar com massa, piso, velocidade, capacidade de giro, inclinação e corrente de bloqueio dos motores. Prever proteção contra fios/cabelos e pontos de esmagamento.

## Câmera/Pan-Tilt
Suporte deve aguentar massa e momento da câmera/cabos. Prever limites mecânicos, chicote flexível, campo de visão sem obstrução, controle de backlash, tremor, ruído e aquecimento dos servos.

## Radar/janela RF
Radar rigidamente fixo e voltado para frente. Não instalar atrás de metal. Projetar janela não metálica e testar material/espessura; não assumir transparência RF de qualquer plástico em 24 GHz. Avaliar vibração e reflexões do corpo metálico.

## Montagem e manutenção
Preferir fixações aparafusadas e suportes substituíveis. Identificar conectores, prever acesso a fusível, chave, bateria, USB e emergência. Chicotes afastados de rodas/eixos/servos, com alívio de tração.

## Ensaios
Inspecionar folgas, giro manual do Pan-Tilt, vibração/chicotes, estabilidade, frenagem/curva lenta e retenção dos fixadores. Nada disso está validado até ensaio.
