#include <stdio.h>
#include "metrsuxal3000 menu.h"
#include "arquivos.h"
void menu(){
    int esc;

     printf("digite 1 para criar um save; digite para abrir um save");
        scanf("%d",& esc);

        if(esc==1){
            criar();
        }

        if(esc==2){
           ler();

        }
do{
    printf("digite 1 para abrir o menu de edição de save; digite 2 para cadastrar um time; digite 3 para cadastrar uma partida");
    scanf("%d",& esc);

   switch(esc){
case 1:
    do{

        switch(esc){
            printf("digite 1 para listagem dos registros;\n digite 2 para busca de informações;\n digite 3 para alteração de registros;\n digite 4 para exclusão de registros;\n digite 5 para mostrar o rank;\n digite 9 para fechar o menu de edição de saves\n");

    case 1:
        listagem_registros();
        break;
    case 2:
        busca_informacoes();
        break;
    case 3:
        alteracao_registros();
        break;
    case 4:
        excluir_registro();
        break;
    case 5:
        rank();
        break;
        }

    }while(esc=!9);
case 2:
    cadastro_time();
    break;
case 3:
    cadastro_partida();
    break;
   }
}while(esc=!9);


}

