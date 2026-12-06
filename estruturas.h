#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H
struct equipe{
    char nome[50];
    int quantidadeIntegrantes;
    char integrantes[10][50];
    int pontos; //O time ganha 0 se perder, 1 se empatar e 3 se ganhar.
};

struct jogo{
    char time1[50];
    char time2[50];
    int resultado; // 0 se empate, 1 time 1 ganhou e 2 time 2 ganhou
};

struct chaves{
    char times[4][50];
};

struct campeonato{
    struct equipe equipes[32];
    struct jogo jogos[63];
    struct chaves chaveamento[8];
    int quantidadeChaves; // 1, 2, 4 ou 8
    int quantidadeEquipes; // 4, 8, 16 ou 32
    int quantidadeJogos; //quantidade de jogos a serem jogados
    int totalJogos; //quantidade de jogos total
    int fase; // 1 = fase de grupos, 2 = mata-mata
};
#endif // ESTRUTURAS_H
