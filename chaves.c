#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "chaves.h"
#include "equipes.h"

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

void chaveamentoAleatorio(struct campeonato *campeonato){
    int aux;
    printf("Atencao!\nQualquer grupo previamente criado sera apagado e substituido\nDeseja continuar?\n1 - Sim\n2 - Nao\n");
    scanf("%d", &aux);
    if(aux != 1){
        return;
    }
    for(int i = 0; i < campeonato->quantidadeChaves; i++){
        for(int j = 0; j < 4; j++){
            do{
                aux = rand() % campeonato->quantidadeEquipes;     
            }while(verificaChaveamento(campeonato, campeonato->equipes[aux].nome));
            campeonato->chaveamento[i].times[j] = campeonato->equipes[aux];
        }
    }
}

void chaveamentoManual(struct campeonato *campeonato){
    char time[50];
    printf("Atencao!\nQualquer grupo previamente criado sera apagado e substituido\nDeseja continuar?\n1 - Sim\n2 - Nao\n");
    int aux;
    scanf("%d", &aux);
    if(aux != 1){
        return;
    }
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

void chaveamentoMataMata(struct campeonato *campeonato){
    int aux;
    printf("Atencao!\nQualquer grupo previamente criado sera apagado e substituido\nDeseja continuar?\n1 - Sim\n2 - Nao\n");
    scanf("%d", &aux);
    if(aux != 1){
        return;
    }
    for(int i = 0; i < campeonato->quantidadeChaves; i++){
        for(int j = 0; j < 4; j++){
            do{
                aux = rand() % campeonato->quantidadeEquipes;     
            }while(verificaChaveamento(campeonato, campeonato->equipes[aux].nome));
            campeonato->chaveamento[i].times[j] = campeonato->equipes[aux];
        }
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
    for(int i = 0; i < campeonato->quantidadeChaves; i++){
        printf("Grupo %d:\n", i+1);
        for(int j = 0; j < 4; j++){
            printf("%s\n", campeonato->chaveamento[i].times[j].nome);
        }
    }
}