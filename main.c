// MAGIC WORDS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
   #define CLEAR "cls"
#else
   #define CLEAR "clear"
#endif

#define TRUE 1
#define FALSE 0
#define PONTUACAOTAB "\t\t\t\t\t\t"
#define MAXJOGADORES 50


// VARIAVEIS GLOBAIS
typedef struct {
   char nomePlayer[51];
   int pontuacao;
} dadosJogador;
dadosJogador jogador = {0};

int zerou = 0;
FILE* entrada;
FILE* ranking;

// Variaveis de fase
int linhaGrid;
int colunaGrid;
int numFase;
char temaFase[51];
char grid[20][21];
char palavras[11][21]; // quantiedade maxima de palavras e qntd maxima de letras por palavra
int numPalavras;
int palavrasEncontradas;
int palavraAcertada;
//-----#------//

// FUNCOES DE FLUXO DE JOGO
void BoasVindas();
void Menu();
void Configuracoes();
void ZerarRanking();
void Instrucoes();
void ExibirRanking();
void GameLoop();
void CarregarFase();
void ExibirFase();
void FinalizouFase();
// retorna 1 se a resposta for correta, retorna 2 se os dados estao corretos mas a resposta esta errada, e retorna 0 se os dados estiverem incorretos
int Verificacao(); 
void AcertouAtualizar();
int VerificarPalavra(char* palavraGridV, char* resPalavraV); // retorna 1 se a resposta for correta, 2 se for errada
void GravarRankingAtual();
void Zerou();
void OrdenarRanking();
//-----#------//

// FUNCOES DE MENSAGENS REPETIDAS
void OpcaoInvalida();
void PressioneEnter();
void NaoImplementado();
//-----#------//

int main()
{
   entrada = fopen("entrada.txt", "r");
   ranking = fopen("ranking.bin", "a+b");
   BoasVindas();
   PressioneEnter();
   Menu();

   fclose(entrada);
   fclose(ranking);
   return 0;
}

void GameLoop(){
   system(CLEAR);
   CarregarFase();
   ExibirFase();

   while(1) // true
   {
      if(palavrasEncontradas == numPalavras){

         if(zerou){
            Zerou();
            break;
         }
         FinalizouFase();
         
      }
      
      int check = 0;
      while(check != 1){
      check = Verificacao();
         if(check == 1){ // Caso esteja certo
            printf("Palavra encontrada!!! \n");
            while (getchar() != '\n');
            PressioneEnter();
            AcertouAtualizar();
         }
         else if (!check){ // Caso os dados estejam errados (retorna 0)
            while (getchar() != '\n');
            OpcaoInvalida();  
            
         }
         else{ // caso os dados estejam certos mas ainda sim errou
            while (getchar() != '\n');
            printf("Erro!!! Tecle <enter> e tente novamente!\n");
            getchar();
         }
      }
   }
   Menu();
}

void CarregarFase(){
   palavrasEncontradas = 0;
   zerou = 0;

   fscanf(entrada, "%d", &numFase);
   fscanf(entrada, "%d", &linhaGrid);
   fscanf(entrada, "%d", &colunaGrid);
   fgetc(entrada); // consome o \n após a última leitura

   fgets(temaFase, 50, entrada);

   char numerosColuna[11];
   fgets(numerosColuna, 11, entrada);

   // preenchendo matriz da grid
   for(int i = 0; i < linhaGrid; i++){ // linha
      fgets(grid[i], colunaGrid + 1, entrada); // le a linha inteira do arquivo e coloca na linha da grid, e adiciona um /0 no fim
      fgetc(entrada); // Consome o \n
   }

   fscanf(entrada, "%d", &numPalavras);
   fgetc(entrada);

   for(int i = 0; i < numPalavras; i++){
      fgets(palavras[i], 21, entrada);
      palavras[i][strcspn(palavras[i], " \n")] = '\0'; // adiciona um \0 no final da palavra, pois o fgets le o \n, coisa que pode gerar erro ao comparar a string futuramente
   }

   char fim;
   fscanf(entrada, " %c", &fim);
   if(fim == 'U'){
      zerou = 1;
   }
}

