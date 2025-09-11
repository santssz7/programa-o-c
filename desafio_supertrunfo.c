#include <stdio.h>
#include <string.h>

// Função para calcular densidade demográfica
float calcular_densidade(int populacao, float area) {
    if (area <= 0) return 0; // Evita divisão por zero
    return populacao / area;
}

// Função para exibir os dados de uma carta
void exibir_carta(char estado[], char codigo[], char cidade[], int populacao, 
                 float area, float pib, int pontos_turisticos, int numero_carta) {
    printf("\n=== CARTA %d ===\n", numero_carta);
    printf("País: %s\n", cidade);
    printf("Estado: %s\n", estado);
    printf("Código: %s\n", codigo);
    printf("População: %d habitantes\n", populacao);
    printf("Área: %.2f km²\n", area);
    printf("PIB: R$ %.2f milhões\n", pib);
    printf("Pontos Turísticos: %d\n", pontos_turisticos);
    
    float densidade = calcular_densidade(populacao, area);
    printf("Densidade Demográfica: %.2f hab/km²\n", densidade);
}

// Função para ler os dados de uma carta do usuário
void ler_carta(char estado[], char codigo[], char cidade[], int *populacao, 
               float *area, float *pib, int *pontos_turisticos, int numero_carta) {
    printf("\n=== INSERIR DADOS DA CARTA %d ===\n", numero_carta);
    
    printf("Estado (ex: SP): ");
    scanf("%s", estado);
    
    printf("Código da carta (ex: SP001): ");
    scanf("%s", codigo);
    
    printf("Nome da cidade/país: ");
    scanf(" %[^\n]s", cidade); // Lê string com espaços
    
    printf("População (habitantes): ");
    scanf("%d", populacao);
    
    printf("Área (km²): ");
    scanf("%f", area);
    
    printf("PIB (milhões de R$): ");
    scanf("%f", pib);
    
    printf("Número de pontos turísticos: ");
    scanf("%d", pontos_turisticos);
}

// Função para comparar duas cartas baseado no atributo escolhido
void comparar_cartas(char cidade1[], int populacao1, float area1, float pib1, 
                    int pontos_turisticos1, float densidade1,
                    char cidade2[], int populacao2, float area2, float pib2, 
                    int pontos_turisticos2, float densidade2, int atributo) {
    
    char *nome_atributo;
    float valor1, valor2;
    int carta1_vencedora;
    int eh_densidade = 0;
    
    // Determinar qual atributo será comparado
    switch(atributo) {
        case 1: // População
            nome_atributo = "População";
            valor1 = populacao1;
            valor2 = populacao2;
            carta1_vencedora = (valor1 > valor2);
            break;
            
        case 2: // Área
            nome_atributo = "Área";
            valor1 = area1;
            valor2 = area2;
            carta1_vencedora = (valor1 > valor2);
            break;
            
        case 3: // PIB
            nome_atributo = "PIB";
            valor1 = pib1;
            valor2 = pib2;
            carta1_vencedora = (valor1 > valor2);
            break;
            
        case 4: // Pontos Turísticos
            nome_atributo = "Pontos Turísticos";
            valor1 = pontos_turisticos1;
            valor2 = pontos_turisticos2;
            carta1_vencedora = (valor1 > valor2);
            break;
            
        case 5: // Densidade Demográfica
            nome_atributo = "Densidade Demográfica";
            valor1 = densidade1;
            valor2 = densidade2;
            // Para densidade, o menor valor vence (regra invertida)
            carta1_vencedora = (valor1 < valor2);
            eh_densidade = 1;
            break;
            
        default:
            nome_atributo = "População";
            valor1 = populacao1;
            valor2 = populacao2;
            carta1_vencedora = (valor1 > valor2);
    }
    
    // Exibir resultado da comparação
    printf("\n\n=== RESULTADO DA COMPARAÇÃO ===\n");
    printf("País 1: %s\n", cidade1);
    printf("País 2: %s\n", cidade2);
    printf("Atributo comparado: %s\n\n", nome_atributo);
    
    // Exibir valores formatados conforme o tipo de atributo
    if (atributo == 1) { // População
        printf("%s: %d habitantes\n", cidade1, (int)valor1);
        printf("%s: %d habitantes\n", cidade2, (int)valor2);
    } else if (atributo == 4) { // Pontos Turísticos
        printf("%s: %d pontos\n", cidade1, (int)valor1);
        printf("%s: %d pontos\n", cidade2, (int)valor2);
    } else {
        printf("%s: %.2f\n", cidade1, valor1);
        printf("%s: %.2f\n", cidade2, valor2);
    }
    
    printf("\n");
    
    // Determinar e exibir o vencedor
    if (valor1 == valor2) {
        printf("EMPATE! Ambos os países têm o mesmo valor no atributo %s.\n", nome_atributo);
    } else if (carta1_vencedora) {
        printf("VENCEDOR: %s\n", cidade1);
        if (eh_densidade) {
            printf("(Menor densidade demográfica vence)\n");
        } else {
            printf("(Maior valor no atributo vence)\n");
        }
    } else {
        printf("VENCEDOR: %s\n", cidade2);
        if (eh_densidade) {
            printf("(Menor densidade demográfica vence)\n");
        } else {
            printf("(Maior valor no atributo vence)\n");
        }
    }
}

