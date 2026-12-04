<!--
Keep this document short & concise,
linking to external resources instead of including content in-line.
See 'release/text/readme.html' for the end user read-me.
-->

BlenderiX (fork "mesh-only")
============================

Este repositório é um **fork enxuto do Blender** (versão interna 5.4.0 alpha) com foco em
**modelagem e manipulação de malhas 3D**. A remoção dos recursos fora desse escopo
está em andamento. O [inventário](docs/mesh-only/etapa-1.md) distingue os caminhos
removidos dos consumidores internos ainda presentes.

O BlenderiX abre, salva e reabre [amostras `.blend`](docs/mesh-only/etapa-4.md)
do Blender 3.6.0 e 4.5.0. Os testes verificam malha, atributos, shape keys,
modificador Bevel, parenting e biblioteca vinculada, além do descarte de câmera,
ação, corpo rígido e IDs de material. Outras versões e tipos de arquivo ainda não
têm cobertura equivalente.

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
- O CI Linux compila o aplicativo e o executor de testes, executa CTest,
  instalação, aceitação gráfica e as amostras legadas. O mesmo job publica
  relatórios da [linkedição estrita](docs/mesh-only/etapa-5.md) para ambos os alvos.
- A linkedição normal ainda tolera símbolos indefinidos. Essa tolerância será
  removida quando os dois alvos chegarem a zero em um build limpo. Não há
  validação equivalente para outras plataformas.
- O suporte oficialmente validado neste fork é Linux. Windows e macOS só poderão
  ser declarados equivalentes após workflows próprios com os mesmos gates.
- Permanecem componentes compartilhados necessários à edição e visualização
  de malhas: imagem, gerenciamento de cores, ícones, studio lights, Python,
  File Browser, DNA e migrações de leitura, além de alvos CMake `INTERFACE`
  que fornecem includes a consumidores ainda presentes.
- Os presets de keymap Blender, Industry Compatible e Blender 2.7x continuam
  disponíveis; o último atende a preferências legadas. Os temas da interface
  também permanecem.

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
