# Escopo e linha de base da remoção de funcionalidades

A revisão de referência é `3e80dbcd4d8806d143746b544eeb9ae6eec84140`. O escopo protege operações sobre a malha, a infraestrutura usada por essas operações e a leitura de dados legados necessários para recuperá-las.

## Linha de base da linkedição estrita

| Alvo Linux | Ocorrências | Pares objeto/símbolo | Objetos |
|---|---:|---:|---:|
| `bin/blender` | 2.751 | 1.470 | 210 |
| `bin/tests/blender_test` | 2.741 | 1.467 | 210 |
| União dos alvos | | 1.472 | 211 |

A união inclui 1.465 pares comuns, cinco exclusivos do aplicativo e dois exclusivos do executor de testes. Os cinco do aplicativo vêm de argumentos de render. Os dois dos testes estão em `abstract_hierarchy_iterator.cc.o` e apontam para animação e partículas. Dos 1.472 pares, 694 são atribuídos a objetos cujo nome começa com `rna_`. O arquivo gerado identifica o consumidor usado pelo linker. A decisão sobre a funcionalidade também depende do ponto de entrada que alcança o consumidor.

A medição vem da [auditoria manual do commit](https://github.com/yuri-schmaltz/blenderix/actions/runs/46918885008). O [artefato original](https://github.com/yuri-schmaltz/blenderix/actions/runs/46918885008/artifacts/15631481165) contém o resumo, os dois logs e os dois TSVs. SHA-256 do ZIP publicado: `91f7adb7ba7ab50e229bc289fb927ca26b7bfbc84f3433efc33f469e4e493f9d`. O [TSV consolidado](strict-link-3e80dbc.tsv) guarda cada par com os alvos em que apareceu. O sucesso do job indica que a coleta foi concluída. Ambos os alvos apresentaram símbolos indefinidos.

Para reproduzir, usar a revisão acima e a preparação do [workflow de auditoria](../../.github/workflows/strict-link-audit.yml), com as dependências fixadas, os assets restaurados, Ninja, `WITH_GTESTS=ON` e `WITH_STRICT_BLENDER_LINK=ON`. Construir `bf_intern_dualcon` antes dos alvos auditados. A partir de uma árvore equivalente configurada em `../build`:

```bash
ninja -C ../build bin/blender > blender.log 2>&1
python3 build_files/ci/collect_undefined_symbols.py blender.log \
  --ninja-target bin/blender --output blender.tsv
ninja -C ../build bin/tests/blender_test > blender_test.log 2>&1
python3 build_files/ci/collect_undefined_symbols.py blender_test.log \
  --ninja-target bin/tests/blender_test --output blender_test.tsv
```

Nessa revisão, executar o coletor após cada falha de Ninja. Em revisões futuras, se o alvo linkar, registrar zero e criar um TSV vazio, como faz o workflow. Comparar conjuntos de pares por alvo com a linha de base e investigar tanto os pares novos quanto a retirada de pares em caminhos de malha.

## Inventário e decisões por subsistema

As ações de remoção abaixo descrevem o destino do código. Na coluna de arquivos, o descarte é o tratamento pretendido para o lote correspondente, salvo onde há confirmação explícita. O [registro de tipos ID](../../source/blender/blenkernel/intern/idtype.cc) e a [leitura de modificadores](../../source/blender/blenkernel/intern/modifier.cc) são os pontos de referência para confirmar o comportamento real antes de reduzir o DNA.

| Subsistema | Entradas e consumidores a inspecionar | Decisão de escopo e impacto na malha | Abertura, salvamento e reabertura de `.blend` |
|---|---|---|---|
| Animação, drivers, NLA e rigging | Menus da 3D View, `rna_action`, `rna_fcurve`, `rna_nla`, `rna_pose`, `bpy_rna_anim`, `constraint.cc`, depsgraph, relação com ossos em Hook | Remover edição e avaliação de animação e rig. Preservar transformações estáticas, parenting de malha e Empty, shape keys e Hook sem osso | Descarte de câmera e animação observado nas amostras mistas. Validar a remoção de referências a rig, drivers e constraints sem perder os valores estáticos de malha |
| Física, campos e partículas | `rna_rigidbody`, `rna_particle`, `rna_object_force`, `depsgraph_physics.cc`, `object.cc` | Remover simulação, edição de campos e partículas, caches de simulação e dependências correspondentes. Preservar edição estática e avaliação dos deformadores de malha | Descartar sistemas, caches e vínculos de simulação. Preservar a geometria de malha gravada |
| Render offline, câmera, luz, mundo e Freestyle | CLI em `creator_args.cc`, menus Cameras, `rna_render`, `rna_camera`, `rna_light`, `rna_linestyle`, `depsgraph_light_linking.cc` | Remover render offline e autoria desses tipos. Preservar navegação, seleção, shaders, imagens e recursos exigidos pelo Workbench e overlays, incluindo a análise de `eevee::lut::blue_noise` | Câmera descartada nas amostras mistas. Validar que referências de render são limpas e que cena, coleções e malhas sobrevivem |
| Materiais, texturas e cor | `rna_material`, `rna_texture`, `MOD_displace`, `MOD_warp`, `MOD_weightvg*`, `editmesh_tools.cc`, OBJ e FBX | Remover autoria de shaders e render. Preservar dados de slot, índices de faces, atributos de cor, leitura de imagens e a parte da avaliação de textura de que dependem os modificadores protegidos | Preservar a associação e os índices necessários aos fluxos suportados. Validar referências a materiais e texturas ausentes na leitura e no round-trip |
| Nós, compositor e Geometry Nodes | `rna_nodes_*`, `rna_nodetree`, `node_tree_update.cc`, `bake_items_serialize.cc`, scripts e inputs de nós | Remover autoria e execução de grafos fora do escopo e bake de Geometry Nodes. Preservar atributos, componentes de malha e operações geométricas chamados diretamente pelos fluxos protegidos | Descartar grafos e caches sem avaliação. Preservar malhas já gravadas, dados de modificadores suportados e a migração de auto smooth |
| Curvas, texto, superfícies, metaball, lattice, point cloud e volumes | `rna_curve`, `rna_curves`, `rna_vfont`, `rna_meta`, `rna_lattice`, `rna_pointcloud`, `rna_volume`, `mesh_convert.cc`, OBJ NURBS e modos de Array | Remover autoria e avaliação desses objetos, conversões exclusivas e exportação NURBS. Preservar operações de malha que usam perfis, malhas auxiliares ou modos independentes desses tipos | Descartar os tipos de objeto fora do escopo sem invalidar malhas na mesma cena. Validar referências a curvas e lattice nos modificadores e preservar perfis de Bevel |
| Grease Pencil, anotações e máscaras | Menus da 3D View, `rna_grease_pencil`, `rna_annotations`, `rna_mask`, `screen_ops.cc`, `editmesh_fit_edge_loops_to_annotation.cc` | Remover autoria de desenhos e máscaras. Retirar a variante de edição que exige uma anotação como entrada, preservando edição de arestas e Knife Project com entradas de malha | Descartar dados e referências de desenho. Verificar que uma cena mista continua com as malhas editáveis |
| Escultura, pincéis e pintura | `rna_sculpt_paint`, `rna_brush`, PBVH, `mesh_data_update.cc`, `object_multires_modifier.cc`, `mesh_only_runtime_stubs.cc` | Retirar UI, pincéis e modos cuja implementação foi desativada. Preservar Multires, atributos de cor, grupos de vértices e a edição de malha que consome esses dados | Preservar a geometria, os dados de Multires e os atributos de malha. Descartar estado de sessão, pincéis e paletas sem uso |
| Sequenciador, mídia, tracking e áudio | `rna_sound`, `rna_speaker`, `scene.cc`, backups do depsgraph e stubs em `mesh_only_runtime_stubs.cc`. RNA específico de sequenciador, Movie Clip e tracking já retirado | Remover consumidores residuais de sequência, reprodução, tracking e áudio. Preservar leitura e gravação de imagens quando usadas pela malha ou por sua visualização | Preservar DNA exigido pela leitura. Descartar mídia, strips, tracks e áudio sem interferir na cena ou nas imagens usadas pela malha |
| Assets e projetos | `rna_asset`, `rna_blender_project`, jobs de bibliotecas de assets no File Browser, `asset_edit.cc`, preferências e drag-and-drop | Remover autoria, catálogos, bibliotecas remotas e entradas de assets desativadas. Preservar File Browser, abertura, Append e bibliotecas `.blend` vinculadas | Metadados de asset já são zerados pelo leitor. Preservar links de bibliotecas comuns e caminhos relativos no round-trip |
| Editores ausentes, áreas, preferências, XR e Python | `rna_space`, `screen_ops.cc`, `screen_context.cc`, `rna_userdef`, `rna_xr`, menus e keymaps Python, `bpy.cc` | Remover registros, contexto e gatilhos de editores ausentes, VR e integrações exclusivas. Preservar Python para malha, atalhos ativos, workspace, undo, seleção e a interface usada pela edição | Mapear áreas legadas sem suporte para uma área válida quando necessário. Preservar workspaces e dados de cena que a edição usa |
| Infraestrutura compartilhada e importação/exportação | `object.cc`, `object_update.cc`, `rna_main`, depsgraph, remapeamento de IDs, `abstract_hierarchy_iterator.cc`, OBJ, PLY, STL e FBX | Preservar a infraestrutura de cena, malha, coleções e vínculos. Retirar ramificações para tipos removidos e substituir dependências usadas diretamente pelos fluxos protegidos | Preservar topologia, atributos, shape keys, propriedades personalizadas, bibliotecas e modificadores suportados. Validar arquivos mistos e o round-trip de cada formato mantido |

As referências a RNA aparecem na [lista do gerador](../../source/blender/makesrna/intern/CMakeLists.txt). Os menus e registros da 3D View ficam em [space_view3d.py](../../scripts/startup/bl_ui/space_view3d.py). Alvos `INTERFACE` de subsistemas retirados permanecem no [CMake dos módulos](../../source/blender/CMakeLists.txt). Qualquer símbolo compartilhado deve ser rastreado até a operação concreta antes de remover a chamada.

## Fluxos de malha protegidos

| Fluxo | Evidência atual | Verificação nos lotes que o afetam |
|---|---|---|
| Edição e seleção de malha, visualização e Properties | A aceitação gráfica cria a malha, alterna modos, subdivide, redesenha e percorre as abas | Exercitar seleção e edição por vértice, aresta e face. Conferir geometria e desenho após a operação e a reabertura |
| Transformações, parenting e undo/redo | Entradas compiladas. A aceitação gráfica atual não faz um ciclo de undo/redo nem compara matrizes | Mover, rotacionar e escalar objeto e seleção em modo de edição. Conferir coordenadas, hierarquia de malhas e estados antes e depois de undo/redo |
| UV e atributos | Menus UV e atributos de malha presentes. A aceitação gráfica atual não verifica edição UV | Preservar camadas UV, edição por operações disponíveis e round-trip de coordenadas. Validar atributos de cor, normais, grupos de vértices e shape keys quando o lote os tocar |
| Modificadores de malha | Bevel verificado em legado, aplicação de modificador na aceitação gráfica e Remesh com DualCon na instalação | Usar a [lista de modificadores registrados](../../source/blender/modifiers/intern/MOD_util.cc) como inventário. Verificar os modos usados pela malha no build alvo, especialmente Array, Hook, Displace, Subsurf, Multires e os filtros por grupo de vértices quando afetados |
| Importação e exportação | OBJ, PLY e STL cobertos na aceitação gráfica. FBX está na árvore de I/O e requer verificação do fluxo de malha quando afetado | Preservar geometria, normais e atributos suportados por cada formato. Cobrir o caminho de malha FBX quando habilitado |
| Arquivos legados e bibliotecas | Nove amostras de 3.6.0 e 4.5.0 cobrem malha, Bevel, link e cenas mistas. A amostra 3.6.0 também cobre auto smooth | Abrir, salvar e reabrir. Conferir malha e vínculos, testar o descarte do tipo afetado e preservar os dados que esses arquivos conseguem carregar |

A validação de referência é o [CI Linux de `3e80dbc`](https://github.com/yuri-schmaltz/blenderix/actions/runs/46918863448), incluindo 18 suítes C++, instalação, [aceitação gráfica](../../build_files/ci/graphical_acceptance.py) e [amostras legadas](../../build_files/ci/legacy_blend.py). A etapa 4 transformou a observação de descarte de câmera e animação em asserções e acrescentou amostras direcionadas para referências carregadas por malhas. As verificações adicionais da tabela continuam como critérios para os lotes de remoção seguintes.
