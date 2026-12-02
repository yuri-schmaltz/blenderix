<!--
Keep this document short & concise,
linking to external resources instead of including content in-line.
See 'release/text/readme.html' for the end user read-me.
-->

BlenderiX (fork "mesh-only")
============================

Este repositório é um **fork enxuto do Blender** (versão interna 5.4.0 alpha) com um único foco:
**modelagem e manipulação de malhas 3D**. Recursos fora desse escopo (física,
compositor, sequenciador, movie clip, animação, render etc.) foram removidos,
preservando estruturas DNA/RNA necessárias para compatibilidade de leitura.

O BlenderiX abriu, salvou e reabriu amostras `.blend` do Blender 3.6.0 e 4.5.0
com malha, modificador Bevel, biblioteca vinculada e cena com câmera e animação.
Nessas amostras, a malha foi preservada e os dados de câmera e animação foram
descartados. Outras versões e tipos de arquivo permanecem sem validação.

Estrutura do repositório
------------------------

O repositório mantém apenas o código-fonte e o mínimo necessário para compilar e executar o aplicativo:

- `source/` — código-fonte principal em C/C++
- `intern/` — bibliotecas internas
- `extern/` — bibliotecas externas incorporadas
- `scripts/` — scripts Python de interface, operadores, tema e keymap
- `tests/gtests/` — harness GTest que compila as suítes unitárias em `source/` e as registra no CTest
- `build_files/`, `CMakeLists.txt`, `GNUmakefile` — sistema de build
- `release/` — assets de runtime (incluindo o tema padrão *Blender Themes 0023* em `release/datafiles/userdef/userdef_default_theme.c`)
- `icon.png` — ícone oficial do aplicativo (referenciado pelo build em `source/creator/CMakeLists.txt` e `source/blender/editors/datafiles/CMakeLists.txt`)
- `lib/` — estrutura para bibliotecas pré-compiladas por plataforma

Escopo atual do aplicativo
--------------------------

- Editores disponíveis: **3D View**, Outliner, Properties (Scene, Object,
  Modifiers, Data), File Browser, Info, Preferences, Status Bar e Top Bar.
- Tudo o que é fora de modelagem de malhas foi removido do código, incluindo
  UI, contexto e API RNA do sequenciador, mantendo as estruturas DNA/RNA
  necessárias à leitura de `.blend`. As migrações legadas gerais foram removidas.
- Presets Python restantes: apenas o tema da interface e o keymap.

Blender
=======

Blender is the free and open source 3D creation suite.
It supports the entirety of the 3D pipeline—modeling, rigging, animation, simulation, rendering, compositing,
motion tracking and video editing.

![Blender screenshot](https://code.blender.org/wp-content/uploads/2018/12/springrg.jpg "Blender screenshot")

Project Pages
-------------

- [Main Website](https://www.blender.org)
- [Reference Manual](https://docs.blender.org/manual/en/latest/index.html)
- [User Community](https://www.blender.org/community/)

Development
-----------

- [Build Instructions](https://developer.blender.org/docs/handbook/building_blender/)
- [Code Review & Bug Tracker](https://projects.blender.org)
- [Developer Forum](https://devtalk.blender.org)
- [Developer Documentation](https://developer.blender.org/docs/)


License
-------

Blender as a whole is licensed under the GNU General Public License, Version 3.
Individual files may have a different but compatible license.

See [blender.org/about/license](https://www.blender.org/about/license) for details.