void ExibirFase(){
   system(CLEAR);
   printf("*** MAGIC WORDS ***\n");
   printf(PONTUACAOTAB " pontuacao: %d\n", jogador.pontuacao);
   printf("+++ NIVEL %d +++\n\n%s\n", numFase, temaFase);
   for(int i = 0; i < numPalavras; i++){
      printf("%s   ", palavras[i]);
   }

   // Printando indice da coluna
   printf("\n\n  ");
   for(int i = 1; i <= colunaGrid; i++){
      printf(" %d", i);
   }
   printf("\n  ");
   for (int i = 1; i <= colunaGrid; i++){
      printf(" |");
   }
   printf("\n");

   for(int i = 0; i < linhaGrid; i++){
      printf("%d--", i + 1); // indice das linhas
      for (int j = 0; j < colunaGrid; j++){
         printf("%c ", grid[i][j]);
      }
      printf("\n");
   }
   printf("\n\n");
}

int Verificacao(){
   printf("Informe a palavra, linha e coluna de inicio, orientacao (H/V/D) e direcao (N/I): \n");
   int resColuna, resLinha;
   char resPalavra[21], direcao, orientacao;

   scanf("%s %d %d %c %c", resPalavra, &resLinha, &resColuna, &orientacao, &direcao);
   if(direcao != 'N' && direcao != 'I'){
      return 0;
   }

   int tamanhoPalavra = strlen(resPalavra);
   char palavraGrid[21]; // palavra da grid que irei comparar com a resposta

   // se o inicio da resposta nao estiver nos limites da grid, os dados inseridos estao incorretos!
   if(resLinha < 1 || resLinha > linhaGrid || resColuna < 1 || resColuna > colunaGrid){
      return 0;
   }

   if(orientacao == 'H'){
      if(direcao == 'N'){ // horizontal e leitura normal
         if((resColuna - 1) + tamanhoPalavra > colunaGrid) // se a resposta da palavra sair dos limites da grid na coluna pela direita
            return 0;

         for(int i = resColuna - 1; i <  (resColuna - 1) + (tamanhoPalavra); i++){
            palavraGrid[i - (resColuna - 1)] = grid[resLinha - 1][i];
         }
      } else if (direcao == 'I'){ // horizontal e leitura invertida
         if(resColuna - tamanhoPalavra + 1 < 1) // se a resposta da palavra sair dos limites da grid na coluna pela esquerda
            return 0;

         int j = 0; // outro contador para palavraGrid ir atribuindo a palavra da grid sendo os indices do for negativos
         for(int i = resColuna - 1; i > (resColuna - 1) - (tamanhoPalavra); i--){
            palavraGrid[j] = grid[resLinha - 1][i];
            j++;
         }
      }
   } else if(orientacao == 'V'){
      if(direcao == 'N'){ // Vertical e leitura normal
         if((resLinha - 1) + tamanhoPalavra > linhaGrid)  // se a resposta da palavra sair dos limites da grid na linha por baixo
            return 0;

         for(int i = resLinha - 1; i < (resLinha - 1) + (tamanhoPalavra); i++){
            palavraGrid[i - (resLinha - 1)] = grid[i][resColuna - 1];
         }
      } else if (direcao == 'I'){ // Vertical e leitura invertida
         if(resLinha - tamanhoPalavra + 1 < 1)  // se a resposta da palavra sair dos limites da grid na linha por cima
            return 0;


         int j = 0; // outro contador para palavraGrid ir atribuindo a palavra da grid sendo os indices do for negativos

         for(int i = resLinha - 1; i > (resLinha - 1) - (tamanhoPalavra); i--){
            palavraGrid[j] = grid[i][resColuna - 1];
            j++;
         }

      }
   } else if(orientacao == 'D'){
      int cabe = 0;
      if(direcao == 'N'){ //  diagonal e leitura normal
         if((resColuna - 1) + tamanhoPalavra > colunaGrid) // se a resposta da palavra sair dos limites da grid na coluna pela direita
            return 0;

         if(!(resLinha + tamanhoPalavra - 1 > linhaGrid)){ // se cabe na grid e nao ultrapassa para baixo
            for(int i = 0; i < tamanhoPalavra; i++){ // Verifica diagonal para baixo e direita
               palavraGrid[i] = grid[resLinha - 1 + i][resColuna - 1 + i];
            }
            if(VerificarPalavra(palavraGrid, resPalavra) == 1) // se for a palavra, retorna 1 de acerto e nao faz a verificação seguinte
               return 1;
            cabe = 2;
         }

         if(!(resLinha - tamanhoPalavra + 1 < 1)){// se cabe na grid e nao ultrapassa para cima
            for(int i = 0; i < tamanhoPalavra; i++){ // Verifica diagonal para cima e direita
               palavraGrid[i] = grid[resLinha - 1 - i][resColuna - 1 + i];
            }
            if(VerificarPalavra(palavraGrid, resPalavra) == 1) // se for a palavra, retorna 1 de acerto e nao faz a verificação seguinte
               return 1;
            cabe = 2;
         }

         return cabe; // retorna dados invalidos se nao coube (0), ou retorna erro de resposta mas coube (2)

      }else if (direcao == 'I'){ // diagonal e leitura invertida
         if(resColuna - tamanhoPalavra + 1 < 1) // se a resposta da palavra sair dos limites da grid na coluna pela esquerda
            return 0;

         if(!(resLinha + tamanhoPalavra - 1 > linhaGrid)){ // se cabe na grid e nao ultrapassa para baixo            
            for(int i = 0; i < tamanhoPalavra; i++){ // Verifica diagonal para baixo e Esquerda
               palavraGrid[i] = grid[resLinha - 1 + i][resColuna - 1 - i];
            }
            if(VerificarPalavra(palavraGrid, resPalavra) == 1) // se for a palavra, retorna 1 de acerto e nao faz a verificação seguinte
               return 1; 
            cabe = 2;
         }

         if(!(resLinha - tamanhoPalavra + 1 < 1)){// se cabe na grid e nao ultrapassa para cima
            for(int i = 0; i < tamanhoPalavra; i++){ // Verifica diagonal para cima e Esquerda
               palavraGrid[i] = grid[resLinha - 1 - i][resColuna - 1 - i];
            }
            if(VerificarPalavra(palavraGrid, resPalavra) == 1) // se for a palavra, retorna 1 de acerto e nao faz a verificação seguinte
               return 1;
            cabe = 2;
         }
         return cabe; // retorna dados invalidos se nao coube (0), ou retorna erro de resposta mas coube (2)
      }
   } else{ // se nao for nenhuma das orientacoes
      return 0;
   }

   return VerificarPalavra(palavraGrid, resPalavra);
}

