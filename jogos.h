#ifndef JOGOS_H
#define JOGOS_H
void jogo(struct campeonato *campeonato, struct equipe *time1, struct equipe *time2);
void defineJogos(struct campeonato *campeonato);
int faseDeGrupos(struct campeonato *campeonato);
int mataMata(struct campeonato *campeonato);
void mostrarJogos(struct campeonato *campeonato);
void buscarJogo(struct campeonato *campeonato);
void editarJogo(struct campeonato *campeonato);
void simularCampeonato(struct campeonato *campeonato);
#endif // JOGOS_H