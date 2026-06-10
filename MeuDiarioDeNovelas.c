#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<locale.h>
int main(){

	setlocale(LC_ALL,".UTF-8");
	
	FILE *cadastro;
	FILE *novelas;
	FILE *qtds;
	
	const int TAM = 30, LET = 800, TELE = 11;
	int notaNovela, repe = 1, opcao, qtdC = 0, qtdF = 0, qtdM = 0, qtdE = 0,qtdD = 0, qtdS = 0, qtdTotal = 0, notaProcura, i;
	char nomeNovela[TAM], nomeUsuario[TAM], leitura[LET], telefone[TELE];
	char generoNovela, cont, *sups;
	char nome[TAM];
	int dataNas, cep;
	int percC  = 0, percF  = 0, percM = 0, percE  = 0, percD = 0, percS = 0;
	
	printf("-----------------------------------------------------------------\n");
	printf("--------------------APP MEU DIÁRIO DE NOVELAS-------------------\n");
	printf("-----------------------------------------------------------------\n");
	
	cadastro = fopen("cadastro.txt","r");
	novelas = fopen("novelas.txt","r");
	qtds = fopen("qtds.txt","r");
	if(cadastro == NULL){
		printf("Erro, nao foi possivel abrir o arquivo CADASTRO\n");
		return 1;
	}
	if(novelas == NULL){
		printf("Erro, nao foi possivel abrir o arquivo NOVELAS\n");
		return 1;
	}
	if(qtds == NULL){
		printf("Erro, nao foi possivel abrir o arquivo QTANTIDADES\n");
		return 1;
	}
	fclose(cadastro);
	fclose(novelas);
	fclose(qtds);
	
	
	while(opcao!=0){
		printf("-----------------------------------------------------------------\n");
		printf("\nESCOLHA QUAL O PRÓXIMO PASSO NO MENU:\n1. Realizar cadastro do usuário;\n2. Realizar avaliação de NOVELAS(no máximo 10 avaliações);\n3. Impressão dos daos do usuário.\n4. Lista de Avaliações de NOVELAS (até então registradas);\n5. Optar por Sugestão de Filme;\n0. Sair do APP;\nEscolha: ");
		scanf("%d",&opcao);
		switch(opcao){
			case 1:
				cadastro = fopen("cadastro.txt","a");
				printf("\n------------REALIZAÇÃO dO CADASTRO DO USUÁRIO 60+ ------------\n");
				printf("Nome: ");
				fflush(stdin);
				scanf("%[^\n]",&nomeUsuario);
				fprintf(cadastro,"Nome do Usuário: %s\n",nomeUsuario);
				printf("Data de nascimento(DD/MM/AAAA): ");
				scanf("%d",&dataNas);
				fprintf(cadastro,"Data de Nascimento: %d\n",dataNas);
				printf("CEP(8 Digítos): ");
				scanf("%d",&cep);
				fprintf(cadastro,"CEP do Usuário: %d\n",cep);
				printf("Telefone(DD912345678): ");
				fflush(stdin);
				scanf("%[^\n]",&telefone);
				fprintf(cadastro,"Telefone do Usuário: %s\n\n",telefone);
				printf("\n");
				fclose(cadastro);
				break;
			case 2: 
				novelas = fopen("novelas.txt","a");
				printf("\n------------REALIZAÇÃO DAS AVALIAÇÕES DE NOVELAS--------------\n");
				do{
					if(repe<=10){
						printf("\nDigite o nome da %d novela: ",repe);
						fflush(stdin);
						scanf("%[^\n]s",&nomeNovela);
						fprintf(novelas,"Nome da Novela %d: %s\n",repe,nomeNovela);
						printf("Digite qual o gênero cinematográfico da novela %d:\nC - Cómedia Romântica;\nF - Fantasia;\nM - Mistério/Suspense;\nE - Época;\nD - Drama Adolescente;\nS - Sertanejo/Cangaço;\nEscolha: ",repe);
						fflush(stdin);
						scanf("%c",&generoNovela);
						while((toupper(generoNovela)!='C')&&(toupper(generoNovela)!='F')&&(toupper(generoNovela)!='M')&&(toupper(generoNovela)!='E')&&(toupper(generoNovela)!='D')&&(toupper(generoNovela)!='S')){
							printf("\nOPÇÃO DE GÊNERO CINEMATOGRÁFICO INVÁLIDO!\nDigite novamente qual o gênero cinematográfico da novela:\nC - Cómedia Romântica;\nF - Fantasia;\nM - Mistério/Suspense;\nE - Época;\nD - Drama Adolescente;\nS - Sertanejo/Cangaço;\nEscolha: ");
							fflush(stdin);
							scanf("%c",&generoNovela);
						}
						fprintf(novelas,"Gênero Cinematrográfico da Novela %d: %c\n",repe, generoNovela);
						printf("Digite a nota que você dá para a novela %d, de 0 a 5 : ", repe);
						scanf("%d",&notaNovela);
						while((notaNovela<0)||(notaNovela>5)){
							printf("\nOPÇÃO DE NOTA INVÁLIDA! Digite uma nota entre 0 e 5: ");
							scanf("%d",&notaNovela);
						}
						fprintf(novelas,"Nota da Novela %d: %d\n",repe,notaNovela);
						qtds = fopen("qtds.txt","a");
						if(toupper(generoNovela)=='C'){
							qtdC++;
							fprintf(qtds,"Quantidade de Gênero C : %d\n",qtdC);
						}
						else if(toupper(generoNovela)=='F'){
							qtdF++;
							fprintf(qtds,"Quantidade de Gênero F : %d\n",qtdF);
						}
						else if(toupper(generoNovela)=='M'){
							qtdM++;
							fprintf(qtds,"Quantidade de Gênero M : %d\n",qtdM);
						}
						else if(toupper(generoNovela)=='E'){
							qtdE++;
							fprintf(qtds,"Quantidade de Gênero E : %d\n",qtdE);
						}
						else if(toupper(generoNovela)=='D'){
							qtdD++;
							fprintf(qtds,"Quantidade de Gênero D : %d\n",qtdD);
						}
						else if(toupper(generoNovela)=='S'){
							qtdS++;
							fprintf(qtds,"Quantidade de Gênero S : %d\n",qtdS);
						}
						repe++;
						printf("\nQuer realizar mais uma avalição? S - Sim ou N - Não: ");
						fflush(stdin);
						scanf("%c",&cont);
					}
					else{
						printf("\nMÁXIMO DE AVALLIAÇÕES POSSÍVEIS!");
						printf("\nQuer tentar novamnete a avalição? S - Sim ou N - Não: ");
						fflush(stdin);
						scanf("%c",&cont);
					}
				}while(toupper(cont)=='S');
				fprintf(qtds,"Quantidade TOTAL Gênero: %d\n",qtdTotal);
				fclose(qtds);
				fclose(novelas); 
				break;
			case 3:
				cadastro = fopen("cadastro.txt","r");
				printf("\n------------------DADOS DE CADASTRO DO USUÁRIO------------------\n");
				while(fgets(leitura, LET, cadastro) != NULL){
					printf("%s",leitura);
				}
				fclose(cadastro);
				break;
			case 4:
				novelas = fopen("novelas.txt","r");
				printf("\n----------------------AVALIAÇÕES DO USUÁRIO---------------------\n");
				while(fgets(leitura, LET, novelas) != NULL){
					printf("%s",leitura);
				}
				fclose(novelas);
				break;
			case 5:
			printf("\n-------RECOMENDAÇÃO DE FILME E SÉRIE BASEADO NAS AVALIAÇÕES-----\n");
			qtds = fopen("qtds.txt","a");
				if(repe==11){
					while(fgets(leitura,LET,qtds)!=NULL){
						sscanf(leitura,"%d %d %d %d %d %d", &qtdC, &qtdF, &qtdM, &qtdE, &qtdD, &qtdS);
					}
					percC = (qtdC*100)/10;
					fprintf(qtds,"Percentagem do Gênero C : %d\n",percC);
					percF = (qtdF*100)/10;
					fprintf(qtds,"Percentagem de Gênero F : %d\n",percF);
					percM = (qtdM*100)/10;
					fprintf(qtds,"Percentagem de Gênero M : %d\n",percM);
					percE = (qtdE*100)/10;
					fprintf(qtds,"Percentagem de Gênero E : %d\n",percE);
					percD = (qtdD*100)/10;
					fprintf(qtds,"Percentagem de Gênero D : %d\n",percD);
					percS = (qtdS*100)/10;
					fprintf(qtds,"Percentagem de Gênero S : %d\n",percS);
					if(percC>=60){
						printf("\nRecomendação de Filme de Cómedia Romântica: \"O Melhor Amigo da Noiva\".");
						printf("\nRecomendação de Série de Cómedia Romântica: \"Amor da Minha Vida\".");
						printf("\n\n");
					}
					else if(percF>=60){
						printf("\nRecomendação de Filme de Fantasia: \"O Lar das Crianças Peculiares\".");
						printf("\nRecomendação de Série de Fantasia: \"The SandMan(Homem-Areia)\".");
						printf("\n\n");
					}
					else if(percM>=60){
						printf("\nRecomendação de Filme de Mistério/Suspense: \"Entre Facas e Segredos\".");
						printf("\nRecomendação de Série de Mistério/Suspense: \"Você(You)\".");
						printf("\n\n");
					}
					else if(percE>=60){
						printf("\nRecomendação de Filme de Época: \"A Favorita\".");
						printf("\nRecomendação de Série de Época: \"Bridgerton\".");
						printf("\n\n");
					}
					else if(percD>=60){
						printf("\nRecomendação de Filme de Drama Adolescente: \"Sol da Meia Noite\".");
						printf("\nRecomendação de Série de Drama Adolescente: \"Ginny e Georgia\".");
						printf("\n\n");
					}
					else if(percS>=60){
						printf("\nRecomendação de Filme de Sertanejo/Cangaço: \"Assassino da Lua das Flores\".");
						printf("\nRecomendação de Série de Sertanejo/Cangaço: \"YellowStone\".");
						printf("\n\n");
					}
					else{
						printf("\nRecomendação de Filme de Populares: \"Amores Materialistas\".");
						printf("\nRecomendação de Série de Populares: \"Beleza Fatal\".");
						printf("\n\n");
					}
					fclose(qtds);
				}
				else{
					printf("\nQuantidade de Avaliações insuficientes para realizar recomendação!\nDeve-se realizar 10 avaliações para selecionar a recomendação!\n\n");
				}
				break;
			case 0:
				printf("---------------SAIU DO APP MEU DIÁRIO DE NOVELAS!---------------\n\n");
				opcao = 0;
				break;
			default:
				printf("ERRO!");
				printf("\n\n");
		}
	}
	printf("-----------------------------------------------------------------\n");
	printf("--------------------APP MEU DIÁRIO DE NOVELAS-------------------\n");
	printf("-----------------------------------------------------------------\n");
	return 0;
}