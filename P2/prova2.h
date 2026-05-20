#ifndef PROVA2_H_INCLUDED
#define PROVA2_H_INCLUDED

#define MAX_CID 200

typedef struct tSolucao
{
    int vet_rota[MAX_CID];  // vetor para armazenar a sequencia de cidades da rota (1,...,num_cid)
    int vet_visitadas[MAX_CID];
    float fo;               // valor da FO (custo da solucao)
}Solucao;

// Dados de entrada
int num_cid;                       // numero de cidades (n�o inclui o deposito)
float mat_custo[MAX_CID][MAX_CID]; // matriz de custo entre as cidades (inclui o deposito)

//----------------------------------------------------------------------------------------------------------
// INSIRA SEU CODIGO AQUI

//Questao 1
void gerar_vizinho(Solucao &s);
//Questao 2
void heuristica_construtiva_aleatoria(Solucao &s);
//Questao 3
void heuristica_construtiva_gulosa(Solucao &s);
//Questao 4
void heuristica_construtiva_aleatoria_gulosa(Solucao &s);
//----------------------------------------------------------------------------------------------------------

void calcular_fo(Solucao& s);
void escrever_solucao(const Solucao& s, char* arq);
void testar_instancia(char* arq);
void ler_instancia(char* arq);

#endif
