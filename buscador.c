#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "buscador.h"

void buscador(struct campeonato *campeonato){
    char equipe[50];
    int equipeEncontrada = 0; //aparentemente, nem toda versão do c contém operações booleanas sem incluir uma biblioteca.
    printf("digite o nome da equipe:\n");
    scanf(" %s", equipe);
    for(int i=0; i < campeonato->quantidadeEquipes; i++){
        if(strcmp(equipe, campeonato->equipes[i].nome) == 0){
            equipeEncontrada = 1;
            printf("%s\nQuantidade de integrantes: %d\n", campeonato->equipes[i].nome, campeonato->equipes[i].quantidadeIntegrantes);
            for(int j = 0; j < campeonato->equipes[i].quantidadeIntegrantes; j++){
                printf("%d - %s\n", j+1, campeonato->equipes[i].integrantes[j]);
            }
            printf("Pontos: %d\n", campeonato->equipes[i].pontos);
        }
    }
    if(equipeEncontrada == 0){
        printf("Erro, equipe nao encontrada.\n");
    }
}
