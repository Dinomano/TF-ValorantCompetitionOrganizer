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
        if(aux.quantidadeIntegrantes > 7){
            printf("Erro, a equipe nao pode conter mais de 7 membros\n\n");
        }else if(aux.quantidadeIntegrantes < 5){
            printf("Erro, a equipe deve conter pelo menos 5 membros\n\n");
        }
    }while((aux.quantidadeIntegrantes > 7) || (aux.quantidadeIntegrantes < 5));
    for(int i = 0; i<aux.quantidadeIntegrantes; i++){
        printf("Insira o nome do %d jogador:\n", i+1);
        scanf(" %s", aux.integrantes[i]);
    }
    aux.pontos = 0;
    campeonato->equipes[campeonato->quantidadeEquipes - 1] = aux;
    campeonato->quantidadeChaves = 0;
    return 0;
}

void organizarEquipes(struct campeonato *campeonato){
    struct equipe aux;
    for(int i = 0; i<campeonato->quantidadeEquipes; i++){
        for(int j = i+1; j<campeonato->quantidadeEquipes; j++){
            if(campeonato->equipes[i].pontos < campeonato->equipes[j].pontos){
                aux = campeonato->equipes[i];
                campeonato->equipes[i] = campeonato->equipes[j];
                campeonato->equipes[j] = aux;
            }
        }
    }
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
        printf("%d lugar - %s\n", i+1, campeonato->equipes[i].nome);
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
    char equipe[50];
    printf("Insira o nome da equipe que deseja apagar:\n");
    scanf(" %s", equipe);
    for(int i = 0; i<campeonato->quantidadeEquipes; i++){
        if(strcmp(equipe, campeonato->equipes[i].nome) == 0){
            for(int j = i; j<campeonato->quantidadeEquipes-1; j++){
                campeonato->equipes[j] = campeonato->equipes[j+1];
            }
            campeonato->quantidadeChaves = 0;
            campeonato->quantidadeEquipes--;
            printf("Equipe %s apagada com sucesso\n", equipe);
            break;
        }
    }
    return 0;
}

void editarEquipe(struct campeonato *campeonato){
     if(campeonato == NULL){
        printf("Erro, campeonato nao foi carregado\n");
        return;
    }
    if(campeonato->quantidadeEquipes == 0){
        printf("Erro, nao ha equipes cadastradas\n");
        return;
    }
    char equipe[50], novoNome[50], nomeAntigo[50];
    int opcao;
    int aux;
    printf("Insira o nome da equipe que deseja editar:\n");
    scanf(" %s", equipe);
    for(int i = 0; i<campeonato->quantidadeEquipes; i++){
        if(strcmp(equipe, campeonato->equipes[i].nome) == 0){
            printf("%s:\n", campeonato->equipes[i].nome);
            for(int j = 0; j < campeonato->equipes[i].quantidadeIntegrantes; j++){
                printf("%d - %s\n", j+1, campeonato->equipes[i].integrantes[j]);
            }
            printf("O que deseja editar?\n0 - nome da equipe\n(1 - 7) - Nome de integrante\n8 - novo integrante\n9 - excluir integrante\n");
            scanf("%d", &opcao);
            switch (opcao){
            case 0:
                do{
                    printf("insira o novo nome da equipe:\n");
                    scanf(" %s", novoNome);
                    if(strcmp(novoNome, campeonato->equipes[i].nome) == 0){
                        printf("Erro, o nome inserido não pode ser o mesmo\n");
                        break;
                    }
                    aux = verificaEquipe(campeonato, novoNome);
                    strcpy(nomeAntigo, campeonato->equipes[i].nome);
                    strcpy(campeonato->equipes[i].nome, novoNome);
                    if(aux == 0 && strcmp(novoNome, nomeAntigo) != 0){
                        printf("Erro, o nome inserido pertence a outra equipe\n");
                        strcpy(campeonato->equipes[i].nome, nomeAntigo);
                        do{
                            printf("Deseja tentar novamente?\n0 - sim\t1 - nao\n");
                            scanf("%d", &aux);
                        }while(aux != 1 && aux != 0);
                    }
                }while(aux == 0);
                break;
            case 8:
                if(campeonato->equipes[i].quantidadeIntegrantes < 7){
                    campeonato->equipes[i].quantidadeIntegrantes++;
                    int indice = campeonato->equipes[i].quantidadeIntegrantes -1;
                    printf("insira o nome do novo jogador:\n");
                    scanf(" %s", campeonato->equipes[i].integrantes[indice]);
                }else{
                    printf("Erro, a equipe esta cheia\n");
                    break;
                }
                break;
            case 9:
                aux = 0;
                if(campeonato->equipes[i].quantidadeIntegrantes == 5){
                    printf("Erro, a equipe nao pode conter menos de 5 membros.\n");
                    break;
                }
                printf("Insira o nome do integrante a ser excluido:\n");
                scanf(" %s", novoNome);
                for(int j = 0; j < campeonato->equipes[i].quantidadeIntegrantes; j++){
                    if(strcmp(novoNome, campeonato->equipes[i].integrantes[j]) == 0){
                        for(int k = j; k < campeonato->equipes[i].quantidadeIntegrantes - 1; k++){
                            strcpy(campeonato->equipes[i].integrantes[k], campeonato->equipes[i].integrantes[k+1]);
                        }
                        campeonato->equipes[i].quantidadeIntegrantes--;
                        aux = 1;
                        break;
                    }
                }
                if(aux == 0){
                    printf("Erro, jogador nao encontrado.\n");
                }
                break;
            default:
                if(opcao <= 7 && opcao >= 1){
                    if(opcao <= campeonato->equipes[i].quantidadeIntegrantes){
                        printf("Insira o novo nome do jogador:\n");
                        scanf(" %s", campeonato->equipes[i].integrantes[opcao-1]);
                    }else{
                        printf("Erro, o jogador que você inseiru nao existe\n");
                        break;
                    }
                }else{
                    printf("Erro, opcao invalida\n");
                    break;
                }
            }
            break;
        }
    }
}

int verificaEquipe(struct campeonato *campeonato, char time[50]){
    for(int i = 0; i < campeonato->quantidadeEquipes; i++){
        if(strcmp(campeonato->equipes[i].nome, time) == 0){
            return 0;
        }
    }
    return 1;
}