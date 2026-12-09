#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "equipes.h"
#include "jogos.h"
#include "chaves.h"

int verificaChaveamento(struct campeonato *campeonato, char time[50]){
    for(int i = 0; i < campeonato->quantidadeChaves; i++){
        for(int j = 0; j < 4; j++){
            if(strcmp(campeonato->chaveamento[i].times[j].nome, time) == 0){
                return 1;
            }
        }
    }
    return 0;
}

int chaveamentoAleatorio(struct campeonato *campeonato){
    defineJogos(campeonato);
    int aux;
    if(campeonato->quantidadeEquipes != 2 && campeonato->quantidadeEquipes != 4 && campeonato->quantidadeEquipes != 8 && campeonato->quantidadeEquipes != 16 && campeonato->quantidadeEquipes != 32){
        printf("Erro, a quantidade de equipes nao e valida\nPor favor, adicione ou remova equipes para a quantidade antender a:\n 2, 4, 8, 16 ou 32\n");
        return 1;
    }
    printf("Atencao!\nQualquer grupo previamente criado sera apagado e substituido\nDeseja continuar?\n1 - Sim\n2 - Nao\n");
    scanf("%d", &aux);
    if(aux != 1){
        campeonato->quantidadeChaves = 0;
        return 1;
    }
    for(int i = 0; i < campeonato->quantidadeChaves; i++){
        for(int j = 0; j < 4; j++){
            campeonato->chaveamento[i].times[j].nome[0] = '\0';
            campeonato->equipes[i*4+j].pontos = 0;
        }
    }
    if(campeonato->fase == 1){
        campeonato->quantidadeJogos = campeonato->totalJogos;
        for(int i = 0; i < campeonato->quantidadeChaves; i++){
            for(int j = 0; j < 4; j++){
                do{
                    aux = rand() % campeonato->quantidadeEquipes;     
                }while(verificaChaveamento(campeonato, campeonato->equipes[aux].nome));
                campeonato->chaveamento[i].times[j] = campeonato->equipes[aux];
            }
        }
    }
    if(campeonato->fase == 2){
        campeonato->quantidadeJogos = campeonato->totalJogos - campeonato->quantidadeChaves*6;//Em cada chave é realizada 6 jogos, portanto quantidade de chaves*6 = quantidade de jogos da fase de grupos
        if(campeonato->quantidadeEquipes == 2){
            campeonato->quantidadeJogos = 1;
        }
        for(int i = 0; i < campeonato->quantidadeChaves; i++){
            for(int j = 0; j < 2; j++){
                if(campeonato->quantidadeEquipes > 2){
                    do{
                        aux = rand() % (campeonato->quantidadeEquipes / 2);     
                    }while(verificaChaveamento(campeonato, campeonato->equipes[aux].nome));
                } else {
                    aux = j;
                }
                campeonato->chaveamento[i].times[j] = campeonato->equipes[aux];
            }
        }
    }
    if(campeonato->fase == 3){
        printf("Campeonato finalizado\n");
    }
    return 0;
}

void chaveamentoManual(struct campeonato *campeonato){
    defineJogos(campeonato);
    char time[50];
    int aux, aux2;
    if(campeonato->quantidadeEquipes != 2 && campeonato->quantidadeEquipes != 4 && campeonato->quantidadeEquipes != 8 && campeonato->quantidadeEquipes != 16 && campeonato->quantidadeEquipes != 32){
        printf("Erro, a quantidade de equipes nao e valida\nPor favor, adicione ou remova equipes para a quantidade antender a:\n 2, 4, 8, 16 ou 32\n");
        return;
    }
    printf("Atencao!\nQualquer grupo previamente criado sera apagado e substituido\nDeseja continuar?\n1 - Sim\n2 - Nao\n");
    scanf("%d", &aux);
    if(aux != 1){
        campeonato->quantidadeChaves = 0;
        return;
    }
    for(int i = 0; i < campeonato->quantidadeChaves; i++){
        for(int j = 0; j < 4; j++){
            campeonato->chaveamento[i].times[j].nome[0] = '\0';
            campeonato->equipes[i*4+j].pontos = 0;
        }
    }
    if(campeonato->fase == 1){
        campeonato->quantidadeJogos = campeonato->totalJogos;
        for(int i = 0; i < campeonato->quantidadeChaves; i++){
            for(int j = 0; j < 4; j++){
                do{
                    printf("Insira o nome do time %d do grupo %d:\n", j+1, i+1);
                    scanf(" %s", time);
                    aux = verificaEquipe(campeonato, time) + verificaChaveamento(campeonato, time);
                    if(aux){
                        printf("Erro, time nao encontrado ou ja esta em outro grupo\n");
                    }
                }while(aux);
                for(int k = 0; k < campeonato->quantidadeEquipes; k++){
                    if(strcmp(campeonato->equipes[k].nome, time) == 0){
                        campeonato->chaveamento[i].times[j] = campeonato->equipes[k];
                        break;
                    }
                }
            }
        }
    }
    if(campeonato->fase == 2){
        campeonato->quantidadeJogos = campeonato->totalJogos - campeonato->quantidadeChaves*6;
        for(int i = 0; i < campeonato->quantidadeChaves; i++){
            for(int j = 0; j < 2; j++){
                do{
                    do{
                        printf("Insira o nome do time %d do grupo %d:\n", j+1, i+1);
                        scanf(" %s", time);
                        aux = verificaEquipe(campeonato, time) + verificaChaveamento(campeonato, time);
                        if(aux){
                            printf("Erro, time nao encontrado ou ja esta em outro grupo\n");
                        }
                    }while(aux);
                    for(int k = 0; k < campeonato->quantidadeEquipes; k++){
                        if(strcmp(campeonato->equipes[k].nome, time) == 0){
                            if(campeonato->equipes[k].pontos < campeonato->equipes[campeonato->quantidadeEquipes/2].pontos){
                                printf("Erro, essa equipe nao passou para o mata-mata");
                                aux2 = 1;
                            }else{
                                campeonato->chaveamento[i].times[j] = campeonato->equipes[k];
                                aux2 = 0;
                            }
                            break;
                        }
                    }
                }while(aux2);
            }
        }
    }
    if(campeonato->fase == 3){
        printf("Campeonato finalizado\n");
    }
}

void mostrarChaves(struct campeonato *campeonato){
    if(campeonato == NULL){
        printf("Erro, campeonato nao foi carregado\n");
        return;
    }
    if(campeonato->quantidadeChaves == 0){
        printf("Erro, nao ha chaves cadastradas\n");
        return;
    }
    printf("Chaves:\n");
    if(campeonato->fase == 1){
        printf("Fase de grupos:\n");
        for(int i = 0; i < campeonato->quantidadeChaves; i++){
            printf("Grupo %d:\n", i+1);
            for(int j = 0; j < 4; j++){
                printf("%s\n", campeonato->chaveamento[i].times[j].nome);
            }
        }
    }
    if(campeonato->fase == 2){
        printf("Fase de mata-mata:\n");
        for(int i = 0; i < campeonato->quantidadeChaves; i++){
            printf("chave %d:\n", i+1);
            for(int j = 0; j < 2; j++){
                printf("%s\n", campeonato->chaveamento[i].times[j].nome);
            }
        }
    }
    if(campeonato->fase == 3){
        printf("Campeonato finalizado\n");
    }
}