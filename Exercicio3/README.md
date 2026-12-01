# TDE1 - Exercício 3: Casa com texturas

Projeto independente baseado no `BaseAppOGL.rar` disponibilizado pelo professor Daniel Menin Tortelli, na versão do Drive consultada em 23/09/2026. O código da atividade está em `Scenes/Scene3/`.

## Abrir e executar

1. Abra `Exercicio3.sln` no Visual Studio 2026.
2. Selecione **Debug / x64** e pressione F5 para compilar e executar.
3. Depois de compilar, você também pode executar o programa com `Executar.cmd`.

O projeto usa C++20 e o conjunto de ferramentas v145, como a configuração Debug do professor. Para recompilar, a variável de ambiente `OpenGL_SDK` deve apontar para a pasta do SDK da disciplina (por exemplo, `C:\OpenGL_SDK`), contendo GLFW, GLEW, GLM, Assimp e FreeType. As DLLs necessárias são copiadas automaticamente ao compilar.

A GPU e o driver precisam oferecer **OpenGL 4.6**.

## Implementação

A casa foi montada com triângulos, enviados ao OpenGL por VAO/VBO. `Malha` usa exatamente os atributos de `CPrimitives`: posição no atributo 0, normal no 1 e coordenada UV no 2.

As três texturas são os arquivos originais da pasta `Exer3`, sem alterações:

- `CasaAtlas.jpg`: paredes de madeira, janela, porta e telhado, com as coordenadas UV apontando para as regiões correspondentes do atlas.
- `CRATE.BMP`: as três caixas de tamanhos diferentes, posicionadas à direita da casa.
- `grama.bmp`: o terreno, com repetição da textura.

O telhado tem duas águas e beirais. Os pequenos recuos nos limites UV evitam misturar pixels de regiões vizinhas do atlas. A textura é carregada por `CTextures`, a classe do professor.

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

A tecla numérica 3 recria esta cena. 

## Relação com a base do professor

Foram mantidas as classes `CSceneBase`, `CCamera`, `CPrimitives`, `CTextures`, `CTimer`, `CText` e `InputManager`, além da estrutura `Engine` / `Scenes`. A cena segue os métodos `DrawScene` e `ProcessSceneInput` do exemplo `Scene0`. Os shaders usam as matrizes `model`, `view` e `projection` e o formato de vértices da aplicação base.

As mudanças no motor limitam-se ao registro da cena em `CSceneManager`, ao título da janela e à inicialização do tempo após o carregamento em `main.cpp`, e à inclusão explícita de `<unordered_map>` em `CShader.h`. As demais classes do motor foram preservadas. O projeto mantém a configuração Debug x64 testada e acrescenta a cópia das DLLs e o diretório de execução correto.

## Verificação

Compilado em Debug x64 e renderizado na GPU sem erros de OpenGL. As três texturas originais foram carregadas e a cena foi conferida visualmente contra o enunciado.

## Materiais de referência

- [Pasta TDE1 do professor](https://drive.google.com/drive/folders/1Jt82WSh0UVnkTJK_fMJf5dYfPCrbHA0U)
- [Aplicação Base OpenGL](https://drive.google.com/drive/folders/1S16hEepkVQ_LEmd5Yhqsjg3YHCPJYq9S)
- [Como criar uma cena na base](https://drive.google.com/file/d/1I7A0yQJZnznQ0y9IesUMuNvLYyhfpGVm/view)
