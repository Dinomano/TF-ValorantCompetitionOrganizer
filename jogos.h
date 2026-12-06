#ifndef JOGOS_H
#define JOGOS_H
void jogo(struct campeonato *campeonato, struct equipe time1, struct equipe time2);
void defineJogos(struct campeonato *campeonato);
int faseDeGrupos(struct campeonato *campeonato);
void simularCampeonato(struct campeonato *campeonato);
#endif // JOGOS_H