# Diário de bordo — NEXUS BOT

Este documento é o registro cronológico das decisões, correções, hipóteses, validações e próximos passos do projeto. Entradas antigas são preservadas; quando uma decisão posterior substitui outra, a substituição fica explícita.

## 2026-11-17 — registro inicial preservado

1. Projeto definido como robô assistente móvel de pequeno porte instalado em um barril de 5 litros.
2. Orçamento-alvo inicial da V1: R$ 800; componentes usados podem ser considerados.
3. Orange Pi Zero 3 H618 com 2 GB foi registrada como candidata inicial de computação.
4. ESP32 clássico foi definido como controlador local de motores, sensores, LEDs e buzzer.
5. Foi decidido que o robô não terá alto-falante nem fala sintetizada. A resposta sonora será feita por padrões próprios em buzzer piezo passivo.
6. Microfone para comandos de voz ficou em aberto na proposta inicial.
7. SQLite foi considerado para memória local.
8. UART foi escolhida como ligação inicial Orange Pi–ESP32, com timeout e parada segura.
9. Repositório público criado com o nome `nexus-bot`.
10. Nenhuma peça foi comprada e nenhum teste físico foi executado.

## 2026-11-18 — consolidação de arquitetura e correções de rumo

### Decisões vigentes

11. **Computador principal corrigido:** a plataforma definida passa a ser Orange Pi 4 Pro, com SoC Allwinner A733 e 4 GB de RAM, conforme a placa selecionada nas conversas do projeto. A Orange Pi Zero 3 H618/2 GB deixa de ser a plataforma-alvo. A variante exata, revisão, alimentação, suporte Linux e disponibilidade de drivers ainda precisam ser conferidos no produto físico.
12. **Sistema operacional:** usar Linux minimalista, sem desktop permanente, com acesso por SSH. Preferir a imagem/kernel suportados pelo fabricante quando forem necessários drivers específicos do A733. Compatibilidade real ainda não validada.
13. **Runtime de IA:** usar `llama.cpp` para inferência local. **Ollama está descartado** para este projeto e não deve voltar a ser proposto como runtime padrão.
14. **Modelo inicial experimental:** Qwen2.5-0.5B-Instruct em formato GGUF, quantização Q8_0, como primeiro candidato para benchmark em CPU ARM64. Não é desempenho validado nem compromisso definitivo de modelo.
15. **NPU:** o acelerador anunciado para a placa não deve ser tratado como acelerador universal de LLM. Qualquer uso depende de runtime, drivers, conversão e benchmark específico; até lá, NPU é experimental.
16. **Armazenamento:** começar com microSD de boa procedência. SSD M.2/NVMe não faz parte dos requisitos da primeira versão. Evitar escrita excessiva e implementar rotação de logs e gravações agrupadas.
17. **Memória persistente:** SQLite como base local, com FTS5 para pesquisa textual. Embeddings e busca semântica ficam para etapa posterior, somente se RAM, CPU e armazenamento permitirem.
18. **Linguagem de integração:** Python nos serviços de alto nível, com interfaces explícitas entre módulos e sem dependências circulares.
19. **Objetivo de IA:** construir uma IA pequena no início, mas com arquitetura preparada para desenvolver novas habilidades. Não confundir evolução de capacidades com treinamento contínuo dos pesos do modelo.
20. **Autonomia escolhida — nível 2,5:** autonomia evolutiva supervisionada. O NEXUS pode identificar limitações, pesquisar soluções, criar ferramentas, escrever código, corrigir código em ambiente isolado e executar testes automaticamente. Melhorias classificadas como baixo risco podem ser instaladas automaticamente após aprovação dos testes e com rollback disponível. Mudanças em módulos centrais, permissões, comportamento persistente ou interfaces críticas exigem aprovação humana.
21. **Limites invioláveis do nível 2,5:** o NEXUS não pode alterar o próprio mecanismo de autorização, desativar ou enfraquecer o NEXUS GUARD, conceder permissões a si mesmo, apagar trilhas de auditoria, modificar os limites de segurança física ou assumir controle direto dos motores. Nenhum código gerado deve ir diretamente para produção sem testes e política de aprovação.
22. **Novo módulo — NEXUS DEVELOPER:** subsistema responsável por pesquisar, planejar, gerar ferramentas/scripts, executar testes, comparar resultados e preparar propostas de evolução. O módulo deve operar em ambiente isolado, com permissões mínimas, comandos permitidos por lista, limites de recursos, logs e possibilidade de reversão.
23. **Novo conceito — NEXUS SKILL FACTORY:** processo para transformar uma capacidade ausente em uma ferramenta independente: detectar a lacuna, especificar a habilidade, desenvolver, testar, avaliar risco e incorporar conforme a política do nível 2,5.
24. **Memória evolutiva escolhida:** registrar episódios, contexto, ações, resultados e confiança; identificar padrões; sugerir mudanças e novas habilidades. A memória pode evoluir, mas não pode alterar automaticamente regras de segurança ou limites de ação.
25. **Visão escolhida — híbrida:** começar com captura e processamento leve usando OpenCV; ativar análise mais pesada sob demanda. MobileCLIP-S0 e VIPLite são experimentos possíveis para aceleração/visão, sem garantia de compatibilidade com a NPU. YOLO leve pode ser avaliado posteriormente para detecção de objetos; não é requisito inicial.
26. **Autonomia operacional escolhida — controlada:** iniciar em modo de observação/resposta. Depois habilitar apenas comandos previamente autorizados. Iniciativas automáticas devem ser limitadas a ações expressamente permitidas e não podem resultar em movimento perigoso.
27. **Controle embarcado:** arquitetura prevista com um ESP32 convencional como controlador principal e dois ESP32 Mini como auxiliares. Distribuição proposta: ESP32 principal para motores, sensores críticos, watchdog e parada segura; Mini 1 para sensores auxiliares; Mini 2 para monitoramento de energia, buzzer e periféricos. Modelos, pinagem, tensões e divisão final ainda não foram validados.
28. **Áudio corrigido:** não haverá voz falada, alto-falante, Piper ou síntese de fala. A comunicação sonora será por buzzer piezo passivo, preferencialmente compatível com 3,3 V, acionado pelo ESP32 e com padrões sonoros próprios. Entrada por microfone não está aprovada como requisito da arquitetura atual; não presumir reconhecimento de fala.
29. **Comunicação entre placas:** UART entre Orange Pi e ESP32 principal. O protocolo deve ter framing/delimitação, versão, sequência, ACK, timeout, validade curta dos comandos, deduplicação, validação rigorosa e mecanismo de integridade (CRC/checksum). 115200 baud é apenas valor inicial de bancada, sujeito a teste.
30. **Segurança física:** Orange Pi/LLM apenas solicitam ações. O ESP32 principal é soberano na validação de movimento e pode rejeitar qualquer comando. Perda de comunicação, travamento da Orange Pi, comando expirado ou falha crítica devem deixar motores parados. A parada de emergência deve existir em hardware e não depender da IA.
31. **Forma física:** robô com rodas, pequeno, alojado em barril Heineken de 5 litros. Altura útil, diâmetro interno, gargalo, fixações, massa e centro de gravidade ainda não foram medidos. Não dimensionar motores, bateria ou estrutura definitiva sem essas medições.
32. **Limite financeiro:** manter R$ 800 como orçamento-alvo global da V1. A placa principal pode consumir parcela relevante do orçamento. Fechar custo total — inclusive frete, tributos, bateria, BMS, conversores, driver, motores, rodas, sensores, cabos e estrutura — antes de autorizar compras.
33. **Arquitetura de software:** separar pelo menos BRAIN, MEMORY, VISION, ATTENTION, PLANNER, GUARD, DEVELOPER, SKILLS e HEALTH/diagnósticos. A IA não deve controlar GPIO ou motores diretamente.
34. **Estratégia de implementação:** primeiro criar e validar o AI CORE em bancada, sem motores e sem câmera: inicialização Linux, `llama.cpp`, modelo, orquestrador, memória, logs e testes offline. Integrar visão e controle físico somente depois.
35. **Sem Docker na primeira etapa:** evitar adicionar Docker inicialmente em uma SBC de recursos limitados. Usar isolamento por usuário, diretórios de trabalho separados, ambientes Python, permissões mínimas e ferramentas de sandbox adequadas. Reavaliar somente se houver necessidade demonstrada.
36. **Não adicionar SQLite/embeddings/serviços pesados sem medição:** o projeto começa simples; qualquer aumento de consumo deve ser medido na placa real.

