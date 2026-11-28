# Handoff — BlenderiX (fork "mesh-only" do Blender)

> Documento de retomada para o próximo agente/sessão.
> Repo: `/home/yuri/Documents/blenderix` — BlenderiX **1.0**, versão interna **5.4.0 alpha**,
> branch `main`, remote `origin` = `https://github.com/yuri-schmaltz/blenderix.git`.
> Última atualização: **2026-11-28**.

---

## 1. Objetivo

O fork é um **Blender enxuto para modelagem/manipulação de malhas 3D**. Tudo que não
serve a esse objetivo foi removido (implementação), mas o **DNA/RNA/enums** foram
mantidos para compatibilidade de `.blend`. A leitura executa migrações de malha e de
propriedades para arquivos legados; a migração legada geral continua removida.

Protocolo do projeto (regra de ouro):

> **Remove a implementação, mantém DNA/RNA/enum para compatibilidade de `.blend`.**
> Referência prática: commit `5d10e11434f` (remoção do editor Spreadsheet).

Marca do aplicativo: **BlenderiX** (logo, metainfo, ícone próprios — ver §7).

---

## 2. Estado atual (2026-11-28)

### Situação do repositório

| Item | Valor |
|---|---|
| Branch | `main` |
| Sync | `main` local com quatro commits à frente de `origin/main` |
| Último commit publicado | `6b6d0a7` Add render and RNA includes to the native test runner |
| CI da revisão publicada | [46176883191](https://github.com/yuri-schmaltz/blenderix/actions/runs/46176883191) — **sucesso** (job `build`) |

Os quatro commits locais (`37fc058`, `51448a6`, `f795044`, `19e0a3f`) **ainda não
passaram pelo CI**: eles foram validados só localmente (build padrão, 18 suítes
CTest, nove casos legados e aceitação gráfica). Publicá-los é o próximo passo
para obter a validação do GitHub Actions.

### 2.1 Recuperação do link no CI

Três workflows `Mesh-Only Build (main)` anteriores à correção falharam na etapa de link,
todos com a mesma causa: símbolos indefinidos de subsistemas removidos.

| Run | Commit | Conclusão |
|---|---|---|
| 46049514148 | `1ca33e0` Use root icon | ❌ falha (link) |
| 46048934543 | `e60a6c3` Finalize mesh-only interface | ❌ falha (link) |
| 46026822493 | `0cc664a` Fix mesh build include deps | ❌ falha (link) |
| 45904224553 | `cdecdff` | ✅ sucesso |

**Causa raiz:** o commit `e57c577` ("Refactor FBX, PLY and OBJ Importers") removeu,
entre outras coisas, o bloco de link que aplicava
`-Wl,--unresolved-symbols=ignore-all` em `source/creator/CMakeLists.txt`.
Sem essa flag, o link passa a exigir todas as implementações de
`asset_system`, `greasepencil`, `animrig`, `sequencer`, `armature`, `compositor`,
`nodes`, `render` etc. — todas removidas do fork. O build local "passava" porque
o binário já estava linkado antes da remoção.

Símbolos indefinidos recorrentes nos logs:

```
blender::asset_system::online_essentials_url()
blender::asset_system::AS_asset_library_load(...)
blender::bke::greasepencil::TreeNode::as_group()
blender::animrig::Action::slots()
blender::Editing::current_strips()
blender::BKE_pose_channel_find_name(...)
blender::ED_node_is_compositor(...)
blender::nodes::Bundle::create()
blender::GreasePencil::layers() const
```

**Correção publicada em `92ea1a3`:** o bloco foi reintroduzido
em `source/creator/CMakeLists.txt` (linha ~318) como opção
`WITH_STRICT_BLENDER_LINK` (default `OFF` → aplica `ignore-all`;
`ON` → link estrito, útil para diagnóstico).

### 2.2 Editores registrados no app (os que ainda funcionam)

`OUTLINER`, `VIEW_3D`, `PROPERTIES` (`space_buttons`), `FILE_BROWSER`, `INFO`,
`USERPREF`, `STATUSBAR`, `TOPBAR` — 8 editores, em
`source/blender/editors/space_api/spacetypes.cc` (linhas 69-76).

### 2.3 O que foi removido nos últimos dias (2026-11-26 → 2026-11-28)

| Commit | Removido |
|---|---|
| `f194b51` | Sequencer: código de transform e áreas relacionadas |
| `68a118b` | Headers de execução/sockets de Geometry Nodes |
| `cdecdff` | Suítes GTest C++ restauradas; CTest no CI |
| `8078d29` | Callbacks de renderer offline do pipeline de desenho |
| `ced6f90` | Liberação dos shaders de viewport no shutdown da GPU |
| `1efd062` | Importador FBX de armature, `ply_import_gsplat`, `obj_import_nurbs`, `SEQ_animation.hh` |
| `e57c577` | **Refactor massivo**: importadores FBX/PLY/OBJ enxutos, `transform/*` reduzido (removidos `transform_convert_*` de armature/curve/lattice/gpencil/mball/nla/node/paintcurve/pointcloud/sculpt/sequencer, `transform_gizmo_2d`, modos bone*), `view3d_select.cc`, `view3d_buttons.cc`, `view3d_iterators.cc`, `view3d_snap.cc`, `object_data_transform.cc`, `object_edit.cc`, `object_hook.cc`; **removeu a flag `ignore-all` do link (causa do CI vermelho)** |
| `9727960` | Módulos de draw obsoletos: engines gpencil/external/image, overlays de armature/curve/fluid/force field/gpencil/gsplat/lattice/metaball/motion path/particle/pointcloud/speaker/text, caches de curvas/gpencil/lattice/particles/pointcloud/volume |
| `146272e` | Seleção/transformação de objetos enxutas (só malhas), `jump_to_bone`, shape keys só para mesh |
| `1a873d0` | Includes e `constraint list` simplificados |
| `e2ce41b` | Parenting em `object_relations.cc` só para malhas; `object_add.cc` e `object_modifier.cc` enxutos (−5.587 linhas) |
| `0eb2818` | **Bake** (4.623 linhas: `object_bake*.cc`), câmera customizada, volume add/import |
| `e8801a4` | Pose constraints e operadores relacionados (−518 linhas) |
| `898f027` | Funções de shader não usadas e includes (−135 linhas) |
| `0cc664a` | Includes de build faltantes (draw, modifiers, OIIO) |
| `81afc78` | Contexto de dados de malha corrigido; sidebar (tecla N) populada |
| `e60a6c3` | Ajustes finais de UI: `properties_data_mesh.py` (−223), `properties_scene.py` (−255), `properties_data_modifier.py` (−105) |
| `1ca33e0` | Ícone do app passa a ser `icon.png` na raiz; `make.bat` (Windows) removido; exceção LFS em `.gitattributes` |
| `26ccfdf` | Funções de mesh-select mode não usadas removidas; sync do outliner; `release/datafiles/startup.blend` regenerado (25.391 → 20.371 bytes); keymaps de editores inexistentes limpos |
| `4cfa935` | Barra de navegação do Properties: altura mínima (`HEADERY + 2*HEADER_PADDING_Y`) e realinhamento para topo |

### 2.4 Correções publicadas e validação local

Em `92ea1a3`:

1. `source/creator/CMakeLists.txt` restaura `WITH_STRICT_BLENDER_LINK`.
   No Linux, o padrão permissivo volta a aplicar `-Wl,--unresolved-symbols=ignore-all`.
2. `scripts/startup/bl_ui/space_properties.py` coloca as abas do Properties em
   uma linha.
3. `source/blender/editors/interface/interface_layout.cc` desativa a ancoragem
   para abas organizadas horizontalmente.

Em `3ea404a`, `transform_convert.cc` volta a aceitar transformações de
malhas quando não há um editor 3D ativo. O teste da instalação confirmou
translação, rotação, escala, subdivisão, Remesh e reabertura de `.blend`.

A compilação completa e a instalação portátil da revisão `6b6d0a7` passaram
em Ubuntu 26.04. A validação cobriu os nove arquivos legados e os testes gráficos de modelagem, importação/exportação OBJ/STL/PLY e
reabertura de `.blend`. A barra do Properties apareceu acima da área de conteúdo
e permitiu alternar entre Objeto, Modificadores e Dados com uma malha selecionada.
A 1280 × 800, com o painel na largura padrão, os rótulos longos foram abreviados.

Em `52d7606`, a opção `WITH_STRICT_BLENDER_LINK` passou para o CMake de
topo. Os executáveis GTest voltaram a usar a mesma política de link que o
aplicativo no Linux. Em `6b6d0a7`, o executor recebeu os includes de render
e RNA exigidos pelas implementações mínimas compartilhadas com o aplicativo.
O CTest local passou nas 18 suítes com o executável unificado.

O teste local com `WITH_STRICT_BLENDER_LINK=ON` produziu 3.653 referências indefinidas,
com 1.323 símbolos distintos, na configuração Linux testada. Os grupos com
mais ocorrências foram RNA (1.969), BKE (757), interface (222), navegador de
arquivos (149) e depsgraph (119). As contagens são de referências e podem
incluir chamadas diferentes para um mesmo símbolo.

A revisão local `37fc058` mantém Cena, Objeto, Modificadores e Dados visíveis
sem objeto ativo. As três abas dependentes de objeto exibem uma orientação
quando não há propriedades para mostrar. O teste gráfico alterna pelas quatro
abas tanto com a cena vazia quanto com uma malha ativa.

A revisão local `51448a6` removeu a interface órfã dos modificadores de
tiras e as consultas de seleção do sequencer no contexto da tela. O link
estrito caiu de 3.653 para 3.644 referências, correspondendo a 1.320 símbolos
distintos. O build padrão, o CTest, os nove casos legados e os testes gráficos
passaram depois dessa mudança.

A revisão local `f795044` removeu o RNA de tiras do sequencer e seus
consumidores, incluindo a API Python `Scene.sequence_editor`. O DNA usado na
leitura dos arquivos ficou preservado. O link estrito foi até o linker e
reportou 3.146 referências a 1.232 símbolos distintos. O build padrão, as 18
suítes C++, os nove arquivos legados e os testes gráficos passaram novamente.

A revisão local `19e0a3f` removeu callbacks de atualização de cache,
áudio e proxy do sequencer que ainda eram chamados por propriedades
compartilhadas. O link estrito reportou 3.121 referências a 1.221 símbolos
distintos. As 18 suítes C++, os nove casos legados e a aceitação gráfica
passaram no build padrão.

### 2.5 Diretórios de editores que **não são compilados** (restam só headers/sobras)

| Diretório | O que sobrou |
|---|---|
| `source/blender/editors/asset/` | 12 headers `ED_asset_*.hh` (sem implementação) |
| `source/blender/editors/space_graph/` | `ED_space_graph.hh` |
| `source/blender/editors/space_image/` | `image_intern.hh` |
| `source/blender/editors/space_sequencer/` | `sequencer_intern.hh`, `sequencer_scopes.hh` |

`sculpt_paint/` e `uvedit/` **já não existem** (removidos no Cleanup de 26/11).

### 2.6 Módulos "stub" (implementação removida; só headers ficaram)

`source/blender/CMakeLists.txt` cria alvos `INTERFACE` (vazios) para `bf_animrig`,
`bf_asset_system`, `bf_compositor`, `bf_freestyle`, `bf_functions`, `bf_ikplugin`,
`bf_nodes`, `bf_render`, `bf_sequencer`, `bf_shader_fx`, `bf_simulation`.

`source/creator/mesh_only_runtime_stubs.cc` (716 linhas) fornece as definições
mínimas para que o link feche (ex.: `id_can_have_animdata`, `nodes::BundleKey`).

### 2.7 Superfície de UI (Python) que sobrou

- `scripts/startup/bl_ui/`: `space_view3d.py`, `space_view3d_toolbar.py`,
  `space_view3d_sidebar.py`, `space_topbar.py`, `space_properties.py`,
  `space_outliner.py`, `space_filebrowser.py`, `space_info.py`,
  `space_statusbar.py`, `space_userpref.py`, `space_project.py`,
  `properties_{object,scene,collection,data_mesh,data_empty,data_modifier}.py`,
  `generic_ui_list.py`, `utils.py`, `space_toolsystem_*.py`.
- `scripts/startup/bl_operators/`: `add_mesh_torus.py`, `bmesh/`, `mesh.py`,
  `object*.py`, `file.py`, `view3d.py`, `wm.py`, `userpref.py`, `presets.py`.
- `scripts/presets/`: apenas `interface_theme/` (o tema) e `keyconfig/`.

### 2.8 Tema padrão

- Preset: `scripts/presets/interface_theme/Blender_Themes_0023.xml`
- Fonte (zip): `themes/Blender Themes 0023.zip` + `themes/README.md`
- Tema compilado: `release/datafiles/userdef/userdef_default_theme.c` (`U_theme_default`)
- Gerador: `tools/utils/blender_theme_as_c.py`
- As preferências salvas do usuário (`~/.config/blender/5.4/config/userpref.blend`)
  também devem ser atualizadas — senão o tema salvo sobrescreve o padrão.

---

## 3. O que ainda é "sobra" (próximos alvos)

1. **Validação do CI** — acompanhar a revisão publicada (§2.1).
2. **Símbolos indefinidos ainda mascarados** — com `ignore-all` ligado, os símbolos
   listados no §2.1 ficam "sem resolução" em runtime. Rodar o build estrito
   (`-DWITH_STRICT_BLENDER_LINK=ON`) para enumerar a lista atual e continuar
   removendo os pontos de chamada remanescentes (outliner de sequencer/grease
   pencil/action, `space_file` de asset library, `view3d_view` de pose,
   `draw_color_management` de compositor).
3. **RNA de recursos removidos** (mantido de propósito, mas candidato à remoção):
   `rna_movieclip.cc` — ainda listado no `CMakeLists.txt` do makesrna e
   referenciado no link estrito por `BKE_movieclip_*` (a implementação de
   movieclip foi removida). O RNA de tiras do sequencer foi removido em
   `f795044`; `rna_movieclip.cc` é o último remanescente nessa linha.
4. **Headers não utilizados** nos diretórios stub (§2.5) — limpeza **iterativa
   (fixpoint)**: remover só o header que ninguém inclui, nem include de outro
   header removido. O commit `a9277a29f5a` fez a primeira passada.
5. **UI Python**: `anim.py`, `properties_paint_common.py`,
   `properties_grease_pencil_common.py` e `properties_physics_geometry_nodes.py`
   foram removidos; revalidar se sobrou algum painel órfão após `e60a6c3`.
6. **`icon.png` na raiz** — foi **promovido a ícone oficial do app** em `1ca33e0`
   (com exceção LFS em `.gitattributes`). Não mover; é intencional.
7. **Candidatos naturais de remoção** (não-mesh que ainda têm resíduo).
   O RNA de tiras do sequencer **já foi removido** em `f795044`. O que resta,
   com o símbolo indefinido correspondente do link estrito:

   | Resíduo | Símbolo indefinido | Onde |
   |---|---|---|
   | `source/blender/makesrna/intern/rna_movieclip.cc` | `BKE_movieclip_*` | makesrna (listado no CMakeLists) |
   | `source/blender/editors/space_outliner/tree/tree_element_seq.cc` | `blender::Strip::is_effect()` | outliner |
   | `source/blender/editors/space_outliner/tree/tree_display_sequencer.cc` | `blender::Editing::current_strips()` | outliner |
   | `source/blender/editors/space_outliner/tree/tree_element_grease_pencil_node.cc` | `greasepencil::TreeNode::as_group()` | outliner |
   | `source/blender/editors/space_outliner/tree/tree_element_id_action.cc` | `animrig::Action::slots()` | outliner |
   | `source/blender/editors/space_outliner/tree/tree_element_bone_collection.cc` | `bArmature::collection_children()` | outliner |
   | `source/blender/depsgraph/intern/eval/deg_eval_runtime_backup_sequencer.cc` | `blender::seq::*` | depsgraph |
   | `source/blender/depsgraph/intern/eval/deg_eval_runtime_backup_sequence.cc` | `blender::seq::*` | depsgraph |
   | `source/blender/depsgraph/intern/eval/deg_eval_runtime_backup_movieclip.cc` | `BKE_movieclip_*` | depsgraph |
   | `source/blender/editors/space_view3d/view3d_view.cc` | `BKE_pose_channel_find_name()` | view3d |
   | `source/blender/editors/space_userpref/userpref_asset_libraries_list.cc` | `asset_system::*` | userpref |

   Headers ainda presentes (sem implementação compilada):
   `source/blender/editors/asset/ED_asset_*.hh` (12),
   `source/blender/editors/space_image/image_intern.hh`,
   `source/blender/editors/space_graph/ED_space_graph.hh`,
   `source/blender/editors/space_sequencer/sequencer_intern.hh` e
   `sequencer_scopes.hh`, `source/blender/sequencer/SEQ_*.hh` (17).

   No Python, `scripts/startup/bl_ui/space_userpref.py` ainda registra
   `USERPREF_PT_edit_sequence_editor` e
   `USERPREF_PT_edit_sequence_editor_new_strips`.

---

## 4. Como compilar e validar

Use o workflow Linux (`.github/workflows/build.yml`) como referência de dependências
e opções (Ubuntu 26.04, GCC 14, Python 3.14). Em um clone limpo, com Git LFS:

```bash
build_files/ci/restore_lfs.sh
eigen_prefix="$(mktemp -d)"
cmake -DEIGEN_PREFIX="$eigen_prefix" -P build_files/ci/install_eigen.cmake
oiio_prefix="$(mktemp -d)"
cmake -DOIIO_PREFIX="$oiio_prefix" -P build_files/ci/install_openimageio.cmake
```

Configure com as opções do passo **Configure CMake (mesh-only)** do workflow
(`Eigen3_DIR=$eigen_prefix/share/eigen3/cmake`,
`OpenImageIO_DIR=$oiio_prefix/lib/cmake/OpenImageIO`), depois:

```bash
cmake --build ../build --target bf_intern_dualcon --parallel
cmake --build ../build --parallel
ctest --test-dir ../build --output-on-failure --timeout 120
install_dir="$(mktemp -d)"
cmake --install ../build --prefix "$install_dir"
mkdir -p "$install_dir/lib"
cp -a "$oiio_prefix/lib/"libOpenImageIO*.so* "$install_dir/lib/"
build_files/ci/test_installed.sh "$install_dir/blender"
```

O CI também roda `build_files/ci/test_legacy.sh` com as amostras versionadas em
`build_files/ci/fixtures/` e o teste gráfico (`build_files/ci/graphical_acceptance.py`),
que exige sessão de desktop ou X virtual:

```bash
export BLENDERIX_GUI_DIR="$(mktemp -d)"
"$install_dir/blender" --factory-startup --python-exit-code 1 \
  --python build_files/ci/graphical_acceptance.py
BLENDERIX_GUI_REOPEN=1 "$install_dir/blender" --factory-startup \
  "$BLENDERIX_GUI_DIR/acceptance.blend" --python-exit-code 1 \
  --python build_files/ci/graphical_acceptance.py
```

O harness GTest compila com `WITH_GTESTS=ON`: executável unificado
`bin/tests/blender_test` + binários independentes (`atomic_test`,
`guardedalloc_test`, `BLI_test`, `shader_tool_test`, `makesdna_test`),
18 suítes no CTest.

**Nota sobre builds locais:** `/home/yuri/Documents/build` é um prefixo de
instalação. A validação desta revisão usou uma árvore CMake isolada e repetiu
os testes da instalação portátil com `CMAKE_INSTALL_RPATH=$ORIGIN/lib`.

---

## 5. Regras/armadilhas

- **Nunca** commitar `.deb`/binários soltos na raiz. `icon.png` é a única exceção
  deliberada (é o ícone do app, com entrada LFS em `.gitattributes`).
- **Git LFS em fork público**: o GitHub **não aceita novos objetos LFS** em forks
  (`can not upload new objects to public fork`). O `Blender Themes 0023.zip` e o
  `blenderix.icns` são blobs comuns por causa disso (exceções em `.gitattributes`).
- **DNA**: `DNA_space_types.h` (`SpaceText`, `SpaceScript`, `SpaceConsole`),
  `DNA_space_enums.h`, `DNA_sequence_types.h`, `DNA_theme_types.h` — **manter**;
  o versioning legado depende deles.
- `dna_rename_defs.h` — usado na leitura de `.blend` antigos; não remover sem revisar.
- `source/blender/compositor` (framework) e `source/blender/nodes/geometry` — o
  Geometry Nodes ainda depende dos tipos declarados nesses headers; não apagar os
  headers em uso.
- **Link estrito**: `-Wl,--unresolved-symbols=ignore-all` é o que mantém o build
  verde enquanto subsistemas removidos ainda são referenciados. Removê-lo
  (como em `e57c577`) **quebra o CI**. A variante estrita está atrás de
  `WITH_STRICT_BLENDER_LINK=ON`.
- Commits devem incluir o trailer:
  `Co-authored-by: Copilot <223556219+Copilot@users.noreply.github.com>`.
- `gh` **está autenticado** (`yuri-schmaltz`, keyring) — `gh run list/view` funciona.
- PR real vai para `projects.blender.org`; o GitHub é espelho
  (`.github/pull_request_template.md` existe).

---

## 6. Comandos úteis

```bash
cd /home/yuri/Documents/blenderix
git --no-pager log --oneline -10
git --no-pager status
git --no-pager diff
gh run list -L 5
gh run view <id> --log-failed
```

Auditorias rápidas:

```bash
# headers incluídos por ninguém (candidatos a remoção)
git grep -h -o -E '^[[:space:]]*#[[:space:]]*include[[:space:]]*[<"][^">]+[>"]' HEAD \
  -- '*.cc' '*.hh' '*.h' | sed -E 's/.*[<"]([^">]+)[>"].*/\1/' | sort -u

# módulos com implementação já removida
grep -n "add_library(\${_stub_target} INTERFACE)" -A20 source/blender/CMakeLists.txt
```

---

## 7. Marca e assets do BlenderiX

- Ícone/metainfo do app: `icon.png` (raiz, **usado como ícone do app** desde `1ca33e0`),
  `release/datafiles/icons_svg/blenderix.svg`,
  `release/freedesktop/org.blenderix.BlenderiX.metainfo.xml`,
  `release/freedesktop/blender.desktop`,
  `release/darwin/Blender.app/Contents/Resources/blenderix.icns`,
  `release/windows/icons/winblender.ico`.
- Logo em SVG (ícone do Blender reescrito como "BlenderiX"):
  `release/darwin/blender_liquid_glass.icon/Assets/Blender Logo.svg`.
- **10 variantes de ícone** derivadas do logo oficial, geradas por script:
  `icons/options/README.md`. Regerar com `python3 icons/options/generate_icons.py`
  e `python3 icons/options/_contact_sheet.py` (rasterização via `librsvg`/`cairo`, sem pip).
- Tema padrão do app: seção 2.8.

---

## 8. Plano de retomada (ordem sugerida)

1. Confirmar o resultado do CI da revisão `6b6d0a7`, incluindo CTest (§2.1).
2. Usar o diagnóstico de link estrito (§2.4) para priorizar as chamadas ainda
   presentes em caminhos de modelagem (§3.2).
3. Retomar a limpeza de headers órfãos (§3.4) e RNA de sequencer/movieclip (§3.3).
