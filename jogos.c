#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "chaves.h"
#include "equipes.h"
#include "jogos.h"

void jogo(struct campeonato *campeonato, struct equipe *time1, struct equipe *time2){
    int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
    printf("Jogo: %s vs %s\n", time1->nome, time2->nome);
    do{
        printf("Insira o resultado do jogo:\n0 - Empate\n1 - %s ganhou\n2 - %s ganhou\n", time1->nome, time2->nome);
        scanf("%d", &campeonato->jogos[jogoAtual].resultado);
        switch(campeonato->jogos[jogoAtual].resultado){
            case 0:
                if(campeonato->fase == 1){
                    time1->pontos += 1;
                    time2->pontos += 1;
                    break;
                }else{
                    printf("Empates nao sao permitidos no mata-mata\n");
                    campeonato->jogos[jogoAtual].resultado = -1;
                    break;
                }
            case 1:
                if(campeonato->fase == 3){ //para definir o 3° e 4° lugar
                    time1->pontos = time2->pontos + 1; //Para garantir que vai ficar em terceiro lugar
                } else {
                    time1->pontos += 3;
                }
                break;
            case 2:
                if(campeonato->fase == 3){ //para definir o 3° e 4° lugar
                    time2->pontos = time1->pontos + 1;
                } else {
                    time2->pontos += 3;
                }
                break;
            default:
                printf("Erro, resultado invalido\n");
        }
    }while(campeonato->jogos[jogoAtual].resultado < 0 || campeonato->jogos[jogoAtual].resultado > 2);
    campeonato->quantidadeJogos--;
    if(campeonato->quantidadeJogos == 0){
        time1->pontos += 5; //
        time2->pontos += 5; // para garantir que o primeiro e o segundo lugar vão realmente ficar nessas posições.
    }
    strcpy(campeonato->jogos[jogoAtual].time1, time1->nome);
    strcpy(campeonato->jogos[jogoAtual].time2, time2->nome);
    for(int i = 0; i < campeonato->quantidadeEquipes; i++){
        if(strcmp(campeonato->equipes[i].nome, time1->nome) == 0){
            campeonato->equipes[i] = *time1;
        }
        if(strcmp(campeonato->equipes[i].nome, time2->nome) == 0){
            campeonato->equipes[i] = *time2;
        }
    }
    organizarEquipes(campeonato);
}

void defineJogos(struct campeonato *campeonato){
    if(campeonato->fase == 3){
        campeonato->fase = 1;
    }
    switch(campeonato->quantidadeEquipes){
        case 2:
            campeonato->quantidadeJogos = 1;
            campeonato->totalJogos = 1;
            campeonato->quantidadeChaves = 1;
            campeonato->fase = 2;
            break;
        case 4:
            campeonato->quantidadeJogos = 7;
            campeonato->totalJogos = 7;
            campeonato->quantidadeChaves = 1;
            break;
        case 8:
            campeonato->quantidadeJogos = 15;
            campeonato->totalJogos = 15;
            campeonato->quantidadeChaves = 2;
            break;
        case 16:
            campeonato->quantidadeJogos = 31;
            campeonato->totalJogos = 31;
            campeonato->quantidadeChaves = 4;
            break;
        case 32:
            campeonato->quantidadeJogos = 63;
            campeonato->totalJogos = 63;
            campeonato->quantidadeChaves = 8;
            break;
    }

}

int faseDeGrupos(struct campeonato *campeonato){
        struct equipe *time1, *time2;
        int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
        int i, j, k;
        do{
            k = jogoAtual % campeonato->quantidadeChaves; // para que cada jogo seja de uma chave
            int confronto = jogoAtual / campeonato->quantidadeChaves;
            if(confronto < 3){
                i = 0;
                j = confronto + 1;
            } else if(confronto < 5){
                i = 1;
                j = confronto -1;
            } else {
                i = 2;
                j = 3;
            }
            if(jogoAtual >= campeonato->quantidadeChaves*6){
                break;
            }
            time1 = &campeonato->chaveamento[k].times[i];
            time2 = &campeonato->chaveamento[k].times[j];
            jogo(campeonato, time1, time2);
            printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
            int aux;
            scanf("%d", &aux);
            if(aux != 1){
                return 1;
            }
            jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
        }while(jogoAtual < campeonato->quantidadeChaves*6);
    campeonato->fase = 2;
    return 0;
}

