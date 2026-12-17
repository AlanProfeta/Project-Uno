#ifndef UI_H
#define UI_H
#include "uno.h"

#define LARGURA 1100
#define ALTURA 660

void turno_jogador(Jogo *j, int *inicio);
void desenhar_jogo(Jogo *j, int inicio, int vencedor);
bool reiniciar_partida();

#endif