### Correções documentais necessárias

37. README anterior e documentos iniciais ainda apontavam Orange Pi Zero 3/2 GB como placa candidata principal. Corrigido nesta revisão para Orange Pi 4 Pro/A733/4 GB como plataforma definida.
38. Documentação inicial descrevia reconhecimento de fala/microfone como parte do caminho principal. Corrigido: entrada por microfone e reconhecimento de fala não são requisitos aprovados; saída sonora é exclusivamente buzzer passivo, sem voz falada.
39. Referências a execução de IA local foram qualificadas como experimentais e dependentes de benchmark. `llama.cpp` é o runtime escolhido; Qwen2.5-0.5B-Instruct Q8_0 é somente o modelo inicial candidato.
40. Foram incorporados os módulos NEXUS DEVELOPER e NEXUS SKILL FACTORY e as restrições de autonomia de nível 2,5.
41. As especificações de hardware, desempenho, temperatura, autonomia, visão e compatibilidade com NPU permanecem **não validadas** até ensaio na placa física.

## Plano de execução — sequência de fases

42. Fase 1 — confirmar variante/revisão da Orange Pi 4 Pro, instalar Linux suportado e medir boot, RAM, temperatura, armazenamento e estabilidade.
43. Fase 2 — compilar/instalar `llama.cpp`, executar Qwen2.5-0.5B-Instruct GGUF Q8_0 e medir latência, RSS, pico de RAM, temperatura e estabilidade.
44. Fase 3 — construir NEXUS BRAIN e orquestrador, sem acesso direto ao hardware.
45. Fase 4 — implementar NEXUS MEMORY com SQLite/FTS5, esquema versionado e testes de persistência.
46. Fase 5 — implementar NEXUS ATTENTION com fila de eventos, prioridades, deduplicação e controle de carga.
47. Fase 6 — implementar NEXUS PLANNER e catálogo inicial de ferramentas.
48. Fase 7 — implementar NEXUS GUARD, níveis de permissão, classificação de risco, logs invioláveis para o processo normal e testes de rejeição.
49. Fase 8 — implementar NEXUS DEVELOPER/SKILL FACTORY em sandbox, testes automatizados, aprovação por risco e rollback.
50. Fase 9 — estabelecer protocolo UART e firmware do ESP32 principal, testando mensagens inválidas, fragmentadas, duplicadas, expiradas e perda de comunicação.
51. Fase 10 — integrar os dois ESP32 Mini, um por vez, após fechar suas responsabilidades e interfaces.
52. Fase 11 — implementar visão híbrida: OpenCV primeiro; NPU/MobileCLIP/VIPLite e detector leve somente após benchmark.
53. Fase 12 — integrar chassis, energia e módulos ao barril, com ensaios de parada, temperatura, ventilação, vibração, autonomia e estabilidade.

