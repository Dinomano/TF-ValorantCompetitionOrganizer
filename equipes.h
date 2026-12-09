#ifndef EQUIPES_H
#define EQUIPES_H
#include "estruturas.h"
int criarEquipe(struct campeonato *campeonato);
void organizarEquipes(struct campeonato * campeonato);
void mostrarEquipes(struct campeonato *campeonato);
int apagarEquipe(struct campeonato *campeonato);
void editarEquipe(struct campeonato *campeonato);
int verificaEquipe(struct campeonato *campeonato, char time[50]);
#endif // EQUIPES_H
