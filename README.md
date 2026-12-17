# UNO em C com Raylib

Projeto de Estruturas de Dados em C que usa pilhas para o monte de compra e o descarte e vetores para as mãos dos jogadores. A atualização adiciona uma interface gráfica em Raylib para jogar pelo mouse contra três bots.

## Atualização visual

- O centro da mesa mostra o monte de compra, o topo do descarte, a cor ativa e as setas que indicam o sentido da rodada.
- Os bots ficam no topo e nas laterais. Cada um mostra quantas cartas tem, e o bot da vez recebe um contorno de destaque.
- Na parte inferior, as cartas mostram a cor e o valor. Durante a sua vez, as cartas jogáveis se elevam levemente ao passar o mouse sobre elas.
- O seletor de cor aparece ao jogar um Coringa ou um +4. A tela de fim de partida mostra o vencedor e permite jogar de novo.

## Como jogar

| Ação | Controle |
| --- | --- |
| Jogar uma carta | Clique em uma carta válida da sua mão. |
| Comprar | Clique no monte. A compra encerra o turno. Se o monte estiver vazio e só sobrar o topo do descarte, o botão mostra **PASSAR**. |
| Escolher a cor | Clique em um dos quatro botões coloridos quando o seletor aparecer. |
| Navegar pela mão | Use as setas laterais quando tiver mais de nove cartas. |
| Reiniciar | Na tela de vitória, pressione **R** ou clique em **Jogar de novo**. |

## Compilar e executar no Windows

O script usa o GCC e a Raylib instalados em `C:\raylib\w64devkit`. Se a instalação estiver em outro local, ajuste o caminho em [compilar.bat](compilar.bat). A interface usa formas e a fonte padrão da Raylib, sem depender de arquivos de imagem ou fontes externas.

No terminal PowerShell do VS Code, aberto na pasta do projeto, execute os dois comandos em sequência.

```powershell
.\compilar.bat
.\uno.exe
```

O script compila em C11 com `-Wall -Wextra` e usa as bibliotecas `-lraylib -lopengl32 -lgdi32 -lwinmm`.

## Pontos importantes da implementação

- [ui.c](ui.c) e [ui.h](ui.h) cuidam do desenho e da entrada do jogador. A interface consulta o estado da partida e aciona as funções públicas do motor.
- [main.c](main.c) controla o loop gráfico, o intervalo de 0,5 segundo entre ações dos bots e o reinício da partida.
- [uno.c](uno.c) garante que a primeira carta seja numérica, de 0 a 9. Também evita inserir uma carta inválida na mão quando o monte acaba e o descarte fica sem cartas para reciclar.
- Se a última carta for um Coringa ou um +4, a vitória é exibida depois da escolha da cor e da resolução do efeito.

## Verificação

A compilação terminou sem erros ou avisos. Foram concluídas 5.000 partidas simuladas. Também foram verificados o reinício pelo botão e pela tecla **R**, a renderização das telas e a abertura e o fechamento do executável no Windows.