## Estado de validação em 2026-11-18

- Plataforma escolhida: Orange Pi 4 Pro A733/4 GB — **não validada fisicamente**.
- Linux, drivers A733 e NPU — **não validados**.
- `llama.cpp` no hardware-alvo — **não validado**.
- Qwen2.5-0.5B-Instruct GGUF Q8_0 — candidato; **não validado no hardware-alvo**.
- SQLite/FTS5 — decisão de arquitetura; implementação **não iniciada/não validada**.
- NEXUS DEVELOPER nível 2,5 — requisito de projeto; implementação **não iniciada**.
- ESP32 principal + dois ESP32 Mini — arquitetura escolhida; placas, firmware e integração **não validados**.
- Buzzer passivo — decisão de interface sonora; ligação elétrica e padrões **não validados**.
- Visão híbrida — estratégia escolhida; câmera, modelos e NPU **não validados**.
- Dimensões do barril, motores, bateria, autonomia e orçamento final — **pendentes**.
- Código de firmware/software e testes automatizados — não declarados como concluídos nesta atualização.
- CI: **não validada nesta atualização**.

## Próxima prioridade

Executar a Fase 1: confirmar a placa Orange Pi 4 Pro exata e preparar uma imagem Linux suportada. Não avançar para inferência, NPU ou montagem mecânica antes de obter medições reais da placa e do barril.


## 2026-11-18 — clarificação do conceito mecânico

