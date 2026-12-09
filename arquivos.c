#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivos.h"
#include "estruturas.h"

struct campeonato* criar(){
    FILE *save;
    printf("Insira o nome do arquivo:\n");
    scanf(" %s", nomeSave);
    strcat(nomeSave, ".bin");
    save = fopen(nomeSave, "wb");
    if(save == NULL){
        printf("Erro ao criar o arquivo.");
        return NULL;
    }
    struct campeonato *campeonato = calloc(1, sizeof(struct campeonato)); //calloc aloca memória e zera todos os campos, diferentemente do malloc que apenas aloca memória 
    campeonato->fase = 1;
    fclose(save);
    return campeonato;
}

struct campeonato* ler(){
    FILE *save;
    printf("Insira o nome do arquivo:\n");
    scanf(" %s", nomeSave);
    strcat(nomeSave, ".bin");
    save = fopen(nomeSave, "rb");
    if(save == NULL){
        printf("Erro, o arquivo nao existe ou nao foi encontrado.\n");
        return NULL;
    }
    struct campeonato *campeonato = calloc(1, sizeof(struct campeonato));
    fread(campeonato, sizeof(struct campeonato), 1, save);
    fclose(save);
    return campeonato;
}

int salvar(struct campeonato *campeonato){
    FILE *save;
    int aux = 0;
    for(int i = 0; i < 5; i++){
        save = fopen(nomeSave, "wb");
        if(save != NULL){
            break;
        }
        aux++;
    }
    if(aux == 5){
        printf("Erro ao salvar arquivo");
        return 1;
    }
    fwrite(campeonato, sizeof(struct campeonato), 1, save);
    free(campeonato);
    fclose(save);
    return 0;
}