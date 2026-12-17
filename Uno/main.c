#include "raylib.h"
#include "uno.h"
#include "bot.h"
#include "ui.h"

int main(){
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(LARGURA, ALTURA, "UNO");
    SetTargetFPS(60);

    Jogo j = inicializar_jogo();
    int vencedor = -1;
    int inicio = 0;
    float tempo = 0;

    while(!WindowShouldClose()){
        if(vencedor != -1){
            if(reiniciar_partida()){
                j = inicializar_jogo();
                vencedor = -1;
                inicio = 0;
                tempo = 0;
            }
        }else{
            if(j.jogador == 0){
                turno_jogador(&j, &inicio);
            }else{
                tempo += GetFrameTime();
                if(tempo >= 0.5f){
                    turno_bot(&j);
                    tempo = 0;
                }
            }

            if(!j.aguardando_cor){
                for(int i=0; i<4; i++){
                    if(mao_quantia(j.mao[i]) == 0){
                        vencedor = i;
                        break;
                    }
                }
            }
        }

        BeginDrawing();
        desenhar_jogo(&j, inicio, vencedor);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
