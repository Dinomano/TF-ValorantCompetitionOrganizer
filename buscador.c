#include <stdio.h>
#include <stdlib.h>
#include "buscador.h"

void buscador(struct campeonato *campeonato){
    char equipe[50];
    bool equipeEncontrada = false;
    printf("digite o nome da equipe:\n");
    scanf(" %s", equipe);
    for(int i=0; i<campeonato->quantidadeEquipes-1;i++){
        if(strcmp(equipe,campeonato->equipes[i].nome)==0){
            equipeEncontrada = true;
            printf("%s/nQuantidade de integrantes: %d\n", campeonato->equipes[i].nome, campeonato->equipes[i].quantidadeIntegrantes);
            for(int j = 0; j < campeonato->equipes[i].quantidadeIntegrantes; j++){
                printf("%d - %s\n", j+1, campeonato->equipes[i].integrantes[j]);
            }
            printf("Pontos: %d", campeonato->equipes[i].pontos);
        }
    }
    if(equipeEncontrada = false){
        printf("Erro, equipe nao encontrada.\n");
    }
}
