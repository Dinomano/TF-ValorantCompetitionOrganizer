#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include "buscador.h"

void buscador(struct campeonato *campeonato){
printf("digite o nome da equipe:\n");
char equipe[50];
scanf("%s", equipe);
for(int i=0; i<campeonato->quantidadeEquipes;i++){
    if(strcmp(equipe,campeonato->equipes[i].nome)==0){
        printf("%s/n");
        for()
    }
}

}
