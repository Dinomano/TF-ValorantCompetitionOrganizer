#include <stdio.h>
#include <string.h>
#include "estruturas.h"
#include "equipes.h"

int criarEquipe(struct campeonato *campeonato){
    if(campeonato == NULL){
        printf("Erro, campeonato nao foi carregado\n");
        return 1;
    }
    if(campeonato->quantidadeEquipes >= 32){
        printf("Erro, o campeonato ja possui o numero maximo de equipes\n");
        return 1;
    }
    campeonato->quantidadeEquipes++;
    struct equipe aux;
    do{
        printf("Insira o nome da equipe:\n");
        scanf(" %s", aux.nome);
        for(int i = 0; i<campeonato->quantidadeEquipes-1; i++){
            if(strcmp(aux.nome, campeonato->equipes[i].nome) == 0){
                printf("Erro, ja existe uma equipe com esse nome\n\n");
                aux.nome[0] = '\0';
            }
        }
    }while(aux.nome[0] == '\0');
    do{
        printf("Insira a quantidade de integrantes:\n");
        scanf("%d", &aux.quantidadeIntegrantes);
        if(aux.quantidadeIntegrantes > 10){
            printf("Erro, a equipe contem mais membros do que o permitido\n\n");
        }else if(aux.quantidadeIntegrantes < 5){
            printf("Erro, a equipe deve conter pelo menos 5 membros\n\n");
        }
    }while((aux.quantidadeIntegrantes > 10) || (aux.quantidadeIntegrantes < 5));
    for(int i = 0; i<aux.quantidadeIntegrantes; i++){
        printf("Insira o nome do %d jogador:\n", i+1);
        scanf(" %s", aux.integrantes[i]);
    }
    aux.pontos = 0;
    campeonato->equipes[campeonato->quantidadeEquipes - 1] = aux;
    return 0;
}

void mostrarEquipes(struct campeonato *campeonato){
    if(campeonato == NULL){
        printf("Erro, campeonato nao foi carregado\n");
        return;
    }
    if(campeonato->quantidadeEquipes == 0){
        printf("Erro, nao ha equipes cadastradas\n");
        return;
    }
    printf("Equipes:\n");
    for(int i = 0; i<campeonato->quantidadeEquipes; i++){
        printf("Equipe %d - %s\n", i+1, campeonato->equipes[i].nome);
    }
}

int apagarEquipe(struct campeonato *campeonato){
    if(campeonato == NULL){
        printf("Erro, campeonato nao foi carregado\n");
        return 1;
    }
    if(campeonato->quantidadeEquipes == 0){
        printf("Erro, nao ha equipes cadastradas\n");
        return 1;
    }
    char equipe[100];
    printf("Insira o nome da equipe que deseja apagar:\n");
    scanf(" %s", equipe);
    for(int i = 0; i<campeonato->quantidadeEquipes; i++){
        if(strcmp(equipe, campeonato->equipes[i].nome) == 0){
            for(int j = i; j<campeonato->quantidadeEquipes-1; j++){
                campeonato->equipes[j] = campeonato->equipes[j+1];
            }
            printf("Equipe %s apagada com sucesso\n", equipe);
            break;
        }
    }

    campeonato->quantidadeEquipes--;
    return 0;
}

int verificaEquipe(struct campeonato *campeonato, char time[50]){
    for(int i = 0; i < campeonato->quantidadeEquipes; i++){
        if(strcmp(campeonato->equipes[i].nome, time) == 0){
            return 0;
        }
    }
    return 1;
}