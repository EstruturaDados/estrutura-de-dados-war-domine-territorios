// ============================================================================
//         PROJETO WAR ESTRUTURADO - DESAFIO DE CÓDIGO
// ============================================================================
//        
// ============================================================================
//
// OBJETIVOS:
// - Modularizar completamente o código em funções especializadas.
// - Implementar um sistema de missões para um jogador.
// - Criar uma função para verificar se a missão foi cumprida.
// - Utilizar passagem por referência (ponteiros) para modificar dados e
//   passagem por valor/referência constante (const) para apenas ler.
// - Foco em: Design de software, modularização, const correctness, lógica de jogo.
//
// ============================================================================

// Inclusão das bibliotecas padrão necessárias para entrada/saída, alocação de memória, manipulação de strings e tempo.
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "time.h"

// --- Constantes Globais ---
// Definem valores fixos para o número de territórios, missões e tamanho máximo de strings, facilitando a manutenção.

#define LENGTH_NOME 30
#define LENGTH_COR 10

// --- Estrutura de Dados ---
// Define a estrutura para um território, contendo seu nome, a cor do exército que o domina e o número de tropas.

typedef struct {
    char nome[LENGTH_NOME]; 
    char cor[LENGTH_COR];
    int tropas;
} Territorio;

typedef struct 
{
    Territorio* territorios;
    int lenght;
} metaMapa;




// --- Protótipos das Funções ---
// Declarações antecipadas de todas as funções que serão usadas no programa, organizadas por categoria.
// Funções de setup e gerenciamento de memória:
// Funções de interface com o usuário:
// Funções de lógica principal do jogo:
// Função utilitária:
void inicializarTerritorios(metaMapa* mapa);
void limparBufferEntrada();
void exibirMapa(const metaMapa* mapa);
metaMapa* alocarMapa();
void liberarMemoria(metaMapa* mapa);
void faseDeAtaque(metaMapa* mapa);
void simularAtaque(Territorio* atacante, Territorio* defensor);

// --- Função Principal (main) ---
// Função principal que orquestra o fluxo do jogo, chamando as outras funções em ordem.
int main() {
    // 1. Configuração Inicial (Setup):
    // - Define o locale para português.
    // - Inicializa a semente para geração de números aleatórios com base no tempo atual.
    // - Aloca a memória para o mapa do mundo e verifica se a alocação foi bem-sucedida.
    // - Preenche os territórios com seus dados iniciais (tropas, donos, etc.).
    // - Define a cor do jogador e sorteia sua missão secreta.

    // 2. Laço Principal do Jogo (Game Loop):
    // - Roda em um loop 'do-while' que continua até o jogador sair (opção 0) ou vencer.
    // - A cada iteração, exibe o mapa, a missão e o menu de ações.
    // - Lê a escolha do jogador e usa um 'switch' para chamar a função apropriada:
    //   - Opção 1: Inicia a fase de ataque.
    //   - Opção 2: Verifica se a condição de vitória foi alcançada e informa o jogador.
    //   - Opção 0: Encerra o jogo.
    // - Pausa a execução para que o jogador possa ler os resultados antes da próxima rodada.

    // 3. Limpeza:
    // - Ao final do jogo, libera a memória alocada para o mapa para evitar vazamentos de memória.

    metaMapa* mapa = alocarMapa();

    inicializarTerritorios(mapa);
    exibirMapa(mapa);
    
    faseDeAtaque(mapa);
    exibirMapa(mapa);

    liberarMemoria(mapa);

    return 0;
}

// --- Implementação das Funções ---

// alocarMapa():
// Aloca dinamicamente a memória para o vetor de territórios usando calloc.
// Retorna um ponteiro para a memória alocada ou NULL em caso de falha.
metaMapa* alocarMapa() {
       int nTerritorio;
       Territorio* territorios;
       
       char input[3];
       printf("Quantos territorios? -> ");
       fgets(input, sizeof(input), stdin);
       
       sscanf(input, "%d", &nTerritorio);
       
       territorios = (Territorio*) calloc(nTerritorio, sizeof(Territorio));

       if (territorios == NULL) {
        printf("Erro ao alocar memoria para os territorios\n");
        exit(1); 
        }
       
       metaMapa* resultMapa = (metaMapa*) malloc(sizeof(metaMapa));

       if (resultMapa == NULL) {
        printf("Erro ao alocar memoria para o mapa\n");
        exit(1); 
        }

       resultMapa->territorios = territorios;
       resultMapa->lenght = nTerritorio;
       
       return resultMapa;
   }

// inicializarTerritorios():
// Preenche os dados iniciais de cada território no mapa (nome, cor do exército, número de tropas).
// Esta função modifica o mapa passado por referência (ponteiro).
void inicializarTerritorios(metaMapa* mapa) {
    char nome[LENGTH_NOME];
    char cor[LENGTH_COR];
    int tropas;
    
    printf("\nPreencha os dados de %d Territorio(s)\n", mapa->lenght);

    for (int i = 0; i < mapa->lenght; i++) {
        printf("\nTerritorio #%d \n", i+1);
        
        printf("Nome: ");
        scanf("%s", nome);
        limparBufferEntrada();

        printf("Cor: ");
        scanf("%s", cor);
        limparBufferEntrada();
        
        printf("Tropas: ");
        scanf("%d", &tropas);
        limparBufferEntrada();
    
        strncpy(mapa->territorios[i].nome, nome, LENGTH_NOME);
        strncpy(mapa->territorios[i].cor, cor, LENGTH_COR);
        mapa->territorios[i].tropas = tropas;
    }

    printf("\n");
}

