# Interfaces seriais — estado e contrato preliminar

## Escopo atual
A V1 não possui Orange Pi, Raspberry Pi ou computador de alto nível. Portanto, não existe link host↔ESP32 aprovado nem protocolo de comando de movimento externo.

A UART prevista para o **Hi-Link HLK-LD2410C Human Presence Radar 24 GHz** é uma interface de sensor separada. Baud rate, configuração, formato de quadro e comandos devem ser confirmados no manual da revisão física antes do parser.

## Regras para UART do radar
- Não presumir baud rate/formato com base em módulos semelhantes.
- Ler bytes sem bloquear controle de tração.
- Dados parciais nunca significam ausência.
- Validar cabeçalho, comprimento, campos, finalização e checksum conforme fabricante.
- Descartar quadros malformados, tamanhos fora do limite e valores impossíveis.
- Gerar observações normalizadas somente após validação integral.
- Registrar revisão do manual e firmware do módulo usado.
- Medir taxa de quadros, timeout e latência na unidade física.

## Contrato futuro para link externo
Se controlador externo for aprovado em revisão futura, exigir framing e tamanho máximo, versão, sequência/anti-replay, TTL curto, ACK/códigos de rejeição, integridade, autenticação/autorização para rede, limites locais, timeout, STOP prioritário e ausência de retomada automática após reset/reconexão.

O ESP32 principal permanece autoridade final. Nenhum link externo pode escrever PWM/GPIO bruto ou contornar o supervisor.

## Testes
Quadros fragmentados, concatenados, truncados, ruído, comprimento inválido, checksum incorreto, campos inválidos, repetição, timeout, reset e perda de conexão. Fixtures devem vir de documentação oficial ou capturas reais identificadas.
