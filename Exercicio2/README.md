# TDE1 - Exercício 2: Empilhamento de cubos

Projeto independente baseado no `BaseAppOGL.rar` disponibilizado pelo professor Daniel Menin Tortelli, na versão do Drive consultada em 23/09/2026. O código da atividade está em `Scenes/Scene2/`.

## Abrir e executar

1. Abra `Exercicio2.sln` no Visual Studio 2026.
2. Selecione **Debug / x64** e pressione F5 para compilar e executar.
3. Depois de compilar, você também pode executar o programa com `Executar.cmd`.

O projeto usa C++20 e o conjunto de ferramentas v145, como a configuração Debug do professor. Para recompilar, a variável de ambiente `OpenGL_SDK` deve apontar para a pasta do SDK da disciplina (por exemplo, `C:\OpenGL_SDK`), contendo GLFW, GLEW, GLM, Assimp e FreeType. As DLLs necessárias são copiadas automaticamente ao compilar.

A GPU e o driver precisam oferecer **OpenGL 4.6**.

## Implementação

A classe `SimulacaoPilhas` guarda a quantidade de cubos em cada uma das cinco pilhas e uma matriz de cores com dez posições por pilha. Um acumulador de tempo cria exatamente um novo cubo a cada segundo. A escolha aleatória considera somente as pilhas com espaço disponível; cada componente RGB também é sorteada.

O cubo é criado por `generateCube(1.0f)`. No nível `n`, seu centro fica em `y = n + 0.5`, portanto a base fica em `y = n` e o topo em `y = n + 1`, sem espaços ou sobreposição. A simulação começa vazia e recebe o primeiro cubo após um segundo.

Ao atingir 50 cubos, o estado completo fica visível até a próxima atualização de um segundo. Nessa atualização, as quantidades são zeradas e o primeiro cubo do novo ciclo é inserido. O painel mostra as quantidades e o ciclo atual. Espaço pausa/retoma, e R reinicia.

## Controles

| Tecla / ação | Função |
|---|---|
| W, A, S, D | Mover a câmera |
| Q / E | Descer / subir |
| Mouse | Olhar ao redor |
| Roda do mouse | Ajustar o zoom |
| Shift | Acelerar o movimento |
| R | Restaurar a câmera e reiniciar a animação/simulação, quando houver |
| Caps Lock | Alternar entre faces preenchidas e malha de linhas |
| V | Alternar VSync |
| Esc | Fechar |

A tecla numérica 2 recria esta cena. Espaço pausa ou retoma a simulação.

## Relação com a base do professor

Foram mantidas as classes `CSceneBase`, `CCamera`, `CPrimitives`, `CTextures`, `CTimer`, `CText` e `InputManager`, além da estrutura `Engine` / `Scenes`. A cena segue os métodos `DrawScene` e `ProcessSceneInput` do exemplo `Scene0`. Os shaders usam as matrizes `model`, `view` e `projection` e o formato de vértices da aplicação base.

As mudanças no motor limitam-se ao registro da cena em `CSceneManager`, ao título da janela e à inicialização do tempo após o carregamento em `main.cpp`, e à inclusão explícita de `<unordered_map>` em `CShader.h`. As demais classes do motor foram preservadas. O projeto mantém a configuração Debug x64 testada e acrescenta a cópia das DLLs e o diretório de execução correto.

## Verificação

Compilado em Debug x64 e renderizado na GPU sem erros de OpenGL. As regras foram verificadas em 100 sementes e 2.000 ciclos completos, incluindo limites, cores, tempo e reinício; a renderização foi conferida aos 0, 1, 25, 50 e 51 segundos.

## Materiais de referência

- [Pasta TDE1 do professor](https://drive.google.com/drive/folders/1Jt82WSh0UVnkTJK_fMJf5dYfPCrbHA0U)
- [Aplicação Base OpenGL](https://drive.google.com/drive/folders/1S16hEepkVQ_LEmd5Yhqsjg3YHCPJYq9S)
- [Como criar uma cena na base](https://drive.google.com/file/d/1I7A0yQJZnznQ0y9IesUMuNvLYyhfpGVm/view)
