#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <windows.h>
#include <stdbool.h>

		char nome1[] = "Toy story 49: A Ressureição de Sid";
		char nome2[] = "Vingadores: Prometo que é o ultimo mesmo (contem cena pós créditos para futuro filme)";
		char nome3[] = "League of Legends o Filme";
		char horario1[] = "15:30";
		char horario2[] = "17:30";
		char horario3[] = "19:30";
		float preco1 = 71.98;
		float preco2 = 95.98;
		float preco3 = 61.98;
		float combo = 89.99;

int exibirMenu() {
	int escolha = 0;
	printf("Escolha uma opção:\n");
	printf("1 - Consultar filmes disponíveis.\n");
	printf("2 - Visualizar assentos.\n");
	printf("3 - Reservar assento e comprar ingresso.\n");
	printf("4 - Consultar e imprimir bilhete\n");
	printf("5 - Cancelar compra e realizar reembolso.\n");
	printf("6 - Exibir relatório de vendas.\n");
	printf("7 - Sair do sistema\n");
	scanf("%d", &escolha);
	while (getchar() != '\n');
	printf("\n");
	return escolha;
}
float calcularTotal(float preco_base, int entrada, int adc_combo) {
	float total = 0;
	if (entrada == 1) {
		total = preco_base;
	} else {
		total = preco_base / 2.0;
	}
	if (adc_combo == 1 ) {
		total += combo;
	}
	return total;
}
void consultar(bool sala[5][6], char titulo[]){
	printf("\nSessão: %s\n", titulo);
    printf("\nColuna:  1 2 3 4 5 6\n");
    for (int i = 0; i < 5; i++) {
        printf("Linha: %d ", i + 1);
        for (int k = 0; k < 6; k++) {
            if (sala[i][k]) {
                printf("X ");
            } else {
                printf("D ");
            }
        }
        printf("\n");
    }
    printf("\n");
}
void compra( bool filme1[5][6], bool filme2[5][6], bool filme3[5][6], char clientes[100][100], int cupom_fiscal[100], int contadores[4],float valores[2] ) {
	if (contadores[0] > 100) {
        printf("Desculpe, atingimos nosso limite de reservas por hoje!\n\n");
        return;
    }
	char nome_cliente[100] = "";
	int assento_disp = 0, escolha = 0, linha = 0, coluna = 0, correto = 0, entrada = 0, adc_combo = 0, confirmar_pagamento = 0	, endereco_nome = contadores[0];
	float preco_compra = 0, valor_total = 0;
	printf("Escolha qual sessão deseja reservar:\n");
	printf("1 - %s - Sessão as %s\n", nome1, horario1);
	printf("2 - %s - Sessão as %s\n", nome2, horario2);
	printf("3 - %s - Sessão as %s\n", nome3, horario3);
	scanf("%d", &escolha);
	while (getchar() != '\n');
		if (escolha == 1) {
 		    preco_compra = preco1;
  			consultar(filme1, nome1);
		} else if (escolha == 2) {
    		preco_compra = preco2;
    		consultar(filme2, nome2);
		} else if (escolha == 3) {
   		preco_compra = preco3;
 		consultar(filme3, nome3);
		} else {
			printf("Sessão inválida!\n");
			return;
		}
	do{
	printf("Escolha, respectivamente, a linha e coluna que deseja reservar:\n");
	scanf("%d", &linha);
	while (getchar() != '\n');
	scanf("%d", &coluna);
	while (getchar() != '\n');
	if (linha < 1 || linha > 5 || coluna < 1 || coluna > 6) {
	printf("Linha ou coluna invalida!\n");
	} else {
		bool ocupado = false;
		if (escolha == 1) {
			ocupado = filme1[linha - 1][coluna - 1];
		} else if (escolha == 2) {
			ocupado = filme2[linha - 1][coluna - 1];
		} else {
			ocupado = filme3[linha - 1][coluna - 1];
		}
		if (!ocupado) {
		printf("Assento disponive!\n");
		assento_disp = 1;
		} else {
		printf("Assento ocupado! Por favor escolha um assento diferente.\n");
			}
		}
	}while (assento_disp != 1);
		do {
			printf("Favor insira seu nome:\n");
			scanf(" %99[^\n]", nome_cliente);
			do {
				printf("Seu nome é: %s - Está correto ?\n", nome_cliente);
				printf("1 - Sim\n");
				printf("2 - Não\n");
				scanf("%d", &correto);
				while (getchar() != '\n');
				} while (correto != 1 && correto != 2);
			} while (correto != 1);
			do {
				printf("Ingresso inteiro ou meia-entrada ?\n");
				printf("1 - Inteiro\n");
				printf("2 - Meia-entrada\n");
				scanf("%d", &entrada);
				while (getchar() != '\n');
			} while (entrada != 1 && entrada != 2);	
			do {
				printf("Gostaria de adicionar um delicioso combo de pipoca e refrigerante por: R$ %.2f ?\n", combo);
				printf("1 - Sim\n");
				printf("2 - Não\n");
				scanf("%d", &adc_combo);
				while (getchar() != '\n');
			} while (adc_combo != 1 && adc_combo != 2);
					valor_total = calcularTotal(preco_compra, entrada, adc_combo);
			do {
				printf("Seu total é: %.2f\n", valor_total);
				printf("Confimar pagamento ?\n");
				printf("1 - Sim\n");
				printf("2 - Não\n");
				scanf("%d", &confirmar_pagamento);
				while (getchar() != '\n');
			if (confirmar_pagamento == 1){
				if (escolha == 1) {
					filme1[linha - 1][coluna - 1] = true;
          		} else if (escolha == 2) {
            	    filme2[linha - 1][coluna - 1] = true;
            	} else {
             	    filme3[linha - 1][coluna - 1] = true;
            	}
			int idx = contadores[0] - 1;
			cupom_fiscal[idx] = adc_combo + (entrada * 10) + (escolha * 100) + (linha * 1000) + (coluna * 10000) + (endereco_nome * 1000000);
			strcpy (clientes[idx], nome_cliente);
			contadores[1]++;
			valores[0] += valor_total;
			if(adc_combo==1){
				contadores[3]++;
			}
			if(entrada==1){
				contadores[2]++;
			}
			printf("Compra realizada! Seu numero de cupom fiscal é: %d\n\n", contadores[0]);
			contadores[0]++;		
			} else if (confirmar_pagamento == 2){ 
			printf("Retornando...\n");
			return;
		} else {
			printf("Escolha invalida!\n");
		}
	} while (confirmar_pagamento != 1 && confirmar_pagamento != 2);
}
void busca( bool filme1[5][6], bool filme2[5][6], bool filme3[5][6], char clientes[100][100], int cupom_fiscal[100], int contadores[4], float valores[2] ) {
	int desejaComprar = 0, dispo = 0;
	bool sair = false;
			printf("Filmes disponíveis:\n");
			printf("1 - %s\n", nome1);
			printf("2 - %s\n", nome2);
			printf("3 - %s\n", nome3);
			scanf("%d", &dispo);
			while (getchar() != '\n');
			do {
				if(dispo == 1) {
              		printf("*** %s\n", nome1);
              		printf("- Sessão as %s\n", horario1);
              		printf("- Valor inteiro: R$ %.2f\n", preco1);
              		printf("- Valor meia: R$ %.2f\n", preco1/2);
            	} else if(dispo == 2) {
            		printf("*** %s\n", nome2);
            		printf("- Sessão as %s\n", horario2);
              		printf("- Valor inteiro: R$ %.2f\n", preco2);
              		printf("- Valor meia: R$ %.2f\n", preco2/2);
            	} else if(dispo == 3) {
            	    printf("*** %s\n", nome3);
            	    printf("- Sessão as %s\n", horario3);
              		printf("- Valor inteiro: R$ %.2f\n", preco3);
              		printf("- Valor meia: R$ %.2f\n", preco3/2);
           		} else {
               		printf("Escolha inválida!\n");
               		break;
            	}
            	if(dispo >= 1 && dispo <= 3) {
            		printf("\n");
            		printf("Deseja consultar disponibilidade ou comprar um assento ?\n");
            		printf("1 - Consultar disponibilidade\n");
            		printf("2 - Comprar assento\n");
            		printf("3 - Voltar\n");
            		scanf("%d", &desejaComprar);
            		while (getchar() != '\n');
            	if(desejaComprar == 1) {
            			if (dispo == 1) {
              		  	consultar(filme1, nome1);
            		} else if (dispo == 2) {
            		    consultar(filme2, nome2);
            		} else {
            		    consultar(filme3, nome3);
           			}
				} else if (desejaComprar == 2){ 
					compra(filme1, filme2, filme3, clientes, cupom_fiscal, contadores, valores);
					sair = true;
				} else if (desejaComprar == 3){
					printf("Retornando...\n\n");
					sair = true;
				} else {
					printf("Escolha invalida!\n\n");
					break;
			}
		}
	} while (!sair);
}
void bilhete(int qual_bilhete, char clientes[100][100], int cupom_fiscal[100]) {
	float valor_pago = 0;
	int extrair = cupom_fiscal[qual_bilhete - 1];
	int adc_combo = extrair % 10;
	int entrada = (extrair / 10) %10;
	int escolha = (extrair / 100) %10;
	int linha = (extrair / 1000) %10;
	int	coluna = (extrair / 10000) %10;
	int cancelado = (extrair / 100000) %10;
	
	printf("\nAqui estão as informações de seu bilhete:\n\n");
	printf("-----------------------------------------------------\n");
	printf("Bilhete numero: %d\n", qual_bilhete);
	printf("Nome: %s\n", clientes[qual_bilhete - 1]);
	
	if (escolha == 1) {
		printf("Filme: %s\nSessão as: %s\n", nome1, horario1);
		valor_pago = preco1;
	} else if (escolha == 2){
		printf("Filme: %s\nSessão as: %s\n", nome2, horario2);
		valor_pago = preco2;
	} else {
		printf("Filme: %s\nSessão as: %s\n", nome3, horario3);
		valor_pago = preco3;
	}
	if (entrada == 1) {
		printf("Ingresso: Inteira\n");
	} else {
		printf("Ingresso: Meia-Entrada\n");
		valor_pago /= 2.0;
	}
	printf("Assento: Linha %d | Coluna %d\n", linha, coluna);
	if (adc_combo == 1) {
		printf("Combo de Pipoca e Refrigerante incluso\n");
		valor_pago += combo;
	} else {
		printf("Combo de Pipoca e Refrigerante não incluso :(\n");
	}
		printf("Total: R$ %.2f\n", valor_pago);
	if (cancelado == 1){
		printf("(BILHETE CANCELADO!)\n");
	}	
		printf("-----------------------------------------------------\n\n");
}
void cancelar( int qual_bilhete, bool filme1[5][6], bool filme2[5][6], bool filme3[5][6], char clientes[100][100], int cupom_fiscal[100], int contadores[4], float valores[2] ) {
		int cancelamento = 0;	
		do {
			bilhete(qual_bilhete, clientes, cupom_fiscal);
			printf("Deseja cancelar e realizar o reembolso de seu bilhete ?\n");
			printf("1 - Sim\n");
			printf("2 - Não\n");
			scanf("%d", &cancelamento);
			while (getchar() != '\n');
			if (cancelamento == 1) {
				
				int extrair = cupom_fiscal[qual_bilhete - 1];
				float preco_compra = 0;
				int adc_combo = extrair %10;
				int entrada = (extrair / 10) %10;
				int escolha = (extrair / 100) %10;
				int linha = (extrair / 1000) %10;
				int coluna = (extrair / 10000) %10;
				cupom_fiscal[qual_bilhete -1] += (cancelamento * 100000);
					if (escolha == 1) {
 		 			    preco_compra = preco1;
						filme1[linha - 1][coluna - 1] = false;
					} else if (escolha == 2) {
    					preco_compra = preco2;
    					filme2[linha - 1][coluna - 1] = false;
					} else {
   						preco_compra = preco3;
   						filme3[linha - 1][coluna - 1] = false;
					}
					if (entrada == 2) {
						preco_compra /= 2.0;
					} else {
						contadores[2]--;
					}
					if (adc_combo == 1) {
						preco_compra += combo;
						contadores[3]--;
					}
					valores[0] -= preco_compra;
					if (valores[0] < 0.01) valores[0] = 0;
					valores[1] += preco_compra;
					contadores[1]--;
					printf("Bilhete cancelado e reembolso entregue!\n");
				
			} else if (cancelamento ==2){
				
				printf("Retornando...\n");
				return;
				
			} else {
			printf("Opção invalida!");
			}
	} while (cancelamento != 2 && cancelamento != 1);
}
void relatorio( int contadores[4], float valores[2] ) {
	int num_cupom = contadores[0];
    int ingresso_ativo = contadores[1];
    int inteiras_vendidas = contadores[2];
    int combos_vendidos = contadores[3];
    float valor_liquido = valores[0];
    float valor_reembolsado = valores[1];
    float valor_bruto = valor_liquido + valor_reembolsado;
    int reembolsos = (num_cupom - 1) - ingresso_ativo;
    int meias = ingresso_ativo - inteiras_vendidas;
    float valor_combos = combos_vendidos * combo;
    float valor_ingressos = valor_liquido - valor_combos;
    if (valor_ingressos < 0.01) {
		valor_ingressos = 0;
    }
	printf("Relatório geral de vendas: \n\n");	
	printf("Ingressos ativos vendidos: %d\n", ingresso_ativo);
	printf("Ingressos inteiros: %d\n", inteiras_vendidas);
	printf("Ingressos Meia-Entrada: %d\n", meias);
	printf("Combos vendidos: %d\n", combos_vendidos);
	printf("Quantidade de bilhetes cancelados: %d\n", reembolsos);
	printf("Valor total arrecadado com ingressos: %.2f\n", valor_ingressos);
	printf("Valor total arrecadado com combos: %.2f\n", valor_combos);
	printf("Valor bruto arrecadado: %.2f\n", valor_bruto);
	printf("Valor total de reembolsos realizados: %.2f\n", valor_reembolsado);
	printf("Valor total arrecadado: %.2f\n", valor_liquido);
}
int main(){	
		SetConsoleOutputCP(CP_UTF8);
    	SetConsoleCP(CP_UTF8);
		setlocale(LC_ALL, "pt-BR.UTF-8");
		
		bool filme1[5][6] = {false};
   		bool filme2[5][6] = {false};
    	bool filme3[5][6] = {false};
    	char clientes[100][100] = {""};
    	int cupom_fiscal[100] = {0};
    	int contadores[4] = {1, 0, 0, 0};
    	float valores[2] = {0.0, 0.0};
    	int escolha = 0, filme = 0;
	do {
		int qual_bilhete = 0, extrair = 0, cancelado = 0;	
		escolha = exibirMenu();
			
			switch (escolha) {
				
 		case 1:
		 	busca(filme1, filme2, filme3, clientes, cupom_fiscal, contadores, valores);	
		 	break;
		 	
		case 2:
			printf("Escolha a sessão que deseja consultar:\n");
			printf("1 - %s - Sessão as %s\n", nome1, horario1);
			printf("2 - %s - Sessão as %s\n", nome2, horario2);
			printf("3 - %s - Sessão as %s\n", nome3, horario3);
			scanf("%d", &filme);
			while (getchar() != '\n');
			printf("\n");
				if (filme == 1) {
              	  	consultar(filme1, nome1);
            	} else if (filme == 2) {
            	    consultar(filme2, nome2);
            	} else if (filme == 3) {
            	    consultar(filme3, nome3);
           		} else {
               		printf("Escolha inválida!\n\n");
            	}
            	break;
            
		case 3:
			compra(filme1, filme2, filme3, clientes, cupom_fiscal, contadores, valores);
			break;
			
		case 4:
			printf("Informe o numero de seu bilhete:\n");
			scanf("%d", &qual_bilhete);
			while (getchar() != '\n');
				if (qual_bilhete < 1 || qual_bilhete >= contadores[0] || cupom_fiscal[qual_bilhete - 1] == 0) {
  		    printf("Bilhete não encontrado!\n\n");
				} else {
			bilhete(qual_bilhete, clientes, cupom_fiscal);
			}
			break;
			
		case 5:
			printf("Informe o numero de seu bilhete:\n");
			scanf("%d", &qual_bilhete);
			while (getchar() != '\n');
				if (qual_bilhete < 1 || qual_bilhete >= contadores[0] || cupom_fiscal[qual_bilhete - 1] == 0) {
    	    printf("Bilhete não encontrado!\n\n");
				} else {
			extrair = cupom_fiscal[qual_bilhete - 1];
			cancelado = (extrair / 100000) %10;
				if (cancelado == 1){
			printf("Esse bilhete já foi cancelado!\n");
				} else {	
			cancelar(qual_bilhete, filme1, filme2, filme3, clientes, cupom_fiscal, contadores, valores);
				}
			}
			break;
		
		case 6:
			relatorio(contadores, valores);
			break;
			
		case 7:
			relatorio(contadores, valores) ;
			printf("Saindo...");
			break;
			
		default:
			printf("Escolha invalida!\n\n");
		}
	}while (escolha !=7);

	return 0;
}
