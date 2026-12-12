# Segurança do sistema — NEXUS BOT

**Princípio:** segurança de movimento é local, física e independente de rede, câmera ou IA. Este documento não é certificação de segurança.

## Autoridade
- ESP32 principal é a única autoridade da tração.
- Driver inicia desabilitado.
- Emergência física interrompe habilitação/energia da tração sem depender do ESP32.
- ESP32-CAM não tem autoridade sobre motores.
- Radar, GPS, NFC, Wi-Fi, BLE e buzzer não sobrepõem emergência.

## Estados seguros
| Condição | Resposta mínima |
|---|---|
| Boot/reset | Tração desabilitada; autoteste |
| Emergência | Corte físico; rearme consciente |
| Timeout/heartbeat perdido | Parada local e diagnóstico |
| Encoder inconsistente | Estado seguro conforme política |
| Anticolisão inválida | Não continuar movimento cego |
| Radar stale/inválido | Desabilitar atenção por radar; não alterar tração |
| GPS/NFC indisponível | Desabilitar apenas função dependente |
| Câmera/Pan-Tilt indisponível | Desabilitar atenção visual |
| Buzzer falhou | Registrar falha; emergência permanece |
| Reconexão | Não retomar movimento automaticamente |

## Análise preliminar de perigos
| Perigo | Causa | Mitigação | Evidência |
|---|---|---|---|
| Movimento inesperado | Reset/comando antigo/bug | Boot disabled, TTL, watchdog, sem auto-resume | Teste de falha |
| Colisão | Sensor cego/latência | Anticolisão dedicada e bumper | Ensaio de obstáculos |
| Tombamento | CG alto/curva | Bateria baixa, velocidade limitada | Estabilidade |
| Sobrecorrente/incêndio | Curto/motor bloqueado | BMS, fusível, cabos/driver dimensionados | Corrente/temperatura |
| Ruído/reset | Motor/servo/DC-DC | Domínios separados, filtragem | Ensaio sob carga |
| Aprisionamento | Rodas/eixos expostos | Carenagem e limites mecânicos | Inspeção |
| Falso positivo radar | Reflexão/vibração | Filtro e calibração | Matriz de falsos positivos |
| Perda de visão | Wi-Fi/iluminação | Visão não crítica | Teste de perda de vídeo |

## Radar
O **Hi-Link HLK-LD2410C Human Presence Radar 24 GHz** é apenas presença/atenção. Não é anticolisão, não identifica pessoas nem fornece direção angular. Dados inválidos/stale não significam ausência confirmada nem autorização de movimento.

## Regras de software
Validar origem, tipo, timestamp, TTL, faixa e estado; usar relógio monotônico; rejeitar valores inválidos; não bloquear o controle crítico; manter logs de falha; não expor movimento irrestrito via Wi-Fi/BLE. OTA futura exige imagem autenticada, rollback e recuperação testada.

## Liberação
Começar com fonte limitada, motores desconectados e emergência acessível; depois rodas suspensas e baixa velocidade em área isolada. Qualquer comportamento inesperado interrompe o ensaio. Não liberar autonomia antes de aprovar testes críticos.