int mataMata(struct campeonato *campeonato){
        struct equipe *time1, *time2;
        struct chaves aux[8];
        memcpy(aux, campeonato->chaveamento, sizeof(aux));
        int jogosMataMata = (campeonato->totalJogos-3)/4;
        int i = jogosMataMata - campeonato->quantidadeJogos;
        int j = 0;
        if(campeonato->quantidadeEquipes == 2){
            i = 0;
        }
        while(i < campeonato->quantidadeChaves && campeonato->quantidadeJogos > 0){ //oitavas
            time1 = &aux[i].times[0];
            time2 = &aux[i].times[1];
            jogo(campeonato, time1, time2); 
            int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos - 1;
            int ganhador = campeonato->jogos[jogoAtual].resultado - 1;
            aux[i].times[0] = aux[i].times[ganhador];
            memcpy(campeonato->chaveamento, aux, sizeof(aux));
            printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
            int aux1;
            scanf("%d", &aux1);
            if(aux1 != 1){
                return 1;
            }
            i++;
        }
        while(i < campeonato->quantidadeChaves*1.5 && campeonato->quantidadeJogos > 0){ //quartas
            j = (i - campeonato->quantidadeChaves) * 2;
            time1 = &aux[j].times[0];
            time2 = &aux[j+1].times[0];
            jogo(campeonato, time1, time2);
            int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos - 1;
            int ganhador = campeonato->jogos[jogoAtual].resultado - 1;
            aux[j].times[0] = aux[j+ganhador].times[0];
            memcpy(campeonato->chaveamento, aux, sizeof(aux));
            printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
            int aux1;
            scanf("%d", &aux1);
            if(aux1 != 1){
                return 1;
            }
            i++;
        }
        while(i < campeonato->quantidadeChaves*1.75 && campeonato->quantidadeJogos > 0){ //semifinal
            j = (i - campeonato->quantidadeChaves*1.5) * 4;
            time1 = &aux[j].times[0];
            time2 = &aux[j+2].times[0];
            jogo(campeonato, time1, time2);
            int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos - 1;
            int ganhador = campeonato->jogos[jogoAtual].resultado - 1;
            aux[j].times[0] = aux[j+ganhador].times[0];
            memcpy(campeonato->chaveamento, aux, sizeof(aux));
            printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
            int aux1;
            scanf("%d", &aux1);
            if(aux1 != 1){
                return 1;
            }
            i++;
        }
        if(i < campeonato->quantidadeChaves*1.875 && campeonato->quantidadeJogos > 0){ //final
            time1 = &aux[0].times[0];
            time2 = &aux[4].times[0];
            jogo(campeonato, time1, time2);
            memcpy(campeonato->chaveamento, aux, sizeof(aux));
        }
    campeonato->fase = 3;
    if(campeonato->quantidadeEquipes >= 4){
        printf("Disputa pelo 3 lugar:\n");
        jogo(campeonato, &campeonato->equipes[2], &campeonato->equipes[3]);//para definir o 3° e o 4° lugar
    }
    return 0;
}

void mostrarJogos(struct campeonato *campeonato){
    int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
    if(campeonato->quantidadeEquipes > 2){
        printf("Jogos da fase de grupos:\n");
        for(int i = 0; i < jogoAtual; i++){
            if(i == campeonato->quantidadeChaves*6){// 6*quantidade de chave = quantidade de jogos da fase de grupos
                printf("Mata-mata:\n");
            }
            printf("%d - %s vs %s\n", i+1, campeonato->jogos[i].time1, campeonato->jogos[i].time2);
        }  
    } else if(campeonato->quantidadeEquipes == 2){
        if(jogoAtual > 0){
            printf("1 - %s vs %s\n", campeonato->jogos[0].time1, campeonato->jogos[0].time2);
        }
    }
}

void buscarJogo(struct campeonato *campeonato){
    int indice;
    printf("Insira o indice do jogo que deseja saber mais:\n");
    scanf("%d", &indice);
        if(indice < 1 || indice > 64){
            printf("Erro, indice invalido.");
            return;
        }
    struct jogo aux = campeonato->jogos[indice-1];
    if(aux.time1[0] == '\0'){
        printf("Erro, partida nao cadastrada.\n");
        return;
    }
    printf("%d - %s vs %s\nGanhador: ", indice, aux.time1, aux.time2);
    if(aux.resultado == 1){
        printf("%s\n", aux.time1);
    }else if(aux.resultado == 2){
        printf("%s\n", aux.time2);
    }else{
        printf("empate\n");
    }
}