// liberarMemoria():
// Libera a memória previamente alocada para o mapa usando free.
void liberarMemoria(metaMapa* mapa) {
    free(mapa->territorios);
    free(mapa);
}

// exibirMenuPrincipal():
// Imprime na tela o menu de ações disponíveis para o jogador.

// exibirMapa():
// Mostra o estado atual de todos os territórios no mapa, formatado como uma tabela.
// Usa 'const' para garantir que a função apenas leia os dados do mapa, sem modificá-los.
void exibirMapa(const metaMapa* mapa) {

    printf("\nVisualize os Territorios: \n");
    
    for (int i = 0; i < mapa->lenght; i++) {
        printf("Territorio #%d \n", i+1);
        printf(" Nome: %s \n", mapa->territorios[i].nome);
        printf(" Cor: %s \n", mapa->territorios[i].cor);
        printf(" Tropas: %d \n\n", mapa->territorios[i].tropas);
    }
}

// exibirMissao():
// Exibe a descrição da missão atual do jogador com base no ID da missão sorteada.

// faseDeAtaque():
// Gerencia a interface para a ação de ataque, solicitando ao jogador os territórios de origem e destino.
// Chama a função simularAtaque() para executar a lógica da batalha.
void faseDeAtaque(metaMapa* mapa) {

    printf("\n> Fase de Ataque <\n");

    char input[3];
    int idx_atacante;
    Territorio* atacante;
    Territorio* defensor;
    int idx_defensor;

    while (1)
    {
        printf("Escolha o atacante e o defensor");

        for (int i = 0; i < mapa->lenght; i++) {
            printf("\n %d | Nome: %s \n", i+1, mapa->territorios[i].nome);
            printf("   | Tropas: %d \n", mapa->territorios[i].tropas);
        }
        
        printf(" Atacante -> ");
        fgets(input, sizeof(input), stdin);
        
        if (sscanf(input, "%d", &idx_atacante) != 1) {
            printf("Digite um numero valido\n");
            continue;
        }
    
        if (idx_atacante <= 0 || idx_atacante > mapa->lenght) 
        {
            printf("Forneca uma opção valida\n");
            continue;
        }

        atacante = &mapa->territorios[idx_atacante - 1];
        break;
    }

    while (1) 
    {
        for (int i = 0; i < mapa->lenght; i++) {
            if (&mapa->territorios[i] == atacante) continue;
    
            printf("\n %d | Nome: %s \n", i+1, mapa->territorios[i].nome);
            printf("   | Tropas: %d \n", mapa->territorios[i].tropas);
        }
        printf(" Defensor -> ");
        fgets(input, sizeof(input), stdin);
    
        if (sscanf(input, "%d", &idx_defensor) != 1) {
            printf("Digite um numero valido\n");
            continue;
        };
    
        if (idx_defensor <= 0 || idx_defensor > mapa->lenght || idx_atacante == idx_defensor)
        {
            printf("Forneca uma opção valida\n");
            continue;
        }
    
        defensor = &mapa->territorios[idx_defensor - 1];

        break;
    }
    
    printf("\nAtaque Iniciado - %s vs %s\n", atacante->nome, defensor->nome);
    
    simularAtaque(atacante, defensor);
}

// simularAtaque():
// Executa a lógica de uma batalha entre dois territórios.
// Realiza validações, rola os dados, compara os resultados e atualiza o número de tropas.
// Se um território for conquistado, atualiza seu dono e move uma tropa.
void simularAtaque(Territorio* atacante, Territorio* defensor) {
    srand(time(NULL));
    
    int atacante_power;
    int defensor_power;
    int range_atk = 6; // 1 a 6

    printf("\nJogando os dados...\n");
    atacante_power = rand() % range_atk + 1;
    defensor_power = rand() % range_atk + 1;
    printf("Jogada do %s(Atacante): %d | Jogada do %s(Defensor): %d", atacante->nome, atacante_power, defensor->nome, defensor_power);
    
    if (atacante_power >= defensor_power) {
        
        strcpy(defensor->cor, atacante->cor);
        
        defensor->tropas = atacante->tropas / 2;
        printf(" |--> %s Venceu! \n", atacante->nome);
        
    } else {
        atacante->tropas -= 1;
        printf(" |--> %s Venceu! \n", defensor->nome);

        if (atacante->tropas < 0) atacante->tropas = 0;

    }
}

// sortearMissao():
// Sorteia e retorna um ID de missão aleatório para o jogador.

// verificarVitoria():
// Verifica se o jogador cumpriu os requisitos de sua missão atual.
// Implementa a lógica para cada tipo de missão (destruir um exército ou conquistar um número de territórios).
// Retorna 1 (verdadeiro) se a missão foi cumprida, e 0 (falso) caso contrário.

// limparBufferEntrada():
// Função utilitária para limpar o buffer de entrada do teclado (stdin), evitando problemas com leituras consecutivas de scanf e getchar.
void limparBufferEntrada() {
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}
