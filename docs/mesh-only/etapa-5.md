# Etapa 5 — linkedição e CI

## Estado da linkedição

O build normal agora usa linkedição estrita no aplicativo e no executor de testes. Após os lotes de compatibilidade, ambos os alvos foram ligados sem referências indefinidas:

| Alvo | Referências | Pares objeto/símbolo | Objetos consumidores |
|---|---:|---:|---:|
| `bin/blender` | 0 | 0 | 0 |
| `bin/tests/blender_test` | 0 | 0 | 0 |

Os lotes seguintes retiraram o serializador de bake sem consumidores, a construção de rig e partículas no depsgraph, a API Python de keyframes/drivers e o RNA de máscaras, Volume, Point Cloud, partículas, boids e motores de render offline. A redução observada desde a medição anterior é de 164 pares no aplicativo e 164 no executor. O build normal, 18 testes CTest, teste da instalação, 15 amostras legadas e aceitação gráfica inicial e após reabertura passaram com o lote atual. O teste da instalação também exercita o modificador Mask de malha, preservado apesar da retirada do RNA de máscaras de imagem.

Uma prova local de `--gc-sections` sem recompilar com seções individuais não alterou as contagens históricas. Os consumidores compatibilizados foram reduzidos a zero referências no build estrito atual.

`build_files/ci/audit_strict_links.sh` reconfigura uma árvore Ninja já construída com `WITH_STRICT_BLENDER_LINK=ON`, tenta ligar ambos os alvos e publica logs, TSVs e resumo. O coletor rejeita falhas que não sejam apenas referências indefinidas. O CI Linux normal executa a auditoria após compilar, testar e instalar; o workflow manual de auditoria usa o mesmo script. Quando ambos os TSVs estiverem vazios em um build limpo, remover as opções permissivas de `source/creator/CMakeLists.txt` e `build_files/cmake/testing.cmake`, tornar o link estrito padrão e repetir toda a matriz de validação.

## Gates do CI Linux

O workflow `.github/workflows/build.yml` exige link normal explícito de `blender` e `blender_test`, CTest, teste da instalação, aceitação gráfica com reabertura e 15 casos legados em Blender 3.6.0 e 4.5.0. Os relatórios de link estrito são publicados como artefato diagnóstico. Windows e macOS ainda não têm uma validação equivalente; não há declaração de suporte paritário.

## Resíduos revisados

Os testes unitários dos auxiliares de auditoria foram executados nesta rodada: 6/6 aprovados. A revisão dos resíduos de CMake, includes e runtime foi consolidada em [etapa-6.md](etapa-6.md). A tolerância do linker foi removida após a condição objetiva — zero referências nos dois alvos em build limpo — ser atingida.

Quatro templates Python de asset shelf, editor de nós, drivers e keying sets foram retirados. Permanecem:

- DNA e migrações de leitura para abrir malhas, atributos, modificadores e bibliotecas de arquivos antigos, inclusive tipos que são descartados depois da leitura.
- Alvos CMake `INTERFACE` de módulos retirados enquanto consumidores ainda requerem seus diretórios de includes. A remoção dos aliases depende da retirada desses consumidores.
- Keymaps Blender, Industry Compatible e Blender 2.7x. O último é referenciado pela migração de preferências legadas em `versioning_userdef.cc`.
- Ícones e cursores usados pela interface, fontes, gerenciamento de cores e studio lights usados na visualização de malhas. Remover ícones isolados exige revisar o atlas e seus índices gerados.
- Templates de operadores de malha, UV, BMesh, View3D, importação e exportação; scripts Python e imagens que atendem esses fluxos.

O inventário restante é acompanhado em [etapa-1.md](etapa-1.md) e o comportamento de arquivos legados em [etapa-4.md](etapa-4.md). A etapa 5 só estará concluída quando a linkedição estrita for padrão e a revisão das referências restantes tiver chegado a zero nos dois alvos.