void editarJogo(struct campeonato *campeonato){
    int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
    int indice;
    if(campeonato->quantidadeJogos == 0){
        printf("Campeonato finalizado, nao e possivel editar.\n");
        return;
    }
    printf("Insira o indice do jogo que deseja editar:\n");
    scanf("%d", &indice);
    if(campeonato->fase == 2 && indice <= campeonato->quantidadeChaves*6){
        printf("Nao e possivel editar um jogo da fase de grupos durante o mata-mata\n");
        return;
    }
    if(indice < 1 || indice > jogoAtual){
        printf("Esse nao e um indice valido\n");
        return;
    }
    struct equipe time1, time2;
    for(int i = 0; i < campeonato->quantidadeEquipes; i++){
        if(strcmp(campeonato->jogos[indice-1].time1, campeonato->equipes[i].nome) == 0){
            time1 = campeonato->equipes[i];
        }
        if(strcmp(campeonato->jogos[indice-1].time2, campeonato->equipes[i].nome) == 0){
            time2 = campeonato->equipes[i];
        }
    }
    int resultadoAnterior = campeonato->jogos[indice-1].resultado;
    do{
        printf("Insira o resultado do jogo:\n0 - Empate\n1 - %s ganhou\n2 - %s ganhou\n", time1.nome, time2.nome);
        scanf("%d", &campeonato->jogos[indice-1].resultado);
        if(resultadoAnterior == campeonato->jogos[indice-1].resultado){
            break;
        }
        switch(campeonato->jogos[indice-1].resultado){
            case 0:
                if(campeonato->fase == 1){
                    if(resultadoAnterior == 1){
                        time1.pontos -= 2;
                        time2.pontos += 1;
                    } else {
                        time1.pontos += 1;
                        time2.pontos -= 2;
                    }
                    break;
                }else{
                    printf("Empates nao sao permitidos no mata-mata\n");
                    campeonato->jogos[indice-1].resultado = -1;
                    break;
                }
            case 1:
                if(resultadoAnterior == 2){
                    time1.pontos += 3;
                    time2.pontos -= 3;
                } else {
                    time1.pontos += 2;
                    time2.pontos -= 1;
                }
                break;
            case 2:
                if(resultadoAnterior == 1){
                    time1.pontos -= 3;
                    time2.pontos += 3;
                } else {
                    time1.pontos -= 1;
                    time2.pontos += 2;
                }
                break;
            default:
                printf("Erro, resultado invalido\n");
        }
    }while(campeonato->jogos[indice-1].resultado < 0 || campeonato->jogos[indice-1].resultado > 2);
    for(int i = 0; i < campeonato->quantidadeEquipes; i++){
        if(strcmp(campeonato->equipes[i].nome, time1.nome) == 0){
            campeonato->equipes[i] = time1;
        }
        if(strcmp(campeonato->equipes[i].nome, time2.nome) == 0){
            campeonato->equipes[i] = time2;
        }
    }
    organizarEquipes(campeonato);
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
    if(campeonato->quantidadeChaves == 0){
        printf("Erro, nao ha chaveamento\nDeseja criar um automaticamente?\n1 - Sim\n2 - Nao\n");
        int aux;
        scanf("%d", &aux);
        if(aux != 1){
            return;
        }
        if(chaveamentoAleatorio(campeonato)){
            return;
        }
    }
    if(campeonato->fase == 1){
        printf("Fase de grupos iniciada\n");
        if(faseDeGrupos(campeonato)){
            return;
        }
        printf("Fase de grupos finalizada\nDeseja continuar para o mata-mata?\n(Sera feito um chaveamento aleatorio)\n1 - Sim\n2 - Nao\n");
        int aux;
        scanf("%d", &aux);
        if(aux != 1){
            campeonato->quantidadeChaves = 0;
            return;
        }
        chaveamentoAleatorio(campeonato);
    }
    if(campeonato->fase == 2){
        printf("Fase de mata-mata iniciada\n");
        if(mataMata(campeonato)){
            return;
        }
        printf("Fase de mata-mata finalizada\nPlacar final:\n");
        mostrarEquipes(campeonato);
        return;
    }
    if(campeonato->fase == 3){
        printf("Campeonato finalizado\n");
        return;
    }
}