54. **Locomoção sem pernas:** o NEXUS BOT não terá pernas laterais, articuladas ou semelhantes às do R2-D2. A locomoção será feita exclusivamente por rodas instaladas na parte inferior do corpo cilíndrico.
55. **Arranjo das rodas ainda em aberto:** duas rodas motrizes e uma roda auxiliar continuam sendo apenas uma hipótese de chassis, não uma especificação fechada. Quantidade, posição, diâmetro, tipo de roda, suspensão/apoio e geometria dependem das medidas do barril, massa e centro de gravidade.
56. **Cúpula impressa em 3D:** a intenção é fabricar a cúpula por impressão 3D. Material, divisão em peças, espessura, acabamento, encaixe e dimensões serão definidos depois do levantamento físico e da escolha da impressora/processo.
57. **Giro da cúpula não decidido:** manter a cúpula inicialmente como módulo independente, sem escolher servo, motorredutor, rolamento, anel deslizante ou mecanismo de transmissão. A decisão depende de definir se o giro será limitado ou contínuo, quais componentes ficarão na cúpula, massa/inércia, ruído, folga, rota dos cabos, alimentação, limites mecânicos e manutenção.
58. **Referência do artigo R2-D2:** aproveitar o princípio de construir uma estrutura interna de suporte e instalar os módulos nela antes do acabamento externo. Não reproduzir pernas, pés motorizados ou o mecanismo de cúpula da réplica; são soluções de outra escala e finalidade.
59. **Regra de projeto:** não comprar nem dimensionar o mecanismo de rotação da cúpula até comparar pelo menos uma solução fixa, uma solução de giro limitado e uma solução de giro contínuo, considerando cabos e segurança mecânica.


## 2026-11-19 — simplificação e aprovação da arquitetura embarcada V1

60. **Decisão de arquitetura atualizada e aprovada:** a V1 do NEXUS BOT não terá Orange Pi, computador de placa única ou IA embarcada. As referências anteriores a Orange Pi, LLM local, `llama.cpp`, modelos GGUF, NPU, NEXUS BRAIN, NEXUS DEVELOPER e autonomia de nível 2,5 ficam registradas apenas como histórico de propostas abandonadas; não são requisitos ativos e não devem orientar compras ou implementação sem nova decisão explícita do usuário.
61. **Controlador principal único:** usar um ESP32 convencional como controlador central do robô. Responsabilidades previstas: motores e encoders, sensores anticolisão, botão/circuito de emergência, GPS, leitor NFC, sensores ambientais, Pan-Tilt da câmera, monitoramento de bateria e coordenação dos periféricos.
62. **Câmera independente:** manter um ESP32-CAM separado para captura e transmissão de vídeo. A ESP32-CAM não controla motores nem assume funções de segurança. A interface de comunicação entre câmera e controlador principal será definida após selecionar o módulo e validar o fluxo de vídeo.
63. **Três ESP32 Mini descartados na V1:** não instalar placas auxiliares dedicadas a GPS, NFC ou sensores ambientais. O ESP32 principal deve gerenciar esses periféricos diretamente, desde que a pinagem, os barramentos, a memória e a carga de processamento sejam suficientes.
64. **Expansão condicionada a evidência:** considerar um segundo ESP32 convencional somente se testes demonstrarem falta real de GPIOs, saturação de processamento, conflito de barramentos, interferência ou necessidade de distribuição física. Não adicionar controladores preventivamente.
65. **Locomoção:** exclusivamente por rodas na parte inferior do corpo cilíndrico; não haverá pernas laterais. Motores, rodas e driver permanecem pendentes de dimensionamento pela massa, medidas internas, corrente de bloqueio e piso.
66. **Pan-Tilt:** um único conjunto Pan-Tilt dedicado à câmera. A proposta anterior de cúpula giratória e de segundo Pan-Tilt fica descartada; não reintroduzir sem nova decisão explícita.
67. **Comunicação sonora:** buzzer piezo passivo com padrões sonoros próprios; sem alto-falante e sem voz falada.
68. **Segurança:** sensores anticolisão e circuito de parada devem permanecer ligados ao ESP32 principal. A parada de emergência deve desabilitar fisicamente a tração, sem depender da ESP32-CAM, de rede ou de software de alto nível. Perda de câmera, GPS ou NFC não pode impedir a parada segura.
69. **Plano de validação atualizado:** primeiro validar o ESP32 principal em bancada com alimentação protegida, driver, motores, encoders e emergência; depois integrar periféricos um a um (sensores, NFC, GPS e Pan-Tilt); validar a ESP32-CAM separadamente e, por último, testar coexistência, interferência, consumo e falhas. Nenhum desses testes é declarado concluído por esta decisão documental.
70. **Documentação:** README, arquitetura, hardware e software foram alinhados à arquitetura V1 sem IA embarcada e sem três ESP32 Mini. Modelos exatos das placas, pinagem, bateria, motores, sensores, câmera e custos continuam pendentes de seleção e teste.

