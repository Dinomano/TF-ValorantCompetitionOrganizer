#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivos.h"
#include "estruturas.h"

struct campeonato* criar(){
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

void salvar(struct campeonato *campeonato){
    save = fopen(nomeSave, "wb");
    fwrite(campeonato, sizeof(struct campeonato), 1, save);
    free(campeonato);
    fclose(save);
}