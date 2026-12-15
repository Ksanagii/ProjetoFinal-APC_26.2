// MAGIC WORDS


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
   #define CLEAR "cls"
#else
   #define CLEAR "clear"
#endif

char nomePlayer[51];

void BoasVindas();
void PressioneEnter();
int MostrarMenu();

int main()
{
   BoasVindas();
   PressioneEnter();

   switch (MostrarMenu()){
   case 1: break; // chama funcao jogar;
   case 2: break; // chama funcao configuracoes;
   case 3: break; // chama funcao Instrucoes;
   case 4: break; // chama funcao Ranking;
   case 5: break; // chama funcao Sair;
   default:
      // chama opcao invalida.
      break;
   }
   return 0;
}

void BoasVindas(){
   printf("\n\n\nBoas Vindas ao Jogo MAGIC WORDS!!!\n\n\n\n");
   printf("Informe seu nickname: ");
   scanf("%[^\n]s", &nomePlayer);
   getchar();
}

void PressioneEnter(){
   printf("Pressione Enter para continuar...");
   getchar();
   system(CLEAR);
}

int MostrarMenu(){
   printf("*** JOGO MAGIC WORDS ***\n\n1 - Jogar\n2 - Configuracoes\n3 - Instrucoes\n4 - Ranking\n5 - Sair\n\nDigite a opcao desejada: ");
   int opcaoMenu;
   scanf("%d", &opcaoMenu);
   return opcaoMenu;
}

