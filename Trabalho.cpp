#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fstream>
#include <string>
#include <iostream>

#define TAMANHO_TABELA 1009

using namespace std;

typedef struct Node {
    char ip[16];
    int frequencia;
    struct Node *proximo;
} Node;

Node *tabela[TAMANHO_TABELA] = {NULL}; // inicializada explicitamente

unsigned int funcao_hash(const char *ip) {
    unsigned int hash = 0;
    // Usa caracteres ASCII do IP
    for (int i = 0; ip[i] != '\0'; i++) {
        hash += ip[i];
    }
    return hash % TAMANHO_TABELA;
}

void inserir(const char *ip) {
    unsigned int indice = funcao_hash(ip);
    Node *atual = tabela[indice];

    while (atual != NULL) {
        if (strcmp(atual->ip, ip) == 0) {
            atual->frequencia++;
            return;
        }
        atual = atual->proximo;
    }

    // Aloca memória para novo nó
    Node *novo = (Node *)malloc(sizeof(Node));
    if (novo == NULL) {
        printf("Erro: Falha na alocacao de memoria.\n");
        exit(1);
    }

    // Copia o IP com segurança (evita buffer overflow)
    strncpy(novo->ip, ip, sizeof(novo->ip) - 1);
    novo->ip[sizeof(novo->ip) - 1] = '\0';

    novo->frequencia = 1;
    novo->proximo = tabela[indice];

    // Tabela tem novo nó como referência
    tabela[indice] = novo;
}

void imprimir() {
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        Node *atual = tabela[i];
        while (atual != NULL) {
            cout << atual->ip << " -> " << atual->frequencia << endl;
            atual = atual->proximo;
        }
    }
}

void liberar_memoria() {
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        Node *atual = tabela[i];
        while (atual != NULL) {
            Node *proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
        tabela[i] = NULL;
    }
}

// Remove '\r' e '\n' residuais no final da linha (arquivos gerados no Windows)
void limpar_linha(string &linha) {
    while (!linha.empty() && (linha.back() == '\r' || linha.back() == '\n')) {
        linha.pop_back();
    }
}
// 3-a) Contar IP's da tabela hash
int contar_ips(){
	int contador = 0;
	for (int i = 0; i < TAMANHO_TABELA; i++) {
		Node *atual = tabela[i];
		while(atual != NULL){
			contador++;
			atual = atual->proximo;
		}
	}
	return contador;
}
float calcular_fator_carga(){
	int num = contar_ips();
	return num/TAMANHO_TABELA;
}

int maior_lista(){
	int maior = 0;
	for(int i = 0; i < TAMANHO_TABELA; i++){
		int tamanho_atual = 0;
		Node* atual = tabela[i];
		while(atual != NULL){
			tamanho_atual++;
			atual = atual->proximo;
		}
		if(tamanho_atual > maior){
			maior = tamanho_atual;
		}
	}
	return maior;	
}
int posicoes_vazias(){
	int posicoes = 0;
	for(int i = 0; i < TAMANHO_TABELA; i++){
		if(tabela[i]== NULL){
			posicoes++;
		}
	}
	return posicoes;
}
void imprimir_estatisticas(){
	cout << "=====Imprimindo Estatisticas=======" << endl;
	cout << "Numero de IPs unicos: " << contar_ips() << endl;
	cout << "Fator de carga: " << calcular_fator_carga() << endl;
	cout << "Tamanho da maior lista(pior colisao) " << maior_lista() << endl;
	cout << "Posicoes vazias : " << posicoes_vazias() << endl;
	cout << "Tempo de execucao: " <<
}


int main() {
    // Use caminho relativo: coloque o .txt na mesma pasta do executável
    ifstream arquivo("dados_ips.txt");

    if (!arquivo.is_open()) {
        cout << "erro ao abrir arquivo" << endl;
        return 1;
    }

    string linha;

    while (getline(arquivo, linha)) {
        limpar_linha(linha);
        if (linha.empty()) {
            continue;
        }
        inserir(linha.c_str());
    }
	
	
    arquivo.close();
    
	imprimir_estatisticas();

    //imprimir();
    liberar_memoria();

    return 0;
}