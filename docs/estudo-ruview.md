# Estudo de aproveitamento do RuView no NEXUS BOT

**Consulta:** 2026-12-11  
**Repositório oficial analisado:** https://github.com/ruvnet/RuView  
**Licença declarada pelo repositório:** MIT (confirmar dependências e subcomponentes antes de redistribuir código).

## Resumo técnico

RuView é uma plataforma de sensoriamento Wi-Fi baseada em Channel State Information (CSI). Nós de rádio capturam variações do canal Wi-Fi e o software tenta inferir presença, ocupação e movimento. O projeto também apresenta pipelines experimentais para respiração, frequência cardíaca e estimativa de pose.

O firmware de nó CSI documenta ESP32-S3 como alvo de produção e ESP32-C6 como alvo de pesquisa/experimental. O README atual também declara que o ESP32 original e o ESP32-C3 não são suportados para o processamento CSI principal. A documentação de hardware deve ser consultada novamente antes de qualquer compra, pois os alvos e requisitos mudam.

## Compatibilidade com a arquitetura aprovada

**Não integrar diretamente ao ESP32 principal atual.** O NEXUS V1 usa um ESP32 convencional para tração, encoders, anticolisão, emergência, GPS, NFC e periféricos. O RuView exige outro perfil de rádio/hardware e não deve compartilhar autoridade nem tarefas críticas com o controlador de movimento.

Uma prova de conceito exigiria nós CSI independentes baseados em ESP32-S3 (ou C6 somente após qualificação), além de ponto de acesso Wi-Fi compatível e um host para receber/processar os dados. Isso adicionaria placas, energia, antenas, software e custo, contrariando a simplificação e o orçamento-alvo de R$ 800 da V1.

## O que pode agregar

- Presença/ocupação em uma área fixa, por exemplo, detectar se há pessoas em uma sala ou zona de teste.
- Movimento aproximado em ambiente controlado, como experimento de percepção ambiental.
- Pesquisa futura de integração com um computador externo, via rede/API/MQTT, mantendo o ESP32 de tração isolado.

## Limitações e riscos para um robô móvel

1. **Não é sensor anticolisão.** CSI não mede distância confiável até um obstáculo nem garante detecção de objetos próximos. Manter bumpers e sensores de distância ligados ao ESP32 principal.
2. **Movimento do próprio robô contamina a medição.** Deslocamento do corpo, rotação da antena, orientação e multipercurso podem parecer movimento de pessoas. O uso móvel exigiria experimentos específicos de compensação.
3. **Geometria metálica do barril:** o corpo metálico pode bloquear, refletir ou alterar o padrão RF. A instalação da antena teria de ser testada externamente e em diferentes posições.
4. **Dependência de infraestrutura:** a qualidade depende do AP, canais, tráfego, posição dos nós, interferência e cadência real dos quadros CSI.
5. **Resultados inferidos não são garantidos:** presença, sinais vitais e pose devem ser tratados como experimentais até validação independente, com dados reais, referência de verdade-terreno e métricas de falsos positivos/negativos.
6. **Privacidade:** sensoriamento sem câmera ainda pode inferir ocupação e comportamento. Qualquer teste deve ter consentimento, finalidade definida e retenção mínima dos dados.

## Decisão recomendada

**Não incluir no firmware nem na lista de compras da V1.** Registrar como pesquisa futura. Não comprar ESP32-S3 para esse fim antes de uma prova de conceito aprovada.

Se a pesquisa for retomada, executar primeiro um experimento fixo de bancada, fora do robô:
- 2 ou 3 nós ESP32-S3 compatíveis com a versão corrente do firmware;
- um AP Wi-Fi dedicado, com configuração documentada;
- cenário vazio e cenários com pessoas em posições conhecidas;
- captura de dados brutos CSI e repetição de cada cenário;
- métricas de precisão, recall, falsos alarmes, latência, perda de pacotes e consumo;
- comparação com sensor de presença convencional;
- só depois avaliar a instalação no corpo metálico e o efeito do movimento do robô.

## Fontes primárias e ressalvas

- Repositório: https://github.com/ruvnet/RuView
- Firmware CSI ESP32: https://github.com/ruvnet/RuView/tree/main/firmware/esp32-csi-node
- Guia do usuário: https://github.com/ruvnet/RuView/blob/main/docs/user-guide.md
- Benchmark de pose: https://github.com/ruvnet/RuView/blob/main/docs/benchmarks/pose-estimation-cog.md

O benchmark de pose publicado no próprio projeto registra PCK@20 de 3,0% no primeiro ensaio medido descrito nessa página, muito abaixo da meta de 35% ali citada. Portanto, não considerar a estimativa de pose pronta para uso operacional. A validação de presença e sinais vitais também precisa ser feita por cenário e não deve ser confundida com prova de detecção universal através de paredes.
