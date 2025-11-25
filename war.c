#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da struct Territorio
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

// Protótipos das funções
void cadastrarTerritorios(struct Territorio* mapa, int quantidade);
void exibirMapa(struct Territorio* mapa, int tamanho);
void atacar(struct Territorio* atacante, struct Territorio* defensor);
int validarAtaque(struct Territorio* atacante, struct Territorio* defensor);
void atribuirMissao(char** destino, char* missoes[], int totalMissoes);
void exibirMissao(char* missao);
int verificarMissao(char* missao, struct Territorio* mapa, int tamanho, char* corJogador);
void liberarMemoria(struct Territorio* mapa, char* missaoJogador1, char* missaoJogador2);
void inicializarMissoes(char* missoes[]);

int main() {
    srand(time(NULL));
    
    int quantidade;
    struct Territorio* mapa = NULL;
    char* missaoJogador1 = NULL;
    char* missaoJogador2 = NULL;
    
    // Vetor de missões disponíveis
    char* missoes[5];
    inicializarMissoes(missoes);
    
    printf("=== SISTEMA WAR COMPLETO - COM MISSOES ESTRATEGICAS ===\n\n");
    
    // Configuração inicial do jogo
    printf("Digite a quantidade de territorios: ");
    scanf("%d", &quantidade);
    
    // Alocação dinâmica do mapa
    mapa = (struct Territorio*)calloc(quantidade, sizeof(struct Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memoria para o mapa!\n");
        return 1;
    }
    
    // Cadastro dos territórios
    cadastrarTerritorios(mapa, quantidade);
    
    // Atribuição de missões aos jogadores
    printf("\n=== ATRIBUICAO DE MISSOES ===\n");
    
    // Missão do Jogador 1 (Azul)
    atribuirMissao(&missaoJogador1, missoes, 5);
    printf("Jogador 1 (Azul) recebeu sua missao!\n");
    exibirMissao(missaoJogador1);
    
    // Missão do Jogador 2 (Vermelho)  
    atribuirMissao(&missaoJogador2, missoes, 5);
    printf("Jogador 2 (Vermelho) recebeu sua missao!\n");
    exibirMissao(missaoJogador2);
    
    printf("\n=== INICIO DO JOGO ===\n");
    
    // Loop principal do jogo
    int turno = 1;
    int jogoAtivo = 1;
    char* vencedor = NULL;
    
    while (jogoAtivo) {
        printf("\n=== TURNO %d ===\n", turno);
        exibirMapa(mapa, quantidade);
        
        // Turno do Jogador 1 (Azul)
        printf("\n--- Turno do Jogador 1 (Azul) ---\n");
        int acaoJogador1 = 1;
        
        while (acaoJogador1) {
            printf("\nOpcoes:\n");
            printf("1 - Atacar\n");
            printf("2 - Ver minha missao\n");
            printf("3 - Passar a vez\n");
            printf("Escolha: ");
            
            int escolha;
            scanf("%d", &escolha);
            
            switch (escolha) {
                case 1: {
                    // Sistema de ataque
                    int idxAtacante, idxDefensor;
                    
                    printf("Selecione territorio ATACANTE (1 a %d): ", quantidade);
                    scanf("%d", &idxAtacante);
                    idxAtacante--;
                    
                    printf("Selecione territorio DEFENSOR (1 a %d): ", quantidade);
                    scanf("%d", &idxDefensor);
                    idxDefensor--;
                    
                    if (idxAtacante >= 0 && idxAtacante < quantidade && 
                        idxDefensor >= 0 && idxDefensor < quantidade) {
                        
                        if (validarAtaque(&mapa[idxAtacante], &mapa[idxDefensor])) {
                            atacar(&mapa[idxAtacante], &mapa[idxDefensor]);
                            
                            // Verifica se jogador 1 venceu
                            if (verificarMissao(missaoJogador1, mapa, quantidade, "Azul")) {
                                vencedor = "Jogador 1 (Azul)";
                                jogoAtivo = 0;
                            }
                        } else {
                            printf("Ataque invalido!\n");
                        }
                    } else {
                        printf("Territorios invalidos!\n");
                    }
                    break;
                }
                case 2:
                    exibirMissao(missaoJogador1);
                    break;
                case 3:
                    acaoJogador1 = 0;
                    break;
                default:
                    printf("Opcao invalida!\n");
            }
            
            if (!jogoAtivo) break;
        }
        
        if (!jogoAtivo) break;
        
        // Turno do Jogador 2 (Vermelho)
        printf("\n--- Turno do Jogador 2 (Vermelho) ---\n");
        int acaoJogador2 = 1;
        
        while (acaoJogador2) {
            printf("\nOpcoes:\n");
            printf("1 - Atacar\n");
            printf("2 - Ver minha missao\n");
            printf("3 - Passar a vez\n");
            printf("Escolha: ");
            
            int escolha;
            scanf("%d", &escolha);
            
            switch (escolha) {
                case 1: {
                    // Sistema de ataque
                    int idxAtacante, idxDefensor;
                    
                    printf("Selecione territorio ATACANTE (1 a %d): ", quantidade);
                    scanf("%d", &idxAtacante);
                    idxAtacante--;
                    
                    printf("Selecione territorio DEFENSOR (1 a %d): ", quantidade);
                    scanf("%d", &idxDefensor);
                    idxDefensor--;
                    
                    if (idxAtacante >= 0 && idxAtacante < quantidade && 
                        idxDefensor >= 0 && idxDefensor < quantidade) {
                        
                        if (validarAtaque(&mapa[idxAtacante], &mapa[idxDefensor])) {
                            atacar(&mapa[idxAtacante], &mapa[idxDefensor]);
                            
                            // Verifica se jogador 2 venceu
                            if (verificarMissao(missaoJogador2, mapa, quantidade, "Vermelho")) {
                                vencedor = "Jogador 2 (Vermelho)";
                                jogoAtivo = 0;
                            }
                        } else {
                            printf("Ataque invalido!\n");
                        }
                    } else {
                        printf("Territorios invalidos!\n");
                    }
                    break;
                }
                case 2:
                    exibirMissao(missaoJogador2);
                    break;
                case 3:
                    acaoJogador2 = 0;
                    break;
                default:
                    printf("Opcao invalida!\n");
            }
            
            if (!jogoAtivo) break;
        }
        
        turno++;
        
        // Limite de turnos para evitar loop infinito
        if (turno > 20) {
            printf("\n>>> LIMITE DE TURNOS ATINGIDO! <<<\n");
            jogoAtivo = 0;
        }
    }
    
    // Fim do jogo
    printf("\n=== FIM DO JOGO ===\n");
    if (vencedor) {
        printf(">>> PARABENS! %s VENCEU O JOGO! <<<\n", vencedor);
        printf("Missao cumprida com sucesso!\n");
    } else {
        printf("Jogo encerrado sem vencedor.\n");
    }
    
    exibirMapa(mapa, quantidade);
    liberarMemoria(mapa, missaoJogador1, missaoJogador2);
    
    return 0;
}

// Inicializa o vetor de missões disponíveis
void inicializarMissoes(char* missoes[]) {
    missoes[0] = "Conquistar 3 territorios de qualquer cor";
    missoes[1] = "Eliminar todas as tropas da cor Vermelha";
    missoes[2] = "Eliminar todas as tropas da cor Azul";
    missoes[3] = "Controlar 5 territorios com pelo menos 2 tropas cada";
    missoes[4] = "Conquistar 2 territorios consecutivos em um turno";
}

// Atribui uma missão aleatória ao jogador (passagem por referência)
void atribuirMissao(char** destino, char* missoes[], int totalMissoes) {
    int indice = rand() % totalMissoes;
    
    // Aloca memória para a missão do jogador
    *destino = (char*)malloc(strlen(missoes[indice]) + 1);
    if (*destino != NULL) {
        strcpy(*destino, missoes[indice]);
    }
}

// Exibe a missão do jogador (passagem por valor)
void exibirMissao(char* missao) {
    if (missao != NULL) {
        printf(">>> MISSAO: %s\n", missao);
    }
}

// Verifica se a missão foi cumprida (passagem por valor para missão, referência para mapa)
int verificarMissao(char* missao, struct Territorio* mapa, int tamanho, char* corJogador) {
    if (missao == NULL) return 0;
    
    // Missão 1: Conquistar 3 territórios de qualquer cor
    if (strstr(missao, "Conquistar 3 territorios de qualquer cor")) {
        int count = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                count++;
            }
        }
        return count >= 3;
    }
    
    // Missão 2: Eliminar todas as tropas da cor Vermelha
    if (strstr(missao, "Eliminar todas as tropas da cor Vermelha")) {
        int tropasVermelhas = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Vermelho") == 0 && mapa[i].tropas > 0) {
                tropasVermelhas += mapa[i].tropas;
            }
        }
        return tropasVermelhas == 0;
    }
    
    // Missão 3: Eliminar todas as tropas da cor Azul
    if (strstr(missao, "Eliminar todas as tropas da cor Azul")) {
        int tropasAzuis = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Azul") == 0 && mapa[i].tropas > 0) {
                tropasAzuis += mapa[i].tropas;
            }
        }
        return tropasAzuis == 0;
    }
    
    // Missão 4: Controlar 5 territórios com pelo menos 2 tropas cada
    if (strstr(missao, "Controlar 5 territorios com pelo menos 2 tropas cada")) {
        int count = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0 && mapa[i].tropas >= 2) {
                count++;
            }
        }
        return count >= 5;
    }
    
    // Missão 5: Conquistar 2 territórios consecutivos em um turno
    // Esta é simplificada para demonstração
    if (strstr(missao, "Conquistar 2 territorios consecutivos em um turno")) {
        // Lógica mais complexa seria necessária para rastrear conquistas por turno
        // Para simplificar, verifica se tem pelo menos 2 territórios
        int count = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                count++;
            }
        }
        return count >= 2;
    }
    
    return 0;
}

