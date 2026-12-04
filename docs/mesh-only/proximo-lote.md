# Próximo lote — resultado das seis etapas

## Classificação do bloqueio atual

Relatório extraído do TSV estrito do aplicativo (`stage1-strict/blender.tsv`):

| grupo | referências encontradas | principais consumidores |
| --- | ---: | --- |
| asset/library | 157 | `filelist_readjob_asset_library_remote`, `rna_asset_gen`, `filelist`, `filelist_sort` |
| sequencer/strip | 36 | `rna_nla_gen`, `rna_action_gen`, `rna_fcurve_gen`, `readfile` |
| UI/space | 77 | `rna_space_gen`, `rna_ui_gen`, `outliner_*`, `screen_context` |
| armature/pose | 144 | `rna_armature_gen`, `rna_pose_gen`, `constraint`, `object`, `pose_backup` |
| animation | 196 | `rna_action_gen`, `rna_fcurve_gen`, `rna_animation_gen`, `rna_nla_gen` |

Esses grupos se sobrepõem. A contagem não é soma de remoções possíveis: vários objetos são compartilhados por leitura de arquivos, parenting, modificadores ou edição de malha.

## Resultado por etapa

1. **Separação de consumidores:** concluída em nível de inventário; o TSV é a fonte para o próximo corte.
2. **Lote seguro:** nenhum novo corte aplicado sem prova de que não alcança malha ou compatibilidade `.blend`.
3. **Matriz `.blend`:** regras e fixtures existentes permanecem válidos; a execução depende da instalação completa do runtime.
4. **Auditoria estrita:** ainda falha nos dois alvos por símbolos compartilhados.
5. **Tolerância do linker:** mantida corretamente; removê-la agora quebraria o build normal.
6. **Multiplataforma:** Linux é a única plataforma validada; Windows/macOS continuam sem gates equivalentes.

## Próxima ação técnica

O próximo lote deve começar por `filelist_readjob_asset_library_*` e `rna_asset_gen`, removendo somente caminhos comprovadamente exclusivos de catálogo/asset. Depois de cada remoção: build limpo, CTest, instalação, fixtures legados e nova auditoria dos dois alvos.

## Primeiro corte aplicado

Foi restaurada uma implementação mínima de `BKE_pose_channel_find_name` em
`blenkernel/intern/action_compat.cc`. Ela é necessária por modificadores de malha
(`Hook`, `Mask` e `Warp`) e por consultas do depsgraph; não reintroduz RNA de
animação. O link estrito recompilado deixou de reportar esse símbolo. Em seguida,
os arquivos de asset remoto/Essentials foram retirados do alvo do File Browser.
O módulo de materiais foi restaurado a partir do upstream e ajustado ao snapshot
(incluindo `BKE_material_add` e atribuição de materiais para importadores). O
importador FBX deixou de criar luzes, mantendo objetos, malhas, materiais e
transformações. O log estrito caiu para 2.165 referências no aplicativo nesta
rodada. O exportador OBJ deixou de expor e compilar o caminho de curvas NURBS,
mantendo a conversão de curvas legadas para malha; o log caiu para 2.154
referências no aplicativo. O executor de testes ainda precisa do mesmo corte;
os bloqueios atuais concentram-se em `NodesEvalLog`, curvas/volumes internas e
paint/viewer.
