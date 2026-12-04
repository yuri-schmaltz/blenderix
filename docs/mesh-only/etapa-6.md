# Etapa 6 — resíduos de build, CI e runtime

## Resultado da revisão

Os gates auxiliares do CI foram executados localmente:

```text
python3 -m unittest discover -s build_files/ci -p 'test_*.py' -v
6 testes — OK
```

O workflow Linux exige, na mesma execução, os alvos `blender` e `blender_test`, CTest, instalação, smoke test de malha, matriz de arquivos legados e aceitação gráfica com reabertura. Os dois alvos foram validados com linkedição estrita e TSVs vazios; `--unresolved-symbols=ignore-all` foi removido da configuração.

O CTest (18/18), o smoke test instalado, a matriz legada e a aceitação gráfica passam. A aceitação gráfica foi validada sob `xvfb` com Mesa `llvmpipe`, incluindo edição, exportação/importação e reabertura do `.blend`.

## Inventário residual

Uma varredura dos fontes ainda encontra referências que não podem ser removidas como simples resíduos porque atravessam consumidores compartilhados:

| área | arquivos com referência |
| --- | ---: |
| RNA de ação/animação/FCurve/NLA | 7 |
| RNA de Grease Pencil | 5 |
| RNA de armature/pose | 2 |
| asset system/catalogs | 60 |
| sequencer/sequence | 267 |

Essas contagens são triagem por texto, não uma autorização de exclusão. Cada item precisa ser associado a um alvo CMake e a um consumidor no TSV estrito; tipos DNA, migrações e includes usados para abrir malhas legadas permanecem protegidos.

## Pendências para zerar a etapa

1. Separar os consumidores de `asset_system` e sequencer que ainda chegam ao editor de arquivos e à UI.
2. Remover aliases `INTERFACE` e includes somente depois de os consumidores CMake desaparecerem.
3. Repetir build limpo, link estrito, instalação e matriz `.blend` após cada lote.
4. Manter o link estrito padrão e monitorar novos consumidores nas plataformas adicionais.

Não foram removidos assets, keymaps ou fontes nesta rodada, pois a revisão mostrou uso potencial em fluxos de malha, preferências legadas ou runtime instalado.
