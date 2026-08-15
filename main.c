#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{

    //char linha[TAMANHO * TAMANHO] = {0};
    constexpr int TAMANHO = 3;

    int i, j, k;
    int casa = -1;
    int pontosX = 0;
    int pontosO = 0;
    int vitoria = 0;
    char repetir = 'p';
    //char coluna[TAMANHO * TAMANHO] = {0};
    do{
        repetir = 'p';
        char tabuleiro[TAMANHO][TAMANHO] = {'0'};
        char maquete[TAMANHO * TAMANHO] = {'1','2','3','4','5','6','7','8','9'};

        char vez = 0; //define qual é a rodada do jogador da vez
        vitoria = 0;

        for(int i = 0; i < TAMANHO * TAMANHO; i++)
        {
            //desenha tabuleiro
            system("clear");
            for(int k = 0; k < TAMANHO * TAMANHO; k++)
            {
                if(k % 3 == 0)
                    printf("\n\n");
                printf(" | %c | ", maquete[k]);

            }
            //verifica vitoria
            if(vitoria == 1)
            {
                printf("\n\nO jogador ' %c ' ganhou !!\n", vez);
                break;
            }
            vez = i % 2 == 0? 'x': 'o';

            printf("\n\n==> Vez do jogador %c: ", vez);
            scanf("%d", &casa);

            while(casa <= 0 || casa > TAMANHO * TAMANHO)
            {
                printf("\n== Casa inválida !!Informar uma casa válida no tabuleiro !! ==");
                printf("\n==> Vez do jogador %c: ", vez);
                scanf("%d", &casa);
            }
            while(maquete[casa - 1] == 'o' || maquete[casa - 1] == 'x')
            {
                printf("== Esta posicao do tabuleiro ja foi preenchida !! ==\n");
                printf("\n==> Vez do jogador %c: ", vez);
                scanf("%d", &casa);
            }
            maquete[casa - 1] = vez;

            int l = 0;
            for(int j = 0; j < TAMANHO; j++)
            {
                for(int k = 0; k < TAMANHO; k++)
                {
                    tabuleiro[j][k] = maquete[l];
                    l++;
                }
            }
            //analise das linhas e colunas
            for(int j=  0; j < TAMANHO; j++)
            {
                pontosO = 0;
                pontosX = 0;
                //checa condicao de vitoria pelas linhas
                for(int k = 0; k < TAMANHO; k++)
                {
                    if(tabuleiro[j][k] == 'x')
                        pontosX++;
                    else if(tabuleiro[j][k] == 'o')
                        pontosO++;
                }
                if(pontosX == 3 || pontosO == 3)
                {
                    vitoria = 1;
                    break;
                }
                //checa condicao de vitoria pelas colunas
                pontosO = 0;
                pontosX = 0;
                for(int k = 0; k < TAMANHO; k++)
                {
                    if(tabuleiro[k][j] == 'x')
                        pontosX++;
                    else if (tabuleiro[k][j] == 'o')
                        pontosO++;
                }
                if(pontosX == 3 || pontosO == 3)
                {
                    vitoria = 1;
                    break;
                }
            }
            //verifica vitoria pela diagonal principal
            pontosO = 0;
            pontosX = 0;
            for(int j = 0; j < TAMANHO; j++)
            {
                for(int k = 0; k < TAMANHO; k++)
                {
                    if(k != j)
                        continue;
                    if(tabuleiro[j][k] == 'x')
                        pontosX++;
                    if(tabuleiro[j][k] == 'o')
                        pontosO++;
                }
                if(pontosO == 3 || pontosX == 3)
                {
                    vitoria=  1;
                    break;
                }
            }
            //verifica vitoria pela diagonal secundaria
            pontosO = 0;
            pontosX = 0;
            for(int j = 0; j < TAMANHO; j++)
            {
                for(int k = 0; k < TAMANHO; k++)
                {
                    if(k+j != TAMANHO-1)
                        continue;
                    if(tabuleiro[j][k] == 'x')
                        pontosX++;
                    if(tabuleiro[j][k] == 'o')
                        pontosO++;
                }
                if(pontosO == 3 || pontosX == 3)
                {
                    vitoria= 1;
                    break;
                }
            }
        }

        while(repetir != 's' && repetir != 'S' && repetir != 'n' && repetir != 'N')
        {
            printf("\n\nDeseja jogar novamente?[s/n]: ");
            scanf(" %c", &repetir);

        }

    }while(repetir == 's' || repetir == 'S');
    return 0;
}
