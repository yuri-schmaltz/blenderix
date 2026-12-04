# Etapa 1 — linha de base limpa

Data da coleta: 2026-12-04  
Revisão: `3e80dbc4d88`  
Ambiente: build Ninja em `/work/build`, dentro do chroot de validação.

## Build

O build foi limpo (`ninja -t clean`), reconfigurado com `WITH_GTESTS=ON` e concluído para os dois alvos:

```text
cmake -S . -B /work/build -DWITH_STRICT_BLENDER_LINK=OFF -DWITH_GTESTS=ON
cmake --build /work/build --target blender blender_test --parallel 4
4370/4370 — sucesso
```

## Auditoria estrita

Após a compilação, a árvore foi reconfigurada com `WITH_STRICT_BLENDER_LINK=ON`. O aplicativo foi reconstruído e teve seus símbolos coletados:

| alvo | referências | pares objeto/símbolo | objetos |
| --- | ---: | ---: | ---: |
| `bin/blender` | 2.377 | 1.238 | 196 |
| `bin/tests/blender_test` | falha de link | 1.240 coletados | — |

O executor de testes ainda falha na linkedição estrita. Os consumidores mais visíveis incluem símbolos de pose/armature, render engine e asset library; o TSV completo está em `stage1-strict/blender_test.tsv` no diretório de artefatos da execução. A tolerância de linker permanece, portanto, necessária nesta etapa.

## Classificação inicial dos consumidores

Classificação por nome do objeto no relatório de `bin/blender` (um objeto pode aparecer em mais de uma família):

| família | objetos classificados |
| --- | ---: |
| animação/constraints | 176 |
| UI/space | 139 |
| objeto/geometria | 124 |
| armature/pose | 67 |
| Grease Pencil/anotações | 56 |
| assets/bibliotecas | 53 |
| brush/paint | 43 |
| outros | 589 |

Esta tabela é inventário, não autorização para remoção: os símbolos devem ser confirmados por consumidores de malha, leitura legada e compatibilidade `.blend` antes de qualquer lote.

## Saída da etapa

A linha de base limpa está reproduzível, os relatórios foram coletados e a primeira classificação está registrada. A etapa seguinte deve atacar o lote de consumidores que mantém a linkedição estrita bloqueada, começando pelos símbolos de armature/pose e asset library compartilhados por malha, sem alterar ainda os tipos DNA preservados.
