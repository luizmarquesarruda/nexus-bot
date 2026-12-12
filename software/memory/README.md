# Memória persistente — fora do escopo da V1

A V1 não possui computador host nem banco SQLite. A necessidade de armazenamento persistente ainda não foi definida para os requisitos embarcados atuais.

Se versão futura exigir histórico/configuração, avaliar primeiro NVS/flash do ESP32, retenção, desgaste, integridade, migração e recuperação. SQLite só deve ser considerado com host aprovado e justificativa medida. Não implementar armazenamento por inércia.
