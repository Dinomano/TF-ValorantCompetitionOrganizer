#include <stdio.h>
#include "menu.h"
#include "estruturas.h"
#include "arquivos.h"
#include "jogos.h"
#include "equipes.h"
#include "chaves.h"
#include "buscador.h"

void menu(){
    int esc;
    int escValid;
    struct campeonato *campeonato;
    do{
        printf("digite 1 para criar um save; digite 2 para abrir um save\n");
        scanf("%d",& esc);

        if(esc==1){
            do{
                campeonato = criar();
                if(campeonato == NULL){
                    printf("Erro ao criar arquivo, deseja tentar novamente?\n1 - sim\n 2 - nao\n");
                    scanf("%d", &esc);
                    if(esc != 1 && esc != 0){
                        printf("Opcao invalida!");
                    }
                    if(esc == 2){
                        return;
                    }
                }
            }while(campeonato == NULL && esc == 1);
        }

        if(esc==2){
            do{
                campeonato = ler();
            }while (campeonato == NULL);            
        }
    }while(esc != 1 && esc != 2);
    do{
        printf("\n\ndigite 0 para salvar e sair;\ndigite 1 para abrir o menu de edicao de jogos;\ndigite 2 para abrir o menu de edicao de times;\ndigite 3 para editar chaveamento;\ndigite 4 para simular jogos\ndigite 5 para mostrar tabela;\n");
        scanf("%d",& esc);
        switch(esc){
            case 1:
                do{
                    escValid = 1;
                    printf("1 - listar jogos;\n2 - buscar jogo;\n3 - editar resultado de um jogo;\n0 - cancelar\n");
                    scanf("%d", &esc);
                    switch(esc){
                        case 1:
                            mostrarJogos(campeonato);
                            break;
                        case 2:
                            buscarJogo(campeonato);
                            break;
                        case 3:
                            editarJogo(campeonato);
                            break;
                        case 0:
                            esc = -1; //para não interferir no do while
                            break;
                        default:
                            printf("Erro, escolha invalida\n");
                            escValid = 0;
                    }
                }while(escValid == 0);
                break;
            case 2:
                do{
                    escValid = 1;
                    printf("1 - adicionar time;\n2 - listar times;\n3 - buscar time;\n4 - editar informacoes de um time;\n5 - excluir time;\n0 - cancelar\n");
                    scanf("%d", &esc);
                    switch(esc){
                        case 1:
                            criarEquipe(campeonato);
                            break;
                        case 2:
                            mostrarEquipes(campeonato);
                            break;
                        case 3:
                            buscador(campeonato);
                            break;
                        case 4:
                            editarEquipe(campeonato);
                            break;
                        case 5:
                            apagarEquipe(campeonato);
                            break;
                        case 0:
                            esc = -1; //para não interferir no do while
                            break;
                        default:
                            printf("Erro, escolha invalida\n");
                            escValid = 0;
                    }
                }while(escValid == 0);
                break;
            case 3:
                do{
                    escValid = 1;
                    printf("1 - criar chaveamento manualmente;\n2 - criar chaveamento automaticamente;\n3 - mostrar chaveamento;\n0 - cancelar\n");
                    scanf("%d", &esc);
                    switch(esc){
                        case 1:
                            chaveamentoManual(campeonato);
                            break;
                        case 2:
                            chaveamentoAleatorio(campeonato);
                            break;
                        case 3:
                            mostrarChaves(campeonato);
                            break;
                        case 0:
                            esc = -1; //para não interferir no do while
                            break;
                        default:
                            printf("Erro, escolha invalida\n");
                            escValid = 0;
                    }
                }while(escValid == 0);
                break;
            case 4:
                simularCampeonato(campeonato);
                break;
            case 5:
                mostrarEquipes(campeonato);
                break;
            case 0:
                printf("Encerrando sistema...\n");
                if(salvar(campeonato)){
                    esc = -1;
                }
                break;
            default:
                printf("Erro! Opcao invalida\n");
        }
    }while(esc != 0);
    printf("Sistema finalizado e salvo com sucesso!");
}