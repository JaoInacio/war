#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da estrutura Territorio
typedef struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Variáveis globais para as missões
char* missoes[] = {
    "Conquistar 3 territorios seguidos",
    "Eliminar todas as tropas da cor vermelha",
    "Conquistar todos os territorios de um continente",
    "Manter 10 tropas em 3 territorios diferentes",
    "Destruir completamente um exercito inimigo"
};
int totalMissoes = 5;

// Protótipos das funções
Territorio* cadastrarTerritorios(int quantidade);
void exibirTerritorios(Territorio* territorios, int quantidade);
void atacar(Territorio* atacante, Territorio* defensor);
void liberarMemoria(Territorio* mapa);
int validarAtaque(Territorio* atacante, Territorio* defensor);
void atribuirMissao(char** destinoMissao, char* missoes[], int totalMissoes);
void exibirMissao(char* missao);
int verificarMissao(char* missao, Territorio* mapa, int tamanho);

int main() {
    srand(time(NULL));
    
    int quantidade;
    printf("=== SISTEMA DE GUERRA - WAR ESTRUTURADO ===\n");
    printf("Quantos territorios deseja cadastrar? ");
    fflush(stdout); // ⬅️ ADICIONE ESTA LINHA
    scanf("%d", &quantidade);
    
    if(quantidade <= 0) {
        printf("Erro: Quantidade deve ser maior que zero!\n");
        return 1;
    }
    
    Territorio* territorios = cadastrarTerritorios(quantidade);
    
    if(territorios == NULL) {
        printf("Erro na alocacao de memoria!\n");
        return 1;
    }
    
    char* missaoJogador = NULL;
    atribuirMissao(&missaoJogador, missoes, totalMissoes);
    
    printf("\n=== MISSAO ESTRATEGICA ATRIBUIDA ===\n");
    exibirMissao(missaoJogador);
    
    int opcao;
    int turno = 1;
    do {
        printf("\n=== TURNO %d ===\n", turno);
        printf("=== MENU PRINCIPAL ===\n");
        printf("1. Exibir territorios\n");
        printf("2. Realizar ataque\n");
        printf("3. Consultar missao\n");
        printf("4. Verificar vitoria\n");
        printf("5. Sair\n");
        printf("Escolha uma opcao: ");
        fflush(stdout); // ⬅️ ADICIONE ESTA LINHA
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                exibirTerritorios(territorios, quantidade);
                break;
                
            case 2:
                if(quantidade < 2) {
                    printf("Eh necessario pelo menos 2 territorios para atacar!\n");
                    break;
                }
                
                int idxAtacante, idxDefensor;
                
                printf("\n=== SELECAO DE TERRITORIOS ===\n");
                exibirTerritorios(territorios, quantidade);
                
                printf("\nSelecione o territorio ATACANTE (1 a %d): ", quantidade);
                fflush(stdout); // ⬅️ ADICIONE ESTA LINHA
                scanf("%d", &idxAtacante);
                idxAtacante--;
                
                if(idxAtacante < 0 || idxAtacante >= quantidade) {
                    printf("Territorio atacante invalido!\n");
                    break;
                }
                
                printf("Selecione o territorio DEFENSOR (1 a %d): ", quantidade);
                fflush(stdout); // ⬅️ ADICIONE ESTA LINHA
                scanf("%d", &idxDefensor);
                idxDefensor--;
                
                if(idxDefensor < 0 || idxDefensor >= quantidade) {
                    printf("Territorio defensor invalido!\n");
                    break;
                }
                
                if(!validarAtaque(&territorios[idxAtacante], &territorios[idxDefensor])) {
                    break;
                }
                
                atacar(&territorios[idxAtacante], &territorios[idxDefensor]);
                turno++;
                break;
                
            case 3:
                printf("\n=== SUA MISSAO ===\n");
                exibirMissao(missaoJogador);
                break;
                
            case 4:
                printf("\n=== VERIFICANDO CONDICAO DE VITORIA ===\n");
                if(verificarMissao(missaoJogador, territorios, quantidade)) {
                    printf("\n🎉🎉🎉 PARABENS! VOCE CUMPRIU SUA MISSAO! 🎉🎉🎉\n");
                    printf("MISSAO: %s\n", missaoJogador);
                    printf("VOCE VENCEU O JOGO!\n");
                    
                    liberarMemoria(territorios);
                    free(missaoJogador);
                    return 0;
                } else {
                    printf("Missao ainda nao cumprida. Continue se esforçando!\n");
                    printf("MISSAO: %s\n", missaoJogador);
                }
                break;
                
            case 5:
                printf("Encerrando o sistema...\n");
                break;
                
            default:
                printf("Opcao invalida!\n");
        }
        
        while(getchar() != '\n');
        
    } while(opcao != 5);
    
    liberarMemoria(territorios);
    if(missaoJogador != NULL) {
        free(missaoJogador);
    }
    
    return 0;
}

Territorio* cadastrarTerritorios(int quantidade) {
    Territorio* territorios = (Territorio*)malloc(quantidade * sizeof(Territorio));
    
    if(territorios == NULL) {
        return NULL;
    }
    
    printf("\n=== CADASTRO DE %d TERRITORIOS ===\n", quantidade);
    
    char* cores[] = {"Azul", "Vermelho", "Verde", "Amarelo", "Preto", "Branco"};
    int totalCores = 6;
    
    for(int i = 0; i < quantidade; i++) {
        printf("\n--- Territorio %d ---\n", i+1);
        
        printf("Nome do territorio: ");
        fflush(stdout); // ⬅️ ADICIONE ESTA LINHA
        scanf("%29s", territorios[i].nome);
        
        int corIndex = rand() % totalCores;
        strcpy(territorios[i].cor, cores[corIndex]);
        printf("Cor do exercito atribuida: %s\n", territorios[i].cor);
        
        territorios[i].tropas = (rand() % 5) + 1;
        printf("Tropas iniciais: %d\n", territorios[i].tropas);
        
        while(getchar() != '\n');
    }
    
    return territorios;
}

// ... (as outras funções permanecem iguais, só adicione fflush onde há printf + scanf)

void exibirTerritorios(Territorio* territorios, int quantidade) {
    if(territorios == NULL || quantidade <= 0) {
        printf("Nenhum territorio para exibir!\n");
        return;
    }
    
    printf("\n=== MAPA DE TERRITORIOS ===\n");
    printf("%-3s %-30s %-10s %-10s\n", "#", "NOME", "COR", "TROPAS");
    printf("--------------------------------------------------\n");
    
    for(int i = 0; i < quantidade; i++) {
        printf("%-3d %-30s %-10s %-10d\n", 
               i+1, 
               territorios[i].nome, 
               territorios[i].cor, 
               territorios[i].tropas);
    }
}


