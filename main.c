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

// Funcoes de fluxo de jogo
void BoasVindas();
void Menu();
void Configuracoes();
void ZerarRanking();
void Instrucoes();
void ExibirRanking();

// Funcoes de mensagens
void OpcaoInvalida();
void PressioneEnter();
void NaoImplementado();

int main()
{
   FILE entrada;
   FILE ranking;
   BoasVindas();
   PressioneEnter();
   Menu();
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

void Menu(){
   system(CLEAR);
   printf("*** MAGIC WORDS ***\n\n1 - Jogar\n2 - Configuracoes\n3 - Instrucoes\n4 - Ranking\n5 - Sair\n\nDigite a opcao desejada: ");
   int opcaoMenu;
   scanf("%d", &opcaoMenu);
   while (opcaoMenu > 5 || opcaoMenu < 1){
      OpcaoInvalida();
      scanf("%d", &opcaoMenu);
   } 
   while (getchar() != '\n');
   switch (opcaoMenu){
   case 1: break; // chama funcao jogar;
   case 2: Configuracoes(); break;
   case 3: Instrucoes(); break;
   case 4: ExibirRanking(); break;
   case 5: break;
   }
}

void OpcaoInvalida(){
   printf("Dados de entrada incorretos! Tecle <Enter> e informe novamente!");
   getchar();
}

void Configuracoes(){
   system(CLEAR);
   printf("*** CONFIGURACOES ***\n\n1 - Zerar Ranking\n2 - Modo Dificuldade (nao implementado)\n3 - Editor de Fases (nao implementado)\n4 - Voltar ao menu principal\n\nDigite a opcao desejada: ");
   int opcaoConfig;
   scanf("%d", &opcaoConfig);
   while (opcaoConfig > 4 || opcaoConfig < 1){
      OpcaoInvalida();
      scanf("%d", &opcaoConfig);
   }
   switch (opcaoConfig){
   case 1: ZerarRanking(); break; // chama funcao de Zerar Ranking;
   case 2: NaoImplementado(); break;
   case 3: NaoImplementado(); break;
   case 4: Menu(); break;
   }
}

void NaoImplementado(){
   printf("Ainda nao implementado... <tecle enter>");
   getchar(); // para o antigo enter
   getchar(); // para o novo enter
   Configuracoes();
}

void ZerarRanking(){
   system(CLEAR);
   printf("*** MAGIC WORDS ***\n\n\n\nConfirma reinicializar o ranking? (S/N) ");
   char confirmacao;
   scanf("%c", &confirmacao);
   while (getchar() != '\n'); // consume todos os caracteres que ainda estao no buffer
   if(confirmacao == 'S'){
      // Zerar Ranking
      Menu();
   } else if (confirmacao == 'N'){
      printf("voltando para o Menu Principal\n");
      PressioneEnter();
      Menu();
   }

   PressioneEnter();
   Menu();

}

void Instrucoes(){
   system(CLEAR);
   printf("Instrucoes sobre o MAGIC WORDS:\n\n");
   printf(""); // INSTRUCOES

   PressioneEnter();
   Menu();
}
void ExibirRanking(){
   system(CLEAR);
   printf("*** MAGIC WORDS ***\n\nRANKING:\n\n");

   // Printar Ranking

   PressioneEnter();
   Menu();
}