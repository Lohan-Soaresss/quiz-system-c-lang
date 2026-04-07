#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <windows.h>

#define max_perguntas 3
#define max_jogadores 3

//Declaração dos structs
typedef struct{
    char pergunta[50];
    char resposta;
}perguntas;
perguntas listaPerguntas[max_perguntas];
typedef struct{
    char nome[20];
    char respostasDoJogador[max_perguntas];
    int acertos;
    int jaJogou; //0 é false 1 é true
    int contRespostasFeitas;
}jogadores;
jogadores listaJogadores[max_jogadores];

//Declaração de funções
void printarPerguntas(int numeroPergunta){
    printf("%s\n(V/F): ",listaPerguntas[numeroPergunta].pergunta);
}
int verificarAcertos(char respostasDadas[max_perguntas], char gabarito[max_perguntas], int corretas){
    for(int i = 0; i<max_perguntas; i++){
        if(respostasDadas[i] == gabarito[i] || gabarito[i]-32 || gabarito[i]+32){
            corretas++;
        }
    }
    return corretas;
}
void bolhadasorte(int n) { //n = max_jogadores
    int suits;
    jogadores toptop;
    for (int i = 0; i < n - 1; i++) {
        int suits = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (listaJogadores[j].acertos < listaJogadores[j+1].acertos) {
                toptop = listaJogadores[j];
                listaJogadores[j] = listaJogadores[j+1];
                listaJogadores[j+1] = toptop;
                suits = 1;
            }
        }
        if (!suits) break;
    }
}

int main()
{
setbuf(stdin, NULL);
setlocale(LC_ALL,"portuguese");//Deixando em português

    //Declaração de variáveis
    int opcao, contadorParaMostrar = 1,contadorParaMostrarJogador = 1,contPerguntas = 0, contJogadores = 0, jogadorAtualjogando;
    int perguntaAtual = 0; //Usado pra mandar a pergunta pra função printarPerguntas()
    int todasRespostasForamFeitas = 0;  //0 false 1 true
    char mandarPerguntas[50], mandarJogadores[50], mandarResposta, printarJogadores[20], gabaritoDoJogador[max_perguntas];
    char mandarRespostasParaListaJogadores[max_perguntas] = {'f','f','f','f','f'};
    do{
        //Impressão do menu
        printf("\n---SISTEMA DE QUIZ V/F (PROJETO MENSAL 2)---\n");
        printf("1. Cadastrar perguntas(%d/%d).\n2. Cadastrar jogadores(%d/%d).\n3. Jogar.\n4. Ranking.\n0. Sair\nEscolha: ",contPerguntas,max_perguntas,contJogadores, max_jogadores);
        scanf(" %d",&opcao);

        switch(opcao){
            case 1:
                if(contPerguntas<max_perguntas){
                setbuf(stdin, NULL);
                printf("\nDigite a %d° pergunta: ",contadorParaMostrar);
                fgets(mandarPerguntas,50,stdin);
                mandarPerguntas[strcspn(mandarPerguntas, "\n")] = 0;
                strcpy(listaPerguntas[contPerguntas].pergunta,mandarPerguntas);
                printf("Qual a resposta correta? (V/F)\n");
                scanf(" %c",&mandarResposta);
                listaPerguntas[contPerguntas].resposta = mandarResposta;
                contPerguntas++;
                contadorParaMostrar++;
                }else{
                    printf("\n\n>>>Maximo de perguntas cadastradas<<<\n\n");
                }
            break;
            case 2:
                if(contJogadores<max_jogadores){
                    setbuf(stdin, NULL);
                    printf("Digite nome do %d° jogador: ",contadorParaMostrarJogador);
                    fgets(mandarJogadores,20,stdin);
                    mandarJogadores[strcspn(mandarJogadores, "\n")] = 0;
                    strcpy(listaJogadores[contJogadores].nome,mandarJogadores);
                    listaJogadores[contJogadores].jaJogou = 0;
                    contJogadores++;
                    contadorParaMostrarJogador++;
                }else{
                    printf("\n\n>>>Maximo de jogadores cadastrados<<<\n\n");
                }
            break;
            case 3:
                if(contJogadores== max_jogadores && contPerguntas == max_perguntas){
                        system("cls");
                        printf(">>>Respostas escondidas<<<\n");
                        printf("\nQuem vai jogar?\n\n");
                    for(int i = 0; i<max_jogadores; i++){
                            if(listaJogadores[i].jaJogou == 0){
                                printf("[%d]%s (NÃO JOGOU)\n",i,listaJogadores[i].nome);
                            }else{
                                printf("[%d]%s (JÁ JOGOU)\n",i,listaJogadores[i].nome);

                            }
                    }
                    printf("Digite o indice: ");
                    scanf(" %d",&jogadorAtualjogando);
                    if(listaJogadores[jogadorAtualjogando].jaJogou==0){
                        printf("\n---PERGUNTAS PARA %s---\n\n",listaJogadores[jogadorAtualjogando].nome);
                        //For pra printar as perguntas, ler as respostas, mandar pro struct do jogador e marcar que o jogador ja jogou
                        for(int i = 0; i<max_perguntas; i++){
                            printarPerguntas(i);
                            scanf(" %c",&mandarRespostasParaListaJogadores[i]);
                            gabaritoDoJogador[i] = mandarRespostasParaListaJogadores[i];
                            listaJogadores[jogadorAtualjogando].contRespostasFeitas++;;
                            listaJogadores[jogadorAtualjogando].respostasDoJogador[i] = mandarRespostasParaListaJogadores[i];
                            listaJogadores[jogadorAtualjogando].jaJogou = 1;
                        }
                        //For pra corrigir as respostas e dar nota ao jogador
                        for(int i =0; i<max_perguntas;i++){
                            if(gabaritoDoJogador[i]== listaPerguntas[i].resposta ||gabaritoDoJogador[i]== listaPerguntas[i].resposta-32 ||gabaritoDoJogador[i]== listaPerguntas[i].resposta+32){
                                listaJogadores[jogadorAtualjogando].acertos++;
                            }
                        }
                        system("cls");
                        printf(">>>Respostas escondidas<<<\n");


                    }else{
                        printf("\n\n>>>%s já jogou<<<\n\n",listaJogadores[jogadorAtualjogando].nome);
                    }
                }else{
                    printf("\n\n>>>Falta cadastros<<<\n\n");
                }

            break;
            case 4:
                for(int i =0; i<max_jogadores; i++){
                    if(listaJogadores[i].contRespostasFeitas!=0){
                        todasRespostasForamFeitas=1;
                    }
                }
                if(todasRespostasForamFeitas==1){
                    bolhadasorte(max_jogadores);
                    printf("\n---Ranking do QUIZ---\n\n");
                    for(int i =0;i<max_jogadores;i++){
                        printf("%d° Lugar: %s| Acertou %d\n",i+1,listaJogadores[i].nome,listaJogadores[i].acertos );
                    }
                }else{
                    printf("\n\n>>>PELO MENOS UM JOGADOR DEVE RESPONDER<<<\n\n");
                }

            break;
            case 0:
                printf("\n\nSaindo do quiz...\n\n");
                return 0;
            break;
            default:
                printf("\n\n>>>Escolha inválida<<<\n");
                printf("    Tente novamente\n");
        }

    }while(opcao!=0);
    return 0;
}
