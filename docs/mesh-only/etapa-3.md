# Etapa 3 — consumidores internos

## Lote validado: corpos rígidos e avaliação de animação

- Removidos o RNA de corpos rígidos e de caminhos de movimento, seus registros no gerador e as propriedades públicas de objeto, cena e pose.
- Removidos os nós e vínculos de corpos rígidos no grafo de dependências, os caminhos de simulação na leitura, gravação, cópia, remapeamento e transformação e os stubs de execução correspondentes.
- Removida a construção de dependências de ações, drivers e NLA. Valores estáticos de transformações e shape keys continuam disponíveis.
- Removidas referências residuais a campos de força da construção de nós, após erro de compilação causado pela retirada da definição de `PartDeflect` nesse caminho.

Validação local em Ubuntu 26.04: build concluído; 18 testes CTest aprovados; teste da instalação; nove amostras legadas; abertura de arquivo com corpo rígido e preservação de malha, transformação e Bevel; abertura de arquivo com ação legada e preservação de shape key estática; aceitação gráfica inicial e após reabertura. A linkedição rigorosa encontrou zero referências a corpos rígidos em `bin/blender` e `bin/tests/blender_test`. Ainda restam, respectivamente, 2.631 ocorrências / 1.401 pares e 2.633 ocorrências / 1.403 pares de símbolos indefinidos de outros subsistemas.

## Próximo corte

## Consolidação desta rodada

O build limpo foi repetido antes da auditoria e os dois alvos compilaram com a tolerância de linker. A auditoria estrita confirmou que o aplicativo ainda reúne 2.377 referências indefinidas e que o executor de testes não fecha por consumidores de pose/armature, render engine e asset library. Nenhuma nova remoção foi aplicada nesta rodada: esses símbolos ainda atravessam caminhos compartilhados por leitura de malha e precisam de testes direcionados antes do corte.

Partículas e boids ainda atravessam `rna_particle.cc`, `rna_boid.cc`, objeto, modificadores e o grafo de dependências. O corte deve começar pelos consumidores e relações de avaliação, retirar as propriedades e o registro de RNA, e só então reduzir implementações e alvos de build. Validar com um `.blend` contendo partículas e um modificador de malha independente para conferir descarte do sistema e preservação da geometria.

Depois disso permanecem animação e rigging fora do grafo de dependências, mídia e sequenciador, render offline, assets e referências a editores ausentes. A etapa 3 não está concluída até que os símbolos restantes sejam classificados e os caminhos internos fora do escopo sejam removidos sem regressão dos fluxos de malha.
