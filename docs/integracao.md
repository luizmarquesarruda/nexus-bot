# Plano de integração de subsistemas

Integração incremental: um subsistema por vez, com teste isolado antes da combinação.

1. Identificar modelo/revisão de ESP32 principal e ESP32-CAM; selecionar framework.
2. Montar base elétrica com fonte limitada, proteção, chave e emergência; sem motores.
3. Validar boot seguro, watchdog, timeout, STOP e intertravamento físico.
4. Testar motores individualmente com rodas suspensas; depois encoders e velocidade.
5. Integrar sensores anticolisão e bumpers, incluindo desconexão/falha.
6. Integrar buzzer, GPS, NFC e sensores ambientais individualmente.
7. Confirmar manual/revisão do **Hi-Link HLK-LD2410C Human Presence Radar 24 GHz**; implementar parser UART com quadros oficiais/capturados; calibrar PresenceController.
8. Validar ESP32-CAM isolada, stream, latência, alimentação e recuperação.
9. Validar Pan-Tilt e limites mecânicos separadamente.
10. Integrar presença → solicitação de quadro → localização visual → Pan-Tilt. Não atrelar a segurança.
11. Montar no barril; validar janela RF, fixação, chicotes, CG e ventilação.
12. Executar ensaios integrados de ruído, vibração, temperatura, consumo, autonomia e falhas.

## Contratos
Driver valida bytes/protocolo e produz observações tipadas; controladores de domínio filtram e publicam eventos; NexusApp coordena; SafetySupervisor tem precedência; MotionController recebe setpoints limitados; CameraLink não controla tração; InteractionController controla apenas feedback sonoro.

## Critério para avançar
Testes da etapa aprovados, falhas registradas, consumo/temperatura dentro dos limites, sem regressão de segurança e documentação/BOM/diário sincronizados.

## Dependências abertas
Placas, framework, pinagem, driver/motores/encoders, emergência, anticolisão, fonte de servos, protocolo de câmera e manual/revisão do radar. Não presumir esses dados.