## 2026-12-11 — estudo de aproveitamento do M5Stack StackChan

71. **Referência técnica estudada:** M5Stack StackChan e sua documentação oficial. O projeto demonstra padrões úteis de interação expressiva, sensores, NFC, telemetria, eventos, feedback visual/sonoro, conectividade e atualização de firmware.
72. **Limite de escopo:** o StackChan será referência arquitetural, não uma troca de plataforma. Permanecem válidas as decisões de V1 de um ESP32 convencional principal, um ESP32-CAM independente, sem IA embarcada, sem microfone, sem alto-falante e sem voz falada.
73. **Recursos selecionados:** adotar conceitualmente uma camada de comportamento/feedback orientada a eventos, estados expressivos e catálogo de padrões para o buzzer passivo. Reaproveitar NFC como origem de eventos de checkpoint e monitoramento de bateria como origem de alertas.
74. **Recursos condicionais:** LED de status, IMU adicional, BLE/Wi-Fi de diagnóstico e OTA só poderão avançar após justificar custo, GPIO, consumo, segurança e necessidade real. Não adicionar tela, câmera adicional, servos de expressão, touch panel, microfones ou alto-falante à V1.
75. **Segurança preservada:** a camada de interação não terá autoridade sobre tração ou emergência. Nenhum evento de NFC, câmera ou rede pode autorizar movimento. A emergência física e anticolisão permanecem independentes de rede e feedback.
76. **Documentação criada:** `docs/estudo-stackchan.md` registra o mapeamento de recursos, arquitetura de eventos, catálogo inicial de feedback, riscos, plano incremental e critérios de aceitação.
77. **Estado de implementação:** esta fase é documental. Firmware, testes automatizados, ligação do buzzer, padrões sonoros, consumo e comportamento físico continuam **não implementados/não validados**.
78. **Próxima etapa proposta:** implementar em firmware, sem hardware novo, a máquina de estados não bloqueante de feedback e a interface de eventos; testar prioridades, TTL, deduplicação, cancelamento e overflow antes de integrar o buzzer físico.


## 2026-12-11 — primeira implementação do módulo de interação

79. **Código inicial criado:** `firmware/esp32/src/interaction/InteractionController.h/.cpp` implementa núcleo C++11 independente de Arduino-ESP32/ESP-IDF. O hardware do buzzer é abstraído por `BuzzerOutput`; nenhum GPIO foi presumido.
80. **Eventos implementados:** inicialização concluída, sistema pronto, checkpoint NFC, obstáculo, bateria baixa, falha de periférico e emergência.
81. **Controles implementados:** fila fixa de 8 eventos, prioridades validadas por tipo, origem validada, preempção de feedback inferior, TTL de 1 a 60000 ms, rejeição de timestamp futuro, deduplicação por tipo/correlationId em janela de 1500 ms, mute de alertas não críticos e preservação do alerta sonoro de emergência.
82. **Política de overflow:** se a fila estiver cheia, evento novo só substitui evento pendente de prioridade inferior. O retorno informa quando a fila está cheia. A emergência física não depende desta fila nem do buzzer.
83. **Padrões iniciais:** frequências/durações provisórias foram definidas apenas como valores de software para testes; não representam calibração acústica nem recomendação elétrica do buzzer final.
84. **Testes criados:** `tests/firmware/interaction_controller_test.cpp` cobre execução não bloqueante, TTL, timestamp futuro, deduplicação, preempção, overflow, mute, prioridade/origem inválidas e rollover do relógio. Os testes foram escritos, mas ainda não executados nesta atualização.
85. **Documentação atualizada:** README, instruções do firmware, estratégia de testes e estudo StackChan alinhados ao primeiro módulo de interação. Referências antigas a Orange Pi e reconhecimento de voz foram removidas do plano de testes vigente, sem apagar o histórico do diário.
86. **Limites:** framework, placa ESP32 exata, GPIO, buzzer, adaptador PWM/LEDC e integração com fontes reais de eventos continuam pendentes. O módulo não controla motores, não aciona a parada física e não pode autorizar movimento.
87. **Estado de validação:** código e testes host-side escritos; compilação, execução automatizada, build para ESP32 e ensaios físicos **não validados**.
88. **Próximo passo:** executar os testes C++11 em host; corrigir qualquer falha; depois selecionar framework/placa e implementar o adaptador físico do buzzer sem alterar a autoridade de segurança do controlador.