// Função para cadastrar territórios
void cadastrarTerritorios(struct Territorio* mapa, int quantidade) {
    printf("\n=== CADASTRO DE %d TERRITORIOS ===\n", quantidade);
    
    for(int i = 0; i < quantidade; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);
        printf("Nome: ");
        scanf("%29s", mapa[i].nome);
        printf("Cor (Azul/Vermelho/Verde/Amarelo): ");
        scanf("%9s", mapa[i].cor);
        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

// Função para exibir o mapa
void exibirMapa(struct Territorio* mapa, int tamanho) {
    printf("\n=== MAPA ATUAL ===\n");
    for(int i = 0; i < tamanho; i++) {
        printf("%d. %s - Cor: %s - Tropas: %d\n", 
               i + 1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// Função de validação de ataque
int validarAtaque(struct Territorio* atacante, struct Territorio* defensor) {
    if (atacante == defensor) {
        printf("Nao pode atacar o proprio territorio!\n");
        return 0;
    }
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Nao pode atacar territorio da mesma cor!\n");
        return 0;
    }
    if (atacante->tropas < 2) {
        printf("Precisa de pelo menos 2 tropas para atacar!\n");
        return 0;
    }
    return 1;
}

// Função de ataque entre territórios
void atacar(struct Territorio* atacante, struct Territorio* defensor) {
    printf("\n>>> %s (%s) ataca %s (%s) <<<\n", 
           atacante->nome, atacante->cor, defensor->nome, defensor->cor);
    
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;
    
    printf("Dado do atacante: %d\n", dadoAtacante);
    printf("Dado do defensor: %d\n", dadoDefensor);
    
    if (dadoAtacante > dadoDefensor) {
        // Vitória do atacante
        printf(">>> VITORIA DO ATACANTE! <<<\n");
        
        int tropasCapturadas = defensor->tropas / 2;
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = tropasCapturadas;
        atacante->tropas--;
        
        printf("%s conquistado! Tropas capturadas: %d\n", defensor->nome, tropasCapturadas);
        
    } else if (dadoAtacante < dadoDefensor) {
        // Vitória do defensor
        printf(">>> VITORIA DO DEFENSOR! <<<\n");
        atacante->tropas--;
        printf("Ataque repelido! %s perdeu 1 tropa.\n", atacante->nome);
        
    } else {
        // Empate
        printf(">>> EMPATE! <<<\n");
        atacante->tropas--;
        defensor->tropas--;
        printf("Ambos perderam 1 tropa.\n");
    }
    
    // Garante tropas não negativas
    if (atacante->tropas < 0) atacante->tropas = 0;
    if (defensor->tropas < 0) defensor->tropas = 0;
}

// Libera toda a memória alocada
void liberarMemoria(struct Territorio* mapa, char* missaoJogador1, char* missaoJogador2) {
    if (mapa != NULL) {
        free(mapa);
        printf("Memoria do mapa liberada.\n");
    }
    if (missaoJogador1 != NULL) {
        free(missaoJogador1);
        printf("Missao do jogador 1 liberada.\n");
    }
    if (missaoJogador2 != NULL) {
        free(missaoJogador2);
        printf("Missao do jogador 2 liberada.\n");
    }
}