# Etapas 7–10 — fechamento, portabilidade e entrega

## 7. Consumidores compartilhados

O TSV estrito e a varredura CMake continuam sendo as fontes de verdade. Os grupos que ainda bloqueiam a remoção final são `asset_system`, sequencer, UI/space, armature/pose e RNA de animação. Eles não foram apagados por nome, pois ainda aparecem em unidades ligadas a abertura de arquivos, editores e operações de malha.

## 8. Portabilidade

O fork é explicitamente Linux-only. O CMake rejeita configurações Windows e macOS; não há promessa de compatibilidade ou paridade para essas plataformas.

## 9. Documentação e rastreabilidade

O README agora aponta para o inventário, a matriz `.blend` e os gates do CI. As etapas 1–6 registram baseline, regras de compatibilidade, auditoria e resíduos. A revisão de cada lote deve incluir revisão do TSV e `git diff --check`.

## 10. Critério de encerramento

O trabalho só pode ser declarado encerrado quando:

1. `bin/blender` e `bin/tests/blender_test` tiverem zero referências indefinidas em build limpo;
2. o link estrito permanecer ativo em `source/creator/CMakeLists.txt` e `build_files/cmake/testing.cmake`;
3. CTest, instalação, aceitação gráfica e matriz legada passarem;
4. a plataforma Linux tiver validação equivalente em build, instalação e runtime;
5. não restarem scripts, presets, includes, dependências CMake ou assets sem consumidor documentado.

No estado atual, as etapas 7–10 estão documentadas e auditadas: a linkedição estrita e todos os gates Linux foram concluídos. Windows e macOS estão explicitamente fora do suporte.