int VerificarPalavra(char* palavraGridV, char* resPalavraV){ // V de verificar
   palavraGridV[strlen(resPalavraV)] = '\0'; // colocando \0 no fim da string para nao apresentar lixo

   if(strcmp(resPalavraV, palavraGridV) == 0){
      for(int i = 0; i < numPalavras; i++){
         if(strcmp(resPalavraV, palavras[i]) == 0){ // verificando se é uma das palavras para nao repetir palavras infinitamente
            palavraAcertada = i;
            return 1;
         }
      }
   }
   return 2;
}

void BoasVindas(){
   printf("\n\n\nBoas Vindas ao Jogo MAGIC WORDS!!!\n\n\n\n");
   printf("Informe seu nickname: ");
   scanf("%50[^\n]", jogador.nomePlayer);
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
      case 1: GameLoop(); break;
      case 2: Configuracoes(); break;
      case 3: Instrucoes(); break;
      case 4: ExibirRanking(); break;
      case 5: 
         fclose(entrada); 
         fclose(ranking);
         exit(0); 
         break;
   }

}

void OpcaoInvalida(){
   while (getchar() != '\n');
   printf("Dados de entrada incorretos! Tecle <Enter> e informe novamente!\n");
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



void Instrucoes(){
   system(CLEAR);
   printf("Instrucoes sobre o MAGIC WORDS:\n\n");

   printf("OBJETIVO DO JOGO:\nEncontre todas as palavras indicadas na lista,\nlocalizando-as dentro da grade de letras.\n\n");// INSTRUCOES

   printf("COMO JOGAR:\n");
   printf("Para encontrar uma palavra, informe:\n");
   printf("1. A palavra que deseja encontrar;\n");
   printf("2. A linha onde ela comeca;\n");
   printf("3. A coluna onde ela comeca;\n");
   printf("4. A orientacao da palavra;\n");
   printf("5. A direcao da leitura.\n\n");

   printf("ORIENTACOES:\n");
   printf("H - Horizontal\n");
   printf("V - Vertical\n");
   printf("D - Diagonal\n\n");

   printf("DIRECOES:\n");
   printf("N - Leitura normal;\n");
   printf("I - Leitura invertida.\n\n");

   printf("IMPORTANTE:\n");
   printf("A posicao informada deve corresponder a primeira\n");
   printf("letra da palavra na direcao escolhida.\n");
   printf("As palavras podem estar na horizontal, vertical\n");
   printf("ou diagonal, tanto no sentido normal quanto\n");
   printf("no invertido.\n\n");

   printf("PONTUACAO:\n");
   printf("Cada palavra encontrada vale 15 pontos.\n");
   printf("Ao finalizar uma fase, voce recebe 100 pontos.\n\n");

   printf("Boa sorte e divirta-se!\n\n");

   PressioneEnter();
   Menu();
}


void AcertouAtualizar(){
   jogador.pontuacao += 15;
   palavrasEncontradas++;

   // Apagando palavra ja acertada da lista de palavras e substituindo por '----'...
   for(int j = 0; j < strlen(palavras[palavraAcertada]); j++){
      palavras[palavraAcertada][j] = '-'; 
   }
   palavras[palavraAcertada][strlen(palavras[palavraAcertada])] = '\0';

   ExibirFase();
}

void FinalizouFase(){
   system(CLEAR);
   jogador.pontuacao += 100;

   printf("*** MAGIC WORDS ***\n" PONTUACAOTAB "\n\n\n");
   printf("************************************************************\n");
   printf("**           MUITO BEM, VOCE FINALIZOU A FASE!            **\n");
   printf("**                                                        **\n");
   printf("**          Continuar para a proxima fase?(S/N)           **\n");
   printf("************************************************************\n");
   char opcaoSelecionada;
   scanf(" %c", &opcaoSelecionada);
   if(opcaoSelecionada == 'S'){
      CarregarFase();
      ExibirFase();
   }else{
      GravarRankingAtual();
      Menu();
   }

}

void Zerou(){
   system(CLEAR);
   jogador.pontuacao += 100;
   GravarRankingAtual();

   printf("*** MAGIC WORDS ***\n" PONTUACAOTAB "\n\n\n");
   printf("************************************************************\n");
   printf("**           PARABENS!!! VOCE VENCEU!!!                   **\n");
   printf("**                                                        **\n");
   printf("**        Tecle <enter> para voltar ao Menu               **\n");
   printf("************************************************************\n");

   jogador.pontuacao = 0; // zera pontuacao para nova partida
   rewind(entrada); // volta para o comeco do arquivo para uma nova partida

   PressioneEnter();
}

void ZerarRanking(){
   system(CLEAR);
   printf("*** MAGIC WORDS ***\n\n\n\nConfirma reinicializar o ranking? (S/N) ");
   char confirmacao;
   scanf(" %c", &confirmacao);
   while (getchar() != '\n'); // consume todos os caracteres que ainda estao no buffer
   if(confirmacao == 'S'){
      fclose(ranking);
      ranking = fopen("ranking.bin", "w+b");
      printf("\n*** RANKING ZERADO ***\n\nvoltando para o Menu Principal\n");
   } else if (confirmacao == 'N'){
      printf("\nvoltando para o Menu Principal\n");
   }

   PressioneEnter();
   Menu();

}

void GravarRankingAtual(){
   fseek(ranking, 0, SEEK_END); // va para o final do arquivo

   fwrite(&jogador, sizeof(dadosJogador), 1, ranking); // grava os dados do jogador no ranking
}


void ExibirRanking(){
   system(CLEAR);
   printf("*** MAGIC WORDS ***\n\nRANKING:\n\n");

   OrdenarRanking(); // ordenando ranking para printa-lo depois

   if(ranking == NULL){
      printf("Erro ao acessar ranking!\n");
      PressioneEnter();
      Menu();
   }

   dadosJogador jogadorComp; // variavel para comparacao
   
   rewind(ranking);

   while(fread(&jogadorComp, sizeof(dadosJogador), 1, ranking) == 1){ // retorna 1 se ainda tiver dados
      printf("%s %d\n",jogadorComp.nomePlayer, jogadorComp.pontuacao); // printa o ranking
   }

   PressioneEnter();
   Menu();
}

void OrdenarRanking(){
   dadosJogador jogadoresRank[MAXJOGADORES];
   rewind(ranking);

   int g = 0;
   while(g < MAXJOGADORES && fread(&jogadoresRank[g], sizeof(dadosJogador), 1, ranking) != 0){g++;} // lendo a quantiedade de jogadores


   // bubbleSort
   int ok = 0;
   for(int j = 0; j < g && ok == 0; j++){
      ok = 1;
      for(int i = 0; i < g-j-1; i++){
         if(jogadoresRank[i].pontuacao < jogadoresRank[i+1].pontuacao){
            ok = 0;
            dadosJogador aux = jogadoresRank[i];
            jogadoresRank[i] = jogadoresRank[i+1];
            jogadoresRank[i+1] = aux;
         }
      }
   }

   rewind(ranking);
   // preenchendo ranking novamente

   fclose(ranking);

   ranking = fopen("ranking.bin", "w+b"); // recriando arquivo de ranking vazio
   for(int i = 0; i < g; i++){
      fwrite(&jogadoresRank[i], sizeof(dadosJogador), 1, ranking);
   }
   
   rewind(ranking);
}