// Função para exibir o menu e obter a escolha do usuário
int exibir_menu() {
    int escolha;
    
    printf("\n\n=== MENU SUPER TRUNFO ===\n");
    printf("Escolha o atributo para comparar as cartas:\n");
    printf("1 - População\n");
    printf("2 - Área\n");
    printf("3 - PIB\n");
    printf("4 - Pontos Turísticos\n");
    printf("5 - Densidade Demográfica\n");
    printf("0 - Sair\n");
    printf("\nDigite sua escolha (0-5): ");
    scanf("%d", &escolha);
    
    return escolha;
}

int main() {
    printf("=== SUPER TRUNFO - COMPARAÇÃO DE CARTAS ===\n");
    
    // Variáveis para a Carta 1
    char estado1[3], codigo1[10], cidade1[50];
    int populacao1, pontos_turisticos1;
    float area1, pib1;
    
    // Variáveis para a Carta 2
    char estado2[3], codigo2[10], cidade2[50];
    int populacao2, pontos_turisticos2;
    float area2, pib2;
    
    // Ler os dados das duas cartas
    ler_carta(estado1, codigo1, cidade1, &populacao1, &area1, &pib1, &pontos_turisticos1, 1);
    ler_carta(estado2, codigo2, cidade2, &populacao2, &area2, &pib2, &pontos_turisticos2, 2);
    
    // Exibir dados das cartas
    exibir_carta(estado1, codigo1, cidade1, populacao1, area1, pib1, pontos_turisticos1, 1);
    exibir_carta(estado2, codigo2, cidade2, populacao2, area2, pib2, pontos_turisticos2, 2);
    
    // Calcular densidades demográficas
    float densidade1 = calcular_densidade(populacao1, area1);
    float densidade2 = calcular_densidade(populacao2, area2);
    
    int opcao;
    
    do {
        // Exibir menu e obter escolha do usuário
        opcao = exibir_menu();
        
        // Processar a escolha do usuário
        switch(opcao) {
            case 0:
                printf("Saindo do jogo... Obrigado por jogar!\n");
                break;
                
            case 1: // População
            case 2: // Área
            case 3: // PIB
            case 4: // Pontos Turísticos
            case 5: // Densidade Demográfica
                comparar_cartas(cidade1, populacao1, area1, pib1, pontos_turisticos1, densidade1,
                               cidade2, populacao2, area2, pib2, pontos_turisticos2, densidade2, opcao);
                break;
                
            default:
                printf("Opção inválida! Por favor, escolha uma opção entre 0 e 5.\n");
        }
        
        // Pausa para o usuário ver o resultado
        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar(); // Limpar buffer
            getchar(); // Esperar Enter
        }
        
    } while (opcao != 0);
    
    return 0;
}
