# Firmware ESP32

Firmware do controlador embarcado do NEXUS BOT.

## Módulos

- `src/interaction/InteractionController.h/.cpp`: fila limitada de eventos e máquina de estados não bloqueante para feedback pelo buzzer.
- `src/presence/PresenceController.h/.cpp`: filtro temporal de presença do radar Hi-Link HLK-LD2410C; recebe observações já normalizadas e não faz parsing UART.
- O adaptador físico do buzzer ainda não foi conectado porque o modelo do ESP32, a pinagem e o componente piezo não foram selecionados.

## Módulo de interação

O módulo é C++11 portátil e não depende de Arduino-ESP32 nem ESP-IDF. A aplicação fornece uma implementação de `BuzzerOutput` com `tone(frequencyHz)` e `silence()`, e chama `tick(millis())` continuamente no loop/tarefa de baixa prioridade.

Regras:
- Eventos carregam tipo, origem, timestamp monotônico, TTL, correlação e prioridade.
- Origem e prioridade são validadas por tipo de evento; eventos inconsistentes são rejeitados.
- Fila fixa de 8 itens; uma prioridade maior pode substituir o item pendente de menor prioridade.
- Dedupe por tipo + correlationId durante 1500 ms, quando correlationId não é zero.
- TTL aceito entre 1 e 60000 ms; eventos expirados ou com timestamp aparentemente futuro são rejeitados.
- Prioridades maiores interrompem feedback de prioridade inferior.
- Silenciar descarta eventos não críticos; emergência mantém o feedback sonoro.
- O módulo só emite feedback. Não controla motores, driver, emergência física ou sensores de segurança.

### Integração conceitual

```cpp
class BoardBuzzer : public nexus::interaction::BuzzerOutput {
 public:
  void tone(uint16_t frequencyHz) override {
    // Implementar com periférico PWM/LEDC após confirmar placa e GPIO.
  }
  void silence() override {
    // Desligar saída PWM.
  }
};

BoardBuzzer buzzer;
nexus::interaction::Controller interaction(buzzer);

// No loop/tarefa:
// interaction.tick(millis());

// Exemplo: publicar depois que o módulo NFC confirmar um checkpoint.
// Event e Priority devem corresponder ao tipo/origem definidos no header.
```

Não copiar o exemplo como firmware completo: a inicialização de PWM, GPIO, frequência, resolução e polaridade depende do hardware selecionado. Não ligar buzzer desconhecido diretamente ao GPIO; seguir `docs/eletrica.md`.

## Testes locais

Com um compilador C++11:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -pedantic \
  tests/firmware/interaction_controller_test.cpp \
  firmware/esp32/src/interaction/InteractionController.cpp \
  -o /tmp/nexus-interaction-test
/tmp/nexus-interaction-test
```

Os testes são host-side com buzzer simulado. Eles não substituem compilação para a placa, testes de temporização, validação elétrica ou ensaio físico.

## Estado

- [x] Núcleo de eventos e feedback implementado sem dependência de framework.
- [x] Testes unitários host-side escritos para fila, prioridade, preempção, TTL, deduplicação, mute, origem e rollover do relógio.
- [x] Compilar e executar testes host-side C++11 no GitHub Actions; run #23 registrado como success. Isso não valida o adaptador físico nem a placa.
- [ ] Selecionar framework, modelo de ESP32, buzzer e GPIO.
- [ ] Implementar adaptador PWM/LEDC e testar com buzzer simulado na placa.
- [ ] Integrar eventos reais de NFC, bateria, obstáculos e diagnóstico.
- [ ] Medir corrente, audibilidade, latência e impacto no loop de controle.

O filtro de presença usa confirmação inicial de 600 ms, histerese de ausência de 2500 ms e estado de saúde separado; amostras ficam stale após 1500 ms. São parâmetros provisórios, a calibrar com o radar montado.\n\nTudo que não foi executado em hardware permanece **não validado**.
