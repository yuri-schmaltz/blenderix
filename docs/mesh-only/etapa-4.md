# Etapa 4 — compatibilidade de arquivos `.blend`

As versões verificadas são Blender 3.6.0 e 4.5.0. Cada caso em `build_files/ci/fixtures` é aberto pelo BlenderiX, salvo como cópia e reaberto. As mesmas asserções rodam antes e depois do salvamento por `build_files/ci/test_legacy.sh`.

| Família ou referência | Regra na abertura e na reabertura | Caso |
|---|---|---|
| Malha e modificador Bevel | Preservar coordenadas, conectividade, propriedades personalizadas, parâmetros do Bevel e geometria avaliada | `mesh`, `modifier`, `mixed`, `references`, `rigid-body` |
| Animação de objeto | Descartar ação e vínculo da ação; preservar localização estática e shape key com valor estático | `mixed`, `references` |
| Câmera | Descartar o tipo funcional. Um objeto legado pode permanecer como `EMPTY` e o ponteiro `scene.camera` pode apontar para ele | `mixed`, `references` |
| Corpo rígido | Descartar as propriedades RNA de objeto e cena; preservar a malha, o Bevel e a propriedade personalizada | `rigid-body` |
| Partículas e boids | Descartar a coleção RNA de sistemas de partículas; preservar a malha, o Bevel e a propriedade personalizada | `particles` |
| Motor de render offline | Não expor `RenderEngine`; preservar `RenderSettings` de cena para leitura e reabertura | `mixed`, `references` |
| Material | Descartar os IDs de material; preservar o número e a ordem dos slots vazios e o índice de material por face | `references` |
| Parenting | Preservar o vínculo com `EMPTY` e as transformações locais de pai e filho | `references` |
| Atributos e shape keys | Preservar atributo float, atributo de cor, UV, propriedade da malha, coordenada e valor de shape key | `references` |
| Biblioteca vinculada | Preservar vínculo de objeto e malha ao mesmo arquivo `mesh.blend`, inclusive depois de salvar com caminho relativo | `linked` |
| Auto smooth do Blender 3.6 | Preservar faces suaves e representação compatível das arestas marcadas | `auto-smooth` |

Os tipos DNA e as migrações que permitem ler a malha permanecem na árvore. Material, câmera, animação e corpo rígido têm regras explícitas de descarte acima; não se tenta reconstruir esses tipos a partir dos dados legados.

O teste local passou nos 15 casos com o binário do lote de partículas em Ubuntu 26.04. Os arquivos novos foram gerados pelos binários oficiais Blender 3.6.0 e 4.5.0. Cada novo lote que alterar leitura ou escrita deve ampliar esta matriz antes de retirar o código de compatibilidade correspondente. Famílias ainda não removidas por completo, como mídia, precisam de casos próprios quando suas regras forem definidas.

## Revalidação das etapas 2–4

A matriz permanece a referência para os próximos cortes. O build limpo foi recompilado antes da auditoria; a execução direta a partir da árvore de build não fornece `scripts/modules` e bibliotecas de runtime instaladas, portanto não é um resultado válido para substituir a rodada anterior dos 15 casos. A instalação completa deve ser executada pelo job de CI ou por uma árvore com `ninja install` concluído antes de promover novos descartes a código suportado.