89. **Validação automatizada adicionada:** criado `.github/workflows/interaction-host-tests.yml`, com compilação C++11 usando `-Wall -Wextra -Werror -pedantic` e execução dos testes host-side em pull requests para `main`, pushes em `main` e acionamento manual.
90. **Estado do CI:** workflow criado nesta branch; execução e resultado ainda aguardam confirmação do GitHub Actions. Não declarar aprovação antes de consultar a execução.

91. **Ajuste após revisão lógica:** a preempção agora ignora eventos de prioridade superior que já expiraram na fila. Foi acrescentado teste host-side para evitar que um alerta crítico vencido interrompa um padrão ainda válido.
92. **Cobertura de testes:** nove funções de teste foram escritas; nenhuma é declarada aprovada até execução real do workflow/compilador.
93. **CI pendente:** a consulta ao GitHub Actions não retornou execução nem status para os commits consultados. Verificar se Actions está habilitado no repositório e se o workflow foi disparado; não presumir sucesso.

## 2026-12-11 — regra permanente de sincronização da lista de compras

94. **Regra aprovada pelo usuário:** toda vez que qualquer arquivo, código, configuração ou documentação do repositório NEXUS BOT for modificado, a lista de compras do projeto também deverá ser revisada e atualizada na mesma frente de trabalho.
95. **Atualização obrigatória da lista:** revalidar preços, disponibilidade e links dos componentes já listados; pesquisar alternativas mais acessíveis na Shopee e no TikTok Shop; registrar novas opções relevantes e comparar o custo total quando frete, impostos e cupons estiverem disponíveis.
96. **Critério de escolha:** priorizar o menor custo total que atenda aos requisitos técnicos e de segurança. Não recomendar componente apenas por ser o mais barato quando houver risco de incompatibilidade, capacidade insuficiente ou baixa confiabilidade.
97. **Rastreabilidade:** identificar preço e data da consulta, loja/anúncio, link, variações relevantes e ressalvas técnicas. Distinguir preço confirmado de estimativa, anúncio indisponível e marketplace sem resultado verificável. Não inventar links ou valores.
98. **Dependências técnicas:** itens que dependam de medidas do barril, massa, corrente de partida/bloqueio dos motores, tensão, autonomia ou seleção de outros componentes devem permanecer marcados como aguardando especificação; não liberar compra prematuramente.
99. **Orçamento:** manter R$ 800 como meta histórica de orçamento da V1 e acompanhar o subtotal confirmado, itens pendentes, frete/tributos e margem restante. Não apresentar subtotal parcial como custo final do robô.
100. **Limite de atualização:** não há monitoramento automático contínuo garantido. A revisão de preços e opções deverá ocorrer sempre que houver modificação do repositório e sempre que a lista for retomada; valores só serão chamados de atuais após nova consulta.
101. **Estado desta regra:** registrada como procedimento obrigatório de continuidade. A atualização da lista deve acompanhar cada modificação do repositório, e não ficar para uma revisão futura isolada.


## 2026-12-11 — continuidade da auditoria e estudo RuView

102. **CI confirmado:** o workflow `Interaction host tests` executou no GitHub Actions para o commit `4f14824a85cab85cd6f9350d91f167f61e1f2008` e terminou com conclusão `success`. Isso valida a compilação C++11 host-side e os testes desse workflow; não valida build na placa nem hardware físico.
103. **Correção lógica do mute:** a auditoria identificou que eventos não críticos já enfileirados poderiam tocar depois de um ciclo rápido de mute/desmute. O controlador agora descarta eventos pendentes não críticos ao ativar mute e preserva eventos críticos. Foi acrescentado teste de regressão; a nova alteração aguarda CI.
104. **RuView analisado:** repositório `ruvnet/RuView`, baseado em Wi-Fi CSI. O firmware documenta ESP32-S3 como alvo de produção e C6 como experimental; ESP32 original/C3 não são alvos suportados para o pipeline CSI principal. Não integrar ao ESP32 convencional da V1.
105. **Decisão de arquitetura:** RuView fica como pesquisa futura e não entra na lista de compras nem no firmware V1. Uma eventual prova de conceito exigiria nós independentes, AP compatível, host de processamento e ensaios fixos; não substitui anticolisão.
106. **Limitações de evidência:** sinais vitais e pose são tratados como experimentais. O benchmark de pose citado no estudo registra PCK@20 de 3,0% no ensaio inicial descrito pelo próprio projeto, abaixo da meta de 35%. Não usar essas inferências para segurança ou decisões críticas.
107. **Estado de PR:** PR #4 permanece aberto e não mesclado. A execução anterior do CI passou; a nova alteração de mute ainda precisa de execução. Build ESP32 e validação física permanecem não validados.
108. **Próxima prioridade:** aguardar CI da correção de mute; depois ampliar os testes de borda (TTL exatamente no limite, fila crítica, mute durante padrão ativo, overflow e rollover) antes de criar adaptador físico do buzzer.


