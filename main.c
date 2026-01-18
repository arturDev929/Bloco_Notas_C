#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cadastro();

int login();

int blocoNotas();

int inicio(){
    int opcao;
    printf("#================================================#");
    printf("\n#              BEM VINDO AO SISTEMA              #\n");
    printf("#================================================#\n");
    printf("1 - Cadastro\n");
    printf("2 - Login\n");
    printf("3 - Sair\n");
    printf("#================================================#\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    switch (opcao){
        case 1:
            cadastro();
            break;
        case 2:
            login();
            break;
        case 3:
            printf("Saindo do sistema...\n");
            exit(0);
            break;
        default:
            printf("Opcao invalida! Tente novamente.\n");
            inicio();
            break;
    }
}

int cadastro(){
    char nome[100];
    char email[100];
    char senha[100];
    char confirmaSenha[100];

    FILE *arquivo;
    arquivo = fopen("usuarios.txt","a");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }

    printf("#================================================#");
    printf("\n#                  CADASTRO                       #\n");
    printf("#================================================#\n");

    printf("Nome: ");
    fgetc(stdin);
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0'; 
    
    printf("Email: ");
    scanf("%s", email);
    
    printf("Senha: ");
    scanf("%s", senha);
    
    printf("Confirme a Senha: ");
    scanf("%s", confirmaSenha);

    printf("#================================================#");

    if(strlen(nome)<3 || strlen(email)<14 || strlen(senha)<5){
        printf("\nDados invalidos! Tente novamente.\n");
        cadastro();
    }
    else if (strcmp(senha, confirmaSenha) == 0){
        printf("\nCadastro realizado com sucesso!\n");
        fprintf(arquivo, "Nome: %s Email: %s Senha: %s\n", nome, email, senha);
        fclose(arquivo);
        inicio();
    } else {
        printf("\nAs senhas nao coincidem! Tente novamente.\n");
        cadastro();
    }
    
    return 0;
}

int login(){
    char email[100];
    char senha[100];
    printf("#================================================#");
    printf("\n#                    LOGIN                       #\n");
    printf("#================================================#\n");
    printf("Email: ");
    scanf("%s", email);
    printf("Senha: ");
    scanf("%s", senha);
    printf("#================================================#");

    FILE *arquivo;
    char linha[300];
    int encontrado = 0;
    arquivo = fopen("usuarios.txt","r");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }
    while(fgets(linha, sizeof(linha), arquivo)){
        if(strstr(linha, email) != NULL && strstr(linha, senha) != NULL){
            encontrado = 1;
            break;
        }
    }
    if(encontrado){
        printf("\nLogin realizado com sucesso!\n");
        blocoNotas();
    } else {
        printf("\nEmail ou senha incorretos!\n");
        inicio();
    }
    fclose(arquivo);
}

int blocoNotas(){
    int opcao;
    printf("#================================================#");
    printf("\n#                BLOCO DE NOTAS                   #\n");
    printf("#================================================#\n");
    printf("Bem vindo ao seu bloco de notas!\n");
    printf("1- Adicionar\n");
    printf("2- Visualizar\n");
    printf("3- Terminar Sessao\n");
    printf("#================================================#\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    FILE *arquivo;
    arquivo = fopen("notas.txt","a");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }
    switch (opcao){
        case 1:
            {
                char nota[500];
                printf("Digite sua nota: ");
                fgetc(stdin);
                fgets(nota, sizeof(nota), stdin);
                nota[strcspn(nota, "\n")] = '\0'; 
                if(strlen(nota)<1){
                    printf("Nota invalida! Tente novamente.\n");
                    blocoNotas();
                } else {
                    fprintf(arquivo, "%s\n", nota);
                    printf("Nota adicionada com sucesso!\n");
                    fclose(arquivo);
                    blocoNotas();
                }
            }
            break;
        case 2:
            {
                char linha[500];
                FILE *leitura;
                leitura = fopen("notas.txt","r");
                if(leitura == NULL){
                    printf("Erro ao abrir o arquivo!\n");
                    return 1;
                }
                if(feof(leitura)){
                    printf("Nenhuma nota encontrada!\n");
                    blocoNotas();
                } else {
                    printf("#================= SUAS NOTAS ===================#\n");
                    while(fgets(linha, sizeof(linha), leitura)){
                        printf("=>%s\n", linha);
                    }
                    printf("#================================================#\n");
                    fclose(leitura);
                    blocoNotas();
                }
            }
        
            break;
        case 3:
            printf("Terminando sessao...\n");
            inicio();
            break;
        default:
            printf("Opcao invalida! Tente novamente.\n");
            blocoNotas();
            break;
    }
    return 0;
}

int main() {
    inicio();
    return 0;
}
// gcc -o meu_programa main.c -std=c17
// meu_programa.exe  