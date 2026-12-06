#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "jogos.h"
#include "chaves.h"

void jogo(struct campeonato *campeonato, struct equipe time1, struct equipe time2){
    int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
    printf("Jogo: %s vs %s\n", time1.nome, time2.nome);
    do{
        printf("Insira o resultado do jogo:\n0 - Empate\n1 - %s ganhou\n2 - %s ganhou\n", time1.nome, time2.nome);
        scanf("%d", &campeonato->jogos[jogoAtual].resultado);
        switch(campeonato->jogos[jogoAtual].resultado){
            case 0:
                time1.pontos += 1;
                time2.pontos += 1;
                break;
            case 1:
                time1.pontos += 3;
                break;
            case 2:
                time2.pontos += 3;
                break;
            default:
                printf("Erro, resultado invalido\n");
                return;
        }
    }while(campeonato->jogos[jogoAtual].resultado < 0 || campeonato->jogos[jogoAtual].resultado > 2);
    campeonato->quantidadeJogos--;
    strcpy(campeonato->jogos[jogoAtual].time1, time1.nome);
    strcpy(campeonato->jogos[jogoAtual].time2, time2.nome);
    for(int i = 0; i < campeonato->quantidadeEquipes; i++){
        if(strcmp(campeonato->equipes[i].nome, time1.nome) == 0){
            campeonato->equipes[i] = time1;
        }
        if(strcmp(campeonato->equipes[i].nome, time2.nome) == 0){
            campeonato->equipes[i] = time2;
        }
    }
}

void defineJogos(struct campeonato *campeonato){
    switch(campeonato->quantidadeEquipes){
        case 2:
            campeonato->quantidadeJogos = 1;
            campeonato->totalJogos = 1;
            campeonato->fase = 2;
            break;
        case 4:
            campeonato->quantidadeJogos = 7;
            campeonato->totalJogos = 7;
            break;
        case 8:
            campeonato->quantidadeJogos = 15;
            campeonato->totalJogos = 15;
            break;
        case 16:
            campeonato->quantidadeJogos = 31;
            campeonato->totalJogos = 31;
            break;
        case 32:
            campeonato->quantidadeJogos = 63;
            campeonato->totalJogos = 63;
            break;
    }

}

int faseDeGrupos(struct campeonato *campeonato){
        struct equipe time1, time2;
        int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
        for(int i = jogoAtual; i < campeonato->quantidadeChaves * 4; i++){
            for(int j = 0; j < 3; j++){
                time1 = campeonato->chaveamento[i%4].times[j];
                for(int k = j+1; k < 4; k++){
                    time2 = campeonato->chaveamento[i%4].times[k];
                    jogo(campeonato, time1, time2);
                    campeonato->chaveamento[i%4].times[j] = time1;
                    campeonato->chaveamento[i%4].times[k] = time2;
                    printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
                    int aux;
                    scanf("%d", &aux);
                    if(aux != 1){
                        return 1;
                    }
                }
            }
        }
    return 0;
}

void simularCampeonato(struct campeonato *campeonato){
    if(campeonato == NULL){
        printf("Erro, campeonato nao foi carregado\n");
        return;
    }
    if(campeonato->quantidadeEquipes != 2 && campeonato->quantidadeEquipes != 4 && campeonato->quantidadeEquipes != 8 && campeonato->quantidadeEquipes != 16 && campeonato->quantidadeEquipes != 32){
        printf("Erro, a quantidade de equipes nao e valida para simular jogos\nPor favor, adicione ou remova equipes para a quantidade antender a:\n 2, 4, 8, 16 ou 32\n");
        return;
    }
    defineJogos(campeonato);
    if(campeonato->fase == 1 && campeonato->quantidadeChaves == 0){
        printf("Erro, o campeonato esta na fase de grupos e nao ha chaveamento\nDeseja criar um automaticamente?\n1 - Sim\n2 - Nao\n");
        int aux;
        scanf("%d", &aux);
        if(aux != 1){
            return;
        }
        chaveamentoAutomatico(campeonato);
    }
    if(campeonato->fase == 1){
        if(faseDeGrupos(campeonato)){
            return;
        }
    }
    if(campeonato->fase == 2){

    }
}