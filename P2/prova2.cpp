#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <memory.h>

#include "prova2.h"

#define MAX(X, Y) ((X > Y) ? (X) : (Y))
#define MIN(X, Y) ((X < Y) ? (X) : (Y))

int main()
{
    Solucao s;
    char aux[50];
    strcpy(aux, "../inst1.txt");
    ler_instancia(aux);
    strcpy(aux, "");
    testar_instancia(aux);
    srand(time(NULL));

    //----------------------------------------------------------------------------------------------------------
    // UTILIZE ESSA AREA PARA TESTE

    s.vet_rota[0] = 1;
    s.vet_rota[1] = 2;
    s.vet_rota[2] = 3;
    s.vet_rota[3] = 4;
    s.vet_rota[4] = 5;

    printf("\nTestando solucao inicial: \n");
    calcular_fo(s);
    escrever_solucao(s, aux);

    printf("\nQuestao 1: Gerar vizinho\n");
    gerar_vizinho(s);
    calcular_fo(s);
    escrever_solucao(s, aux);

    printf("\nQuestao 2: Heuristica construtiva aleatoria\n");
    heuristica_construtiva_aleatoria(s);
    calcular_fo(s);
    escrever_solucao(s, aux);

    printf("\nQuestao 3: Heuristica construtiva gulosa");
    heuristica_construtiva_gulosa(s);
    calcular_fo(s);
    escrever_solucao(s, aux);

    //----------------------------------------------------------------------------------------------------------
    return 0;
}

//----------------------------------------------------------------------------------------------------------
// INSIRA SEU CODIGO AQUI

// Questao 1
void gerar_vizinho(Solucao &s)
{
    int x = 0;
    int y = 0;
    int aux = 0;

    while (x == y)
    {
        x = rand() % num_cid;
        y = rand() % num_cid;
    }

    aux = s.vet_rota[x];
    s.vet_rota[x] = s.vet_rota[y];
    s.vet_rota[y] = aux;
}

// Questao 2
void heuristica_construtiva_aleatoria(Solucao &s)
{
    memset(s.vet_rota, -1, sizeof(s.vet_rota));
    memset(s.vet_visitadas, 0, sizeof(s.vet_visitadas));

    int candidato = 0;

    for (int i = 0; i < num_cid; i++)
    {
        do
        {
            candidato = rand() % num_cid;
        } while (s.vet_visitadas[candidato] > 0);

        s.vet_visitadas[candidato]++;
        s.vet_rota[i] = candidato + 1;
    }
}
// Questao 3
void heuristica_construtiva_gulosa(Solucao &s)
{
    memset(s.vet_rota, -1, sizeof(s.vet_rota));
    memset(s.vet_visitadas, 0, sizeof(s.vet_visitadas));

    int candidato = 0;
    int pos = 0;
    
    
    for (int i = 0; i < num_cid; i++)
    {
    float menor = 999;
        for (int j = 1; j <= num_cid; j++)
        {
            if(s.vet_visitadas[j-1] > 0)
                continue;
            
            if(mat_custo[candidato][j] < menor)
            {
                menor = mat_custo[candidato][j];
                pos = j;
            }
        }
        candidato = pos;
        s.vet_visitadas[candidato-1]++;
        s.vet_rota[i] = candidato;
    }
}
// Questao 4
//void heuristica_construtiva_aleatoria_gulosa(Solucao &s){}

//----------------------------------------------------------------------------------------------------------

void calcular_fo(Solucao &s)
{
    s.fo = 0;
    s.fo = mat_custo[0][s.vet_rota[0]];
    for (int i = 0; i < num_cid - 1; i++)
        s.fo += mat_custo[s.vet_rota[i]][s.vet_rota[i + 1]];
    s.fo += mat_custo[s.vet_rota[num_cid - 1]][0];
}

void escrever_solucao(const Solucao &s, char *arq)
{
    FILE *f;
    if (strcmp(arq, "") == 0)
        f = stdout;
    else
        f = fopen(arq, "w");
    fprintf(f, "\n\nFO: %.2f\n", s.fo);
    fprintf(f, "0 --> ");
    for (int i = 0; i < num_cid; i++)
        fprintf(f, "%d --> ", s.vet_rota[i]);
    fprintf(f, "0\n\n");
    if (strcmp(arq, "") != 0)
        fclose(f);
}

void testar_instancia(char *arq)
{
    FILE *f;
    if (strcmp(arq, "") == 0)
        f = stdout;
    else
        f = fopen(arq, "w");
    fprintf(f, "%d\n", num_cid);
    for (int i = 0; i <= num_cid; i++)
    {
        for (int j = 0; j <= num_cid; j++)
            fprintf(f, "%.2f ", mat_custo[i][j]);
        fprintf(f, "\n");
    }
    if (strcmp(arq, "") != 0)
        fclose(f);
}

void ler_instancia(char *arq)
{
    FILE *f = fopen(arq, "r");
    fscanf(f, "%d", &num_cid);
    for (int i = 0; i <= num_cid; i++)
        for (int j = 0; j <= num_cid; j++)
            fscanf(f, "%f", &mat_custo[i][j]);
    fclose(f);
}
