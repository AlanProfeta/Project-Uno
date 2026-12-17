#include "ui.h"
#include "raylib.h"

#define POR_PAGINA 9

static Color cores[] = {RED, BLUE, GREEN, YELLOW, BLACK};
static Color fundo = {14, 33, 46, 255};
static Color claro = {181, 214, 210, 255};
static Color destaque = {114, 246, 193, 255};
static const char *nomes_cores[] = {"Vermelho", "Azul", "Verde", "Amarelo"};
static const char *valores[] = {
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
    "PULAR", "INV", "+2", "CORINGA", "+4"
};
static Rectangle compra = {420, 147, 106, 152};
static Rectangle anterior = {20, 543, 48, 60};
static Rectangle proxima = {1032, 543, 48, 60};
static Rectangle reiniciar = {422, 348, 256, 50};

static bool mouse_em(Rectangle r){
    return CheckCollisionPointRec(GetMousePosition(), r);
}

static Rectangle botao_cor(int i){
    Rectangle r = {288 + i*134, 326, 122, 64};
    return r;
}

static Rectangle posicao_carta(int i, int qtd){
    if(qtd > POR_PAGINA) qtd = POR_PAGINA;
    int x = (LARGURA - qtd*104 + 12)/2;
    Rectangle r = {x + i*104, 506, 92, 134};
    return r;
}

bool reiniciar_partida(){
    return IsKeyPressed(KEY_R) || (mouse_em(reiniciar) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
}

void turno_jogador(Jogo *j, int *inicio){
    if(!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;

    if(j->aguardando_cor){
        for(int i=0; i<4; i++){
            if(mouse_em(botao_cor(i))){
                escolher_cor(j, i);
                return;
            }
        }
        return;
    }
    int qtd = mao_quantia(j->mao[0]);
    if(mouse_em(compra)){
        comprar_carta(j);
        if(mao_quantia(j->mao[0]) > qtd){
            *inicio = (qtd/POR_PAGINA)*POR_PAGINA;
        }
    }else if(*inicio > 0 && mouse_em(anterior)){
        *inicio -= POR_PAGINA;
    }else if(*inicio + POR_PAGINA < qtd && mouse_em(proxima)){
        *inicio += POR_PAGINA;
    }else{
        int primeira = *inicio;
        for(int i=0; i<POR_PAGINA && primeira+i<qtd; i++){
            if(mouse_em(posicao_carta(i, qtd-primeira))){
                jogar_carta(j, primeira+i);
                if(*inicio > 0 && *inicio == mao_quantia(j->mao[0])){
                    *inicio -= POR_PAGINA;
                }
                return;
            }
        }
    }
}

static void texto_centralizado(const char *texto, int x, int y, int tamanho, Color cor){
    DrawText(texto, x-MeasureText(texto, tamanho)/2, y-tamanho/2, tamanho, cor);
}

static Color cor_texto(Cor cor){
    if(cor == AMARELO || cor == VERDE){
        return fundo;
    }
    return WHITE;
}

static void desenhar_simbolo(int x, int y, int lado){
    for(int i=0; i<4; i++){
        Rectangle r = {x + (i%2)*(lado+2)-lado-1, y + (i/2)*(lado+2)-lado-1, lado, lado};
        DrawRectangleRounded(r, 0.4f, 6, cores[i]);
    }
}

static void desenhar_carta(Carta c, Rectangle r){
    int x = r.x + r.width/2;
    int y = r.y + r.height/2;
    Color tinta = cor_texto(c.cor);
    const char *valor = valores[c.valor];
    int tamanho = 52;
    if(c.valor >= 10){
        tamanho = 32;
        if(c.valor == 10) tamanho = 22;
        if(c.valor == 13) tamanho = 18;
    }
    DrawRectangleRounded(r, 0.17f, 8, cores[c.cor]);
    DrawRectangleRoundedLinesEx(r, 0.17f, 8, 3, WHITE);
    DrawEllipse(x, y, r.width*0.43f, r.height*0.33f, Fade(tinta, 0.12f));
    texto_centralizado(valor, x, y, tamanho, tinta);
    if(c.valor <= 9 || c.valor == 12 || c.valor == 14){
        DrawText(valor, r.x+7, r.y+5, 16, tinta);
        DrawText(valor, r.x+r.width-7-MeasureText(valor, 16), r.y+r.height-21, 16, tinta);
    }
}

static void desenhar_bot(Jogo *j, int i, int x, int y){
    int qtd = mao_quantia(j->mao[i]);
    Color borda = claro;
    if(j->jogador == i) borda = destaque;

    for(int k=-1; k<=1; k++){
        Rectangle r = {x-21+k*26, y-76+k*k*7, 42, 60};
        DrawRectangleRounded(r, 0.2f, 6, fundo);
        DrawRectangleRoundedLinesEx(r, 0.2f, 6, 2, borda);
        desenhar_simbolo(r.x+21, r.y+26, 6);
    }
    Rectangle nome = {x-90, y-20, 180, 40};
    DrawRectangleRounded(nome, 1, 12, fundo);
    if(j->jogador == i) DrawRectangleRoundedLinesEx(nome, 1, 12, 3, destaque);
    texto_centralizado(TextFormat("Bot %d", i), x-48, y, 20, WHITE);
    DrawLine(x-9, y-10, x-9, y+10, Fade(claro, 0.5f));
    texto_centralizado(TextFormat("%d carta%s", qtd, qtd == 1 ? "" : "s"), x+38, y, 18, borda);
}

static void desenhar_mesa(Jogo *j){
    ClearBackground(fundo);
    DrawRectangleGradientV(0, 0, LARGURA, 444, (Color){13, 62, 67, 255}, (Color){12, 89, 78, 255});
    Rectangle mesa = {26, 68, 1048, 344};
    DrawRectangleRoundedLinesEx(mesa, 1, 40, 2, Fade(claro, 0.22f));
    desenhar_simbolo(42, 34, 12);
    DrawText("UNO", 68, 19, 30, WHITE);
    const char *sentido = "Sentido horário";
    if(j->sentido == -1) sentido = "Sentido anti-horário";
    DrawText(sentido, 1070-MeasureText(sentido, 20), 24, 20, claro);

    desenhar_bot(j, 1, 138, 260);
    desenhar_bot(j, 2, 550, 92);
    desenhar_bot(j, 3, 962, 260);

    for(int i=-1; i<=1; i+=2){
        int x = 550 + i*174;
        int y = 226 + i*j->sentido*36;
        DrawLineEx((Vector2){x, 190}, (Vector2){x, 262}, 4, claro);
        DrawLineEx((Vector2){x, y}, (Vector2){x-12, y-14*i*j->sentido}, 4, claro);
        DrawLineEx((Vector2){x, y}, (Vector2){x+12, y-14*i*j->sentido}, 4, claro);
    }

    Color borda = WHITE;
    if(j->jogador == 0 && mouse_em(compra)) borda = destaque;
    Rectangle verso = {427, 154, 92, 138};
    DrawRectangleRounded(compra, 0.17f, 8, fundo);
    DrawRectangleRoundedLinesEx(compra, 0.17f, 8, 3, borda);
    DrawRectangleRoundedLinesEx(verso, 0.12f, 8, 2, Fade(borda, 0.4f));
    desenhar_simbolo(473, 223, 21);
    if(pilha_vazia(j->pilha[0]) && pilha_quantia(j->pilha[1]) == 1){
        texto_centralizado("PASSAR", 473, 324, 20, borda);
    }else{
        texto_centralizado("COMPRAR", 473, 324, 20, borda);
    }
    desenhar_carta(pilha_topo(j->pilha[1]), (Rectangle){574, 147, 106, 152});
    texto_centralizado("DESCARTE", 627, 324, 20, WHITE);

    Rectangle ativa = {412, 357, 276, 42};
    DrawRectangleRounded(ativa, 1, 12, fundo);
    DrawText("Cor ativa", 434, 368, 20, claro);
    DrawCircle(550, 378, 10, cores[j->cor_jogo]);
    texto_centralizado(nomes_cores[j->cor_jogo], 623, 378, 20, WHITE);
}

static void desenhar_mao(Jogo *j, int inicio){
    int qtd = mao_quantia(j->mao[0]);
    DrawText(TextFormat("Você   |   %d carta%s", qtd, qtd == 1 ? "" : "s"), 28, 458, 20, claro);
    if(j->jogador == 0){
        texto_centralizado("Sua vez", 550, 468, 24, destaque);
    }else if(j->aguardando_cor){
        texto_centralizado(TextFormat("Bot %d está escolhendo a cor", j->jogador), 550, 468, 20, claro);
    }else{
        texto_centralizado(TextFormat("Vez do Bot %d", j->jogador), 550, 468, 20, claro);
    }
    if(qtd > POR_PAGINA){
        DrawText(TextFormat("%d / %d", inicio/POR_PAGINA+1, (qtd-1)/POR_PAGINA+1), 1004, 458, 20, claro);
        if(inicio > 0) texto_centralizado("<", anterior.x+24, 573, 40, WHITE);
        if(inicio+POR_PAGINA < qtd) texto_centralizado(">", proxima.x+24, 573, 40, WHITE);
    }
    for(int i=0; i<POR_PAGINA && inicio+i<qtd; i++){
        Carta c = mao_ver_carta(j->mao[0], inicio+i);
        Rectangle r = posicao_carta(i, qtd-inicio);
        bool pode = pode_jogar_carta(c, j->carta_atual, j->cor_jogo);
        if(j->jogador == 0 && pode && mouse_em(r)) r.y -= 12;
        desenhar_carta(c, r);
        if(j->jogador == 0 && !pode){
            DrawRectangleRounded(r, 0.17f, 8, Fade(fundo, 0.4f));
        }
    }
}

void desenhar_jogo(Jogo *j, int inicio, int vencedor){
    desenhar_mesa(j);
    desenhar_mao(j, inicio);
    if(vencedor != -1 || (j->aguardando_cor && j->jogador == 0)){
        DrawRectangle(0, 0, LARGURA, ALTURA, Fade(BLACK, 0.65f));
        Rectangle caixa = {250, 224, 600, 212};
        DrawRectangleRounded(caixa, 0.18f, 12, fundo);
        if(vencedor != -1){
            const char *mensagem = "Você venceu!";
            if(vencedor != 0) mensagem = TextFormat("Bot %d venceu!", vencedor);
            texto_centralizado(mensagem, 550, 290, 40, WHITE);
            DrawRectangleRounded(reiniciar, 0.4f, 8, mouse_em(reiniciar) ? WHITE : destaque);
            texto_centralizado("Jogar de novo (R)", 550, 373, 22, fundo);
        }else{
            texto_centralizado("Escolha a nova cor", 550, 278, 30, WHITE);
            for(int i=0; i<4; i++){
                Rectangle r = botao_cor(i);
                DrawRectangleRounded(r, 0.3f, 8, cores[i]);
                if(mouse_em(r)) DrawRectangleRoundedLinesEx(r, 0.3f, 8, 3, WHITE);
                texto_centralizado(nomes_cores[i], r.x+61, r.y+32, 20, cor_texto(i));
            }
        }
    }
}
