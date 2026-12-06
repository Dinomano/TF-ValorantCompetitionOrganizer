// Valorant Competition Organizer
// Created by:
// - Dinomano
// - Gneves140516
#include <stdio.h>
#include <stdlib.h>
#include "arquivos.h"
#include "equipes.h"
#include "jogos.h"
#include "chaves.h"

int main()
{
    struct campeonato *campeonato = ler();
    mostrarEquipes(campeonato);
    free(campeonato);
    scanf(" %*c");
    return 0;
}