## 2026-12-12 — inclusão do radar de presença humana HLK-LD2410C

109. **Componente selecionado para protótipo:** Hi-Link HLK-LD2410C, radar FMCW de presença humana em 24 GHz. Quantidade prevista: 1 unidade. Situação: incluído na lista de compras; ainda não comprado nem validado fisicamente.
110. **Função aprovada:** atuar como gatilho de presença/micro movimento para iniciar a sequência de atenção do NEXUS. O ESP32 principal recebe estado/dados por UART e, opcionalmente, GPIO OUT; aplica filtragem, histerese, cooldown e temporização de ausência.
111. **Atenção visual:** após presença confirmada, a ESP32-CAM pode fornecer imagem para localização visual; a posição da pessoa no quadro orienta o único Pan-Tilt da câmera. O radar não fornece direção angular e não identifica pessoas.
112. **Montagem:** radar fixo na frente do barril, separado do Pan-Tilt, com janela/carenagem não metálica. A estrutura metálica pode bloquear/refletir 24 GHz; vibração, rotação, motores, servos e conversores podem gerar interferência/falsos positivos e precisam de teste.
113. **Parâmetros de referência:** 5 V DC, fonte com capacidade superior a 200 mA, corrente média publicada de aproximadamente 79 mA, UART/GPIO com nível lógico 3,3 V, alcance configurável publicado de 0,75 a 6 m, resolução de 0,75 m e campo aproximado de ±60°. Confirmar manual, revisão e pinout da unidade recebida.
114. **Energia:** consumo médio de referência estimado em 0,395 W no barramento de 5 V, aproximadamente 1,9 Wh por dia se ligado continuamente, sem perdas de conversão. Medir consumo real e impacto na autonomia.
115. **Limites de segurança:** HLK-LD2410C não é sensor anticolisão, não controla tração, não substitui bumpers/sensores de distância e não aciona emergência. Falha do radar deve desabilitar apenas a função de atenção.
116. **Limite de escopo V1 preservado:** sem adicionar microcontrolador; radar conecta ao ESP32 principal. Mantidos ESP32-CAM independente, um único Pan-Tilt e buzzer passivo. Microfone, alto-falante, voz falada e conversação não entram nesta atualização.
117. **Lista de compras sincronizada:** adicionada uma unidade do HLK-LD2410C. Consulta de 2026-12-12: anúncio multivariante Shopee R$ 10,41–27,55 (variante LD2410C deve ser selecionada/confirmada); referência de acompanhamento AliExpress R$ 31,09 consultada em 09/12, não checkout ao vivo; SmartKits R$ 59,90. TikTok Shop sem anúncio verificável nesta consulta. Frete, tributos, estoque e variante final pendentes.
118. **Documentação criada/atualizada:** criado `docs/estudo-hlk-ld2410c.md`; atualizados arquitetura, lista de compras e README. Todas as alterações nesta frente estão na branch `feat/stackchan-inspired-interaction`, PR #4, sem mesclar.
119. **Plano de validação:** bancada elétrica/UART/GPIO; detecção em movimento e parada; ajuste de zonas/sensibilidade/ausência; ensaio com janela do barril; falsos positivos durante movimento/vibração; coexistência com câmera/Wi-Fi; corrente e autonomia. Nenhum desses testes é declarado concluído.


## 2026-12-12 — arquitetura inicial do firmware ESP32 e filtro de presença

