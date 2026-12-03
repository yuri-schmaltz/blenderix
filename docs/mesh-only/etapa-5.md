# Etapa 5 — linkedição e CI

## Estado da linkedição

O build normal ainda usa `--unresolved-symbols=ignore-all` no aplicativo e no executor de testes. A condição para retirar essa opção é **zero referências indefinidas nos dois alvos em um build limpo**. A medição local após os lotes atuais, com os mesmos objetos recompilados da validação da etapa 3, ainda está longe dessa condição:

| Alvo | Referências | Pares objeto/símbolo | Objetos consumidores |
|---|---:|---:|---:|
| `bin/blender` | 2.377 | 1.238 | 196 |
| `bin/tests/blender_test` | 2.379 | 1.240 | 197 |

Os lotes seguintes retiraram o serializador de bake sem consumidores, a construção de rig e partículas no depsgraph, a API Python de keyframes/drivers e o RNA de máscaras, Volume, Point Cloud, partículas, boids e motores de render offline. A redução observada desde a medição anterior é de 163 pares no aplicativo e 163 no executor. O build normal, 18 testes CTest, teste da instalação, 15 amostras legadas e aceitação gráfica inicial e após reabertura passaram com o lote atual. O teste da instalação também exercita o modificador Mask de malha, preservado apesar da retirada do RNA de máscaras de imagem.

Uma prova local de `--gc-sections` sem recompilar com seções individuais não alterou as contagens. Os maiores consumidores restantes no aplicativo são `object.cc.o` (60 pares), RNA de Action (58), Grease Pencil (53), Armature (43), Space (37), Brush (36), FCurve (34) e Animation (29). Os próximos cortes precisam retirar esses caminhos e seus consumidores diretos; a tolerância não pode ser removida enquanto os dois links estritos falharem.

`build_files/ci/audit_strict_links.sh` reconfigura uma árvore Ninja já construída com `WITH_STRICT_BLENDER_LINK=ON`, tenta ligar ambos os alvos e publica logs, TSVs e resumo. O coletor rejeita falhas que não sejam apenas referências indefinidas. O CI Linux normal executa a auditoria após compilar, testar e instalar; o workflow manual de auditoria usa o mesmo script. Quando ambos os TSVs estiverem vazios em um build limpo, remover as opções permissivas de `source/creator/CMakeLists.txt` e `build_files/cmake/testing.cmake`, tornar o link estrito padrão e repetir toda a matriz de validação.

## Gates do CI Linux

O workflow `.github/workflows/build.yml` exige link normal explícito de `blender` e `blender_test`, CTest, teste da instalação, aceitação gráfica com reabertura e 15 casos legados em Blender 3.6.0 e 4.5.0. Os relatórios de link estrito são publicados como artefato diagnóstico. Windows e macOS ainda não têm uma validação equivalente; não há declaração de suporte paritário.

## Resíduos revisados

Quatro templates Python de asset shelf, editor de nós, drivers e keying sets foram retirados. Permanecem:

- DNA e migrações de leitura para abrir malhas, atributos, modificadores e bibliotecas de arquivos antigos, inclusive tipos que são descartados depois da leitura.
- Alvos CMake `INTERFACE` de módulos retirados enquanto consumidores ainda requerem seus diretórios de includes. A remoção dos aliases depende da retirada desses consumidores.
- Keymaps Blender, Industry Compatible e Blender 2.7x. O último é referenciado pela migração de preferências legadas em `versioning_userdef.cc`.
- Ícones e cursores usados pela interface, fontes, gerenciamento de cores e studio lights usados na visualização de malhas. Remover ícones isolados exige revisar o atlas e seus índices gerados.
- Templates de operadores de malha, UV, BMesh, View3D, importação e exportação; scripts Python e imagens que atendem esses fluxos.

O inventário restante é acompanhado em [etapa-1.md](etapa-1.md) e o comportamento de arquivos legados em [etapa-4.md](etapa-4.md). A etapa 5 só estará concluída quando a linkedição estrita for padrão e a revisão das referências restantes tiver chegado a zero nos dois alvos.
