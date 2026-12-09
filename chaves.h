#ifndef CHAVES_H
#define CHAVES_H
int verificaChaveamento(struct campeonato *campeonato, char time[50]);
void chaveamentoAleatorio(struct campeonato *campeonato);
void chaveamentoManual(struct campeonato *campeonato);
void mostrarChaves(struct campeonato *campeonato);
#endif // CHAVES_H