120. **Arquitetura de código iniciada:** criada a especificação modular em `docs/arquitetura-firmware-esp32.md`. O ESP32 convencional permanece controlador principal; ESP32-CAM independente cuida apenas de vídeo; Hi-Link HLK-LD2410C liga-se ao ESP32 principal por UART (GPIO OUT opcional).
121. **Módulo implementado:** criado `firmware/esp32/src/presence/PresenceController.h/.cpp`, C++11 portátil e sem dependência de Arduino-ESP32/ESP-IDF. Recebe observações normalizadas, confirma presença por 600 ms, aplica histerese de ausência de 2500 ms e sinaliza amostra stale após 1500 ms. Esses tempos são parâmetros iniciais de software, sujeitos a calibração em ensaios reais.
122. **Contrato de segurança:** quadro inválido/parcial não é tratado como ausência; perda de amostras não apaga silenciosamente a última presença. O controlador de presença não chama câmera, Pan-Tilt, buzzer ou motores. A camada de aplicação deverá consumir as transições Detected/Cleared.
123. **Testes criados:** `tests/firmware/presence_controller_test.cpp` cobre debounce, detecção transitória, histerese, retorno durante limpeza, quadros inválidos, sensor stale, telemetria de distância e rollover de millis(). Um teste smoke C++11 executado no ambiente de trabalho passou; execução completa pelo GitHub Actions permanece pendente.
124. **CI atualizado:** workflow `.github/workflows/interaction-host-tests.yml` compila e executa testes de interação e presença com C++11 e warnings tratados como erros. Incluídos caminhos de disparo para o novo módulo e teste.
125. **Documentação sincronizada:** atualizado README principal e `firmware/esp32/README.md`; criado `docs/arquitetura-firmware-esp32.md`.
126. **Limites deliberados:** não foi criado main.cpp, PlatformIO/ESP-IDF config, pinagem ou driver UART real. Modelo exato da placa ESP32, framework, baud rate/protocolo do radar, driver de motores, servos e câmera ainda não estão confirmados. Implementar esses detalhes agora exigiria presumir hardware e protocolo não validados.
127. **Validação pendente:** CI após os novos commits; parser real do HLK-LD2410C com quadros capturados/documentados; compilação para placa física; teste elétrico, RF, janela frontal, vibração, falsos positivos, câmera/Pan-Tilt e autonomia. Nada disso é declarado concluído.

128. **CI confirmado:** GitHub Actions run #23 no commit `7c6e0f70e91018550d291af1b0e12a1ee70808ff` concluiu com **success**. Passaram compilação C++11 e execução dos testes de interação e do PresenceController. Isso valida a lógica host-side, não o parser UART, firmware para a placa ou hardware físico.


## 2026-12-12 — consolidação documental do projeto

129. **Fonte de verdade criada:** docs/estado-atual.md consolida arquitetura V1, implementação, pendências e validação. Entradas antigas preservadas como histórico; decisões posteriores prevalecem.
130. **Índice documental criado:** docs/README.md organiza documentos por requisitos, arquitetura, hardware, mecânica, elétrica, segurança, firmware, integração, testes, estudos e governança.
131. **Documentos novos:** requisitos, ADRs, mecânica, segurança, integração, plano de testes e glossário.
132. **Conflitos corrigidos:** referências operacionais antigas à Orange Pi/IA removidas dos documentos vigentes; pastas software/AI, assistant e memory marcadas fora do escopo V1.
133. **UART revisada:** removido o link Orange Pi↔ESP32 como interface atual. A UART do radar depende do manual/revisão física do HLK-LD2410C.
134. **Validação corrigida:** StackChan, firmware e README distinguem CI host-side aprovado de build para placa e validação física pendentes.
135. **BOM revisada:** Shopee consultada em 12/12. ESP32 WROOM-32 a partir de R$ 15,32 em resultado internacional e opções nacionais em torno de R$ 39,90–47,49; ESP32-CAM OV2640 a R$ 81,70 (anúncio esgotado), R$ 107,26 (anúncio direto) e variantes de categoria a partir de R$ 45,38. TikTok Shop sem oferta verificável. Valores não são checkout e não autorizam compra.
136. **Limite:** não houve mudança de hardware selecionado, pinagem, firmware de placa, parser de radar ou circuito elétrico. Nenhum teste físico executado nesta atualização.
137. **Branch/PR:** alterações documentais permanecem em feat/stackchan-inspired-interaction, PR #4 aberto e sem merge.


138. **Revisão final de documentação:** atualizados também o guia do módulo de interação e a estratégia geral de testes; corrigido o estado pendente dos testes host-side, que já haviam passado no CI #23. Corrigida a formatação da seção de revisão da lista de compras.
139. **Integridade da documentação:** o índice docs/README.md aponta para os documentos criados e revisados; README raiz e README do firmware remetem à fonte de verdade atual. A revisão de documentação não altera código de firmware nem comprova integração física.
