# Software e firmware — escopo vigente

A V1 é embarcada e não usa Orange Pi, Raspberry Pi, LLM ou IA embarcada. O ESP32 convencional é o controlador principal; a ESP32-CAM é independente e dedicada ao vídeo.

## Firmware principal
Responsabilidades planejadas: tração, encoders, anticolisão, emergência, GPS, NFC, sensores ambientais, radar de presença, Pan-Tilt, energia, buzzer e diagnóstico. A implementação deve ser modular, não bloqueante e orientada a estados/eventos. O supervisor local valida movimento.

## Câmera
A ESP32-CAM terá firmware separado para captura/transmissão. Não controla motores nem participa da emergência. Variante, protocolo, taxa de quadros e integração ainda precisam de seleção e testes.

## Estrutura atual
Veja o README do firmware ESP32 e a arquitetura do firmware em docs. Apenas InteractionController e PresenceController estão implementados como módulos portáteis; drivers e firmware completo ainda não existem.

## Segurança
Emergência física independente, boot com motores desabilitados, timeout local, sem retomada automática após reset/reconexão. Falha de câmera, GPS, NFC, radar ou buzzer não pode impedir parada segura. Testes host-side não equivalem a build na placa ou teste físico.
