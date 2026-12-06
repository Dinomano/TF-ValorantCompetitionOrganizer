#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "jogos.h"
#include "chaves.h"

void jogo(struct campeonato *campeonato, struct equipe time1, struct equipe time2){
    int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
    printf("Jogo: %s vs %s\n", time1.nome, time2.nome);
    do{
        printf("Insira o resultado do jogo:\n0 - Empate\n1 - %s ganhou\n2 - %s ganhou\n", time1.nome, time2.nome);
        scanf("%d", &campeonato->jogos[jogoAtual].resultado);
        switch(campeonato->jogos[jogoAtual].resultado){
            case 0:
                if(campeonato->fase == 1){
                    time1.pontos += 1;
                    time2.pontos += 1;
                    break;
                }else{
                    printf("Empates nao sao permitidos no mata-mata\n");
                    campeonato->jogos[jogoAtual].resultado = -1;
                }
            case 1:
                if(campeonato->fase == 3){ //para definir o 3° e 4° lugar
                    time1.pontos += 1;
                } else {
                    time1.pontos += 3;
                }
                break;
            case 2:
                if(campeonato->fase == 3){ //para definir o 3° e 4° lugar
                    time2.pontos += 1;
                } else {
                    time2.pontos += 3;
                }
                break;
            default:
                printf("Erro, resultado invalido\n");
        }
    }while(campeonato->jogos[jogoAtual].resultado < 0 || campeonato->jogos[jogoAtual].resultado > 2);
    campeonato->quantidadeJogos--;
    strcpy(campeonato->jogos[jogoAtual].time1, time1.nome);
    strcpy(campeonato->jogos[jogoAtual].time2, time2.nome);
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

void defineJogos(struct campeonato *campeonato){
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
        struct equipe time1, time2;
        int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
        for(int i = jogoAtual; i < campeonato->quantidadeChaves * 4; i++){
            for(int j = 0; j < 3; j++){
                time1 = campeonato->chaveamento[i%4].times[j];
                for(int k = j+1; k < 4; k++){
                    time2 = campeonato->chaveamento[i%4].times[k];
                    jogo(campeonato, time1, time2);
                    campeonato->chaveamento[i%4].times[j] = time1;
                    campeonato->chaveamento[i%4].times[k] = time2;
                    printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
                    int aux;
                    scanf("%d", &aux);
                    if(aux != 1){
                        return 1;
                    }
                }
            }
        }
    campeonato->fase = 2;
    return 0;
}

int mataMata(struct campeonato *campeonato){
        struct equipe time1, time2;
        struct chaves aux[8] = campeonato->chaveamento;
        int jogosMataMata = (campeonato->totalJogos-3)/4;
        int i = jogosMataMata-campeonato->quantidadeJogos;
        do{ //oitavas
            time1 = aux[i].times[0];
            time2 = aux[i].times[1];
            jogo(campeonato, time1, time2);
            int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
            int ganhador = campeonato->jogos[jogoAtual].resultado - 1;
            aux[i].times[0] = aux[i].times[ganhador];
            printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
            int aux1;
            scanf("%d", &aux1);
            if(aux1 != 1){
                return 1;
            }
            i++;
        }while(i < campeonato->quantidadeChaves && campeonato->quantidadeJogos > 0);
        do{ //quartas
            int j = 0;
            time1 = aux[j].times[0];
            time2 = aux[j+1].times[1];
            jogo(campeonato, time1, time2);
            int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
            int ganhador = campeonato->jogos[jogoAtual].resultado - 1;
            aux[j].times[0] = aux[j+ganhador].times[0];
            printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
            int aux1;
            scanf("%d", &aux1);
            if(aux1 != 1){
                return 1;
            }
            i++;
            j += 2;
        }while(i < campeonato->quantidadeChaves*1.5 && campeonato->quantidadeJogos > 0);
        do{ //semifinal
            int j = 0;
            time1 = aux[j].times[0];
            time2 = aux[j+2].times[1];
            jogo(campeonato, time1, time2);
            int jogoAtual = campeonato->totalJogos - campeonato->quantidadeJogos;
            int ganhador = campeonato->jogos[jogoAtual].resultado - 1;
            aux[j].times[0] = aux[j+ganhador].times[0];
            printf("Deseja continuar para o proximo jogo?\n1 - Sim\n2 - Nao\n");
            int aux1;
            scanf("%d", &aux1);
            if(aux1 != 1){
                return 1;
            }
            i++;
            j += 4;
        }while(i < campeonato->quantidadeChaves*1.75 && campeonato->quantidadeJogos > 0);
        if(i < campeonato->quantidadeChaves*1.875 && campeonato->quantidadeJogos > 0){ //final
            time1 = aux[0].times[0];
            time2 = aux[4].times[1];
            jogo(campeonato, time1, time2);
        }
    campeonato->fase = 3;
    jogo(campeonato, campeonato->equipes[2], campeonato->equipes[3]);//para definir o 3° e o 4° lugar
    return 0;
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
        defineJogos(campeonato);
        chaveamentoAleatorio(campeonato);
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
        for(int i = campeonato->quantidadeEquipes - 1; i >= campeonato->quantidadeEquipes/2; i--){
            printf("%d - %s\n", campeonato->quantidadeEquipes - i, campeonato->equipes[i].nome);
        }
        return;
    }
    if(campeonato->fase == 3){
        printf("Campeonato finalizado\n");
        return;
    }
}