# TDE1 - Exercício 1: Boneco de neve e árvores

Projeto independente baseado no `BaseAppOGL.rar` disponibilizado pelo professor Daniel Menin Tortelli. O código da atividade está em `Scenes/Scene1/`.

## Abrir e executar

1. Abra `Exercicio1.sln` no Visual Studio 2026.
2. Selecione **Debug / x64** e pressione F5 para compilar e executar.
3. Depois de compilar, você também pode executar o programa com `Executar.cmd`.

O projeto usa C++20 e o conjunto de ferramentas v145, como a configuração Debug do professor. Para recompilar, a variável de ambiente `OpenGL_SDK` deve apontar para a pasta do SDK da disciplina (por exemplo, `C:\OpenGL_SDK`), contendo GLFW, GLEW, GLM, Assimp e FreeType. As DLLs necessárias são copiadas automaticamente ao compilar.

A GPU e o driver precisam oferecer **OpenGL 4.6 com perfil de compatibilidade** para executar as listas de exibição da GLAUX.

## Implementação

A geometria vem das primitivas `auxSolidSphere`, `auxSolidCylinder`, `auxSolidCone` e `auxSolidBox` da GLAUX. A função `DesenharArvore(posicao, escala)` recebe dois vetores com as componentes x, y e z. Cada árvore combina um tronco cilíndrico e três cones. Uma caixa fina de topo plano forma o chão. Esferas achatadas fecham as extremidades abertas dos cilindros e a base dos cones.

O boneco usa três esferas, olhos, nariz cônico, botões e cartola. Todas as partes são transformadas pela mesma matriz-pai, com pivô no centro da esfera inferior. O ângulo é `22.5 * sin(tempo * 2 * PI / 4)`: vai de -22,5° a +22,5°, totalizando uma variação de 45° em um ciclo de quatro segundos. O tempo é atualizado com `deltaTime`. As pequenas esferas brancas reproduzem os flocos da imagem.

As implementações das quatro primitivas em `ThirdParty/GLAUX/shapes.c` vêm de `libaux/shapes.c`, distribuído pela Silicon Graphics com a primeira edição do OpenGL Programming Guide. O projeto compila esse trecho em C e vincula as bibliotecas OpenGL e GLU do Windows. A adaptação para Windows inclui um cabeçalho independente, separa as chaves das listas de cilindros e cones e libera os objetos quadráticos da GLU após construir cada lista. O aviso original está em `ThirdParty/GLAUX/LICENSE.txt`. [Arquivo histórico da Silicon Graphics](https://ftp.zx.net.nz/pub/archive/ftp.sgi.com/sgi/opengl/opengl.tgz)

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

A tecla numérica 1 recria esta cena. 

## Relação com a base do professor

O projeto mantém a estrutura `Engine` / `Scenes`, a câmera, os controles e a interface de texto da aplicação base. A cena segue os métodos `DrawScene` e `ProcessSceneInput` do exemplo `Scene0`. O motor abre um contexto de compatibilidade para desenhar as primitivas originais da GLAUX e usa o shader `Text2D` para o texto da interface.

## Verificação

O projeto compilou em Debug x64. Em OpenGL 4.6, a cena foi renderizada nas posições de 0°, +22,5° e −22,5° sem erros de OpenGL.

## Materiais de referência

- [Pasta TDE1 do professor](https://drive.google.com/drive/folders/1Jt82WSh0UVnkTJK_fMJf5dYfPCrbHA0U)
- [Aplicação Base OpenGL](https://drive.google.com/drive/folders/1S16hEepkVQ_LEmd5Yhqsjg3YHCPJYq9S)
- [Como criar uma cena na base](https://drive.google.com/file/d/1I7A0yQJZnznQ0y9IesUMuNvLYyhfpGVm/view)
