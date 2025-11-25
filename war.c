#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da struct Territorio
// Esta estrutura armazena as informações básicas de cada território
struct Territorio {
    char nome[30];      // Nome do território (máximo 29 caracteres + \0)
    char cor[10];       // Cor do exército que ocupa o território
    int tropas;         // Quantidade de tropas no território
};

// Protótipos das funções
void cadastrarTerritorios(struct Territorio* mapa, int quantidade);
void exibirTerritorios(struct Territorio* mapa, int quantidade);
void atacar(struct Territorio* atacante, struct Territorio* defensor);
void liberarMemoria(struct Territorio* mapa);
int validarAtaque(struct Territorio* atacante, struct Territorio* defensor);

int main() {
    srand(time(NULL)); // Inicializa o gerador de números aleatórios
    
    int quantidade;
    struct Territorio* mapa = NULL;
    
    printf("=== SISTEMA DE CADASTRO E ATAQUE - WAR ===\n\n");
    
    // Solicita a quantidade de territórios
    printf("Digite a quantidade de territorios a serem cadastrados: ");
    scanf("%d", &quantidade);
    
    // Alocação dinâmica de memória para os territórios
    mapa = (struct Territorio*)calloc(quantidade, sizeof(struct Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }
    
    // Cadastro dos territórios
    cadastrarTerritorios(mapa, quantidade);
    
    // Exibe os territórios cadastrados
    printf("\n");
    exibirTerritorios(mapa, quantidade);
    
    // Sistema de ataques
    int continuar = 1;
    while (continuar) {
        printf("\n=== SISTEMA DE ATAQUE ===\n");
        exibirTerritorios(mapa, quantidade);
        
        int idxAtacante, idxDefensor;
        
        // Seleção do território atacante
        printf("\nSelecione o territorio ATACANTE (1 a %d): ", quantidade);
        scanf("%d", &idxAtacante);
        idxAtacante--; // Ajusta para índice do vetor
        
        if (idxAtacante < 0 || idxAtacante >= quantidade) {
            printf("Territorio invalido!\n");
            continue;
        }
        
        // Seleção do território defensor
        printf("Selecione o territorio DEFENSOR (1 a %d): ", quantidade);
        scanf("%d", &idxDefensor);
        idxDefensor--; // Ajusta para índice do vetor
        
        if (idxDefensor < 0 || idxDefensor >= quantidade) {
            printf("Territorio invalido!\n");
            continue;
        }
        
        // Validação do ataque
        if (!validarAtaque(&mapa[idxAtacante], &mapa[idxDefensor])) {
            printf("Ataque invalido! Verifique as regras.\n");
            continue;
        }
        
        // Executa o ataque
        printf("\n=== INICIANDO ATAQUE ===\n");
        printf("%s (%s) ataca %s (%s)\n", 
               mapa[idxAtacante].nome, mapa[idxAtacante].cor,
               mapa[idxDefensor].nome, mapa[idxDefensor].cor);
        
        atacar(&mapa[idxAtacante], &mapa[idxDefensor]);
        
        // Exibe o resultado
        printf("\n=== RESULTADO DO ATAQUE ===\n");
        exibirTerritorios(mapa, quantidade);
        
        // Pergunta se deseja continuar
        printf("\nDeseja realizar outro ataque? (1-Sim / 0-Nao): ");
        scanf("%d", &continuar);
    }
    
    // Liberação da memória alocada
    liberarMemoria(mapa);
    
    printf("\nJogo encerrado. Obrigado por jogar!\n");
    return 0;
}

// Função para cadastrar os territórios
// Recebe um ponteiro para o vetor de territórios e a quantidade
void cadastrarTerritorios(struct Territorio* mapa, int quantidade) {
    printf("\n=== CADASTRO DE %d TERRITORIOS ===\n", quantidade);
    
    for(int i = 0; i < quantidade; i++) {
        printf("\n--- Cadastro do Territorio %d ---\n", i + 1);
        
        // Entrada do nome do território
        printf("Digite o nome do territorio: ");
        scanf("%29s", mapa[i].nome);
        
        // Entrada da cor do exército
        printf("Digite a cor do exercito: ");
        scanf("%9s", mapa[i].cor);
        
        // Entrada da quantidade de tropas
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

// Função para exibir todos os territórios
// Recebe um ponteiro para o vetor de territórios e a quantidade
void exibirTerritorios(struct Territorio* mapa, int quantidade) {
    printf("\n=== DADOS DOS TERRITORIOS ===\n");
    
    for(int i = 0; i < quantidade; i++) {
        printf("\nTerritorio %d:\n", i + 1);
        printf("  Nome: %s\n", mapa[i].nome);
        printf("  Cor do exercito: %s\n", mapa[i].cor);
        printf("  Tropas: %d\n", mapa[i].tropas);
        printf("  ------------------------\n");
    }
}

// Função para validar se um ataque é permitido
// Retorna 1 se válido, 0 se inválido
int validarAtaque(struct Territorio* atacante, struct Territorio* defensor) {
    // Verifica se não é o mesmo território
    if (atacante == defensor) {
        printf("Nao pode atacar o proprio territorio!\n");
        return 0;
    }
    
    // Verifica se as cores são diferentes
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Nao pode atacar territorio da mesma cor!\n");
        return 0;
    }
    
    // Verifica se o atacante tem tropas suficientes
    if (atacante->tropas < 2) {
        printf("Atacante precisa de pelo menos 2 tropas para atacar!\n");
        return 0;
    }
    
    return 1;
}

// Função que simula um ataque entre dois territórios
// Utiliza ponteiros para modificar diretamente os territórios
void atacar(struct Territorio* atacante, struct Territorio* defensor) {
    // Simulação da rolagem de dados
    int dadoAtacante = (rand() % 6) + 1; // Dado de 1 a 6
    int dadoDefensor = (rand() % 6) + 1; // Dado de 1 a 6
    
    printf("Dado do atacante: %d\n", dadoAtacante);
    printf("Dado do defensor: %d\n", dadoDefensor);
    
    // Determina o vencedor da batalha
    if (dadoAtacante > dadoDefensor) {
        // Atacante vence
        printf("\n>>> VITORIA DO ATACANTE! <<<\n");
        
        // Defensor perde todas as tropas
        int tropasCapturadas = defensor->tropas / 2; // Metade das tropas são capturadas
        
        // Atacante conquista o território
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = tropasCapturadas;
        
        // Atacante perde 1 tropa no ataque
        atacante->tropas--;
        
        printf("O territorio %s foi conquistado pela cor %s!\n", 
               defensor->nome, atacante->cor);
        printf("Tropas capturadas: %d\n", tropasCapturadas);
        
    } else if (dadoAtacante < dadoDefensor) {
        // Defensor vence
        printf("\n>>> VITORIA DO DEFENSOR! <<<\n");
        
        // Atacante perde 1 tropa
        atacante->tropas--;
        
        printf("O ataque foi repelido! %s perdeu 1 tropa.\n", atacante->nome);
        
    } else {
        // Empate - ambos perdem 1 tropa
        printf("\n>>> EMPATE! <<<\n");
        
        atacante->tropas--;
        defensor->tropas--;
        
        printf("Ambos os lados perderam 1 tropa.\n");
    }
    
    // Garante que as tropas não fiquem negativas
    if (atacante->tropas < 0) atacante->tropas = 0;
    if (defensor->tropas < 0) defensor->tropas = 0;
}

// Função para liberar a memória alocada dinamicamente
void liberarMemoria(struct Territorio* mapa) {
    if (mapa != NULL) {
        free(mapa);
        printf("Memoria liberada com sucesso!\n");
    }
}