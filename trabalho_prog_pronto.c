#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define tam 30
#define t 80

typedef char string[tam];

struct livros {
    string titulo;
    string editora;
    string autor;
    string autor2;
    string autor3;
    string local_publi;
    string palavras_chave;
    int quantidade;
    int paginas;
    int edicao;
    int ano_publi;
    int status; // 1 para locado (quantidade de locacoes), 0 para disponivel.
    int baixa; // 0 disponivel, 1 para apagado
    struct livros *prox;
};

struct usuarios {
    string nome;
    string endereco;
    string email;
    string status;
    int telefone;
    int cracha;
    int id;
    struct usuarios *prox;

};

struct emprestimos {
    int id_usuario;
    string titulo_livro;
    int qtd_dias;
    int atv; // ativo ou inativo
    struct emprestimos *prox;

};

// FUNCOES

int menu_relatorios();

struct livros *criar_novo_livro();
void inserir_livro_lista(struct livros **lista_livros, struct livros *novo);

struct usuarios *criar_novo_usuario();
void inserir_usuario_lista(struct usuarios **lista_usuarios, struct usuarios *novo);

struct emprestimos *novo_emprestismo(struct usuarios *cliente, struct livros *livro, int dias);
void inserir_emprestimo_lista(struct emprestimos **lista_emp, struct emprestimos *novo);


void mostrar_livros(struct livros *lista);
void mostrar_usuarios(struct usuarios *lista);
void mostrar_emprestimos(struct emprestimos *lista);
void mostrar_pendencias(struct emprestimos *lista);

struct livros *retornar_livro_titulo(string p_titulo, struct livros *lista);
struct livros *retornar_livro_pchave(string p_titulo, struct livros *lista);
struct livros *retornar_livro_pautor(string p_titulo, struct livros *lista);
struct usuarios *retornar_usuario_pnome(string p_titulo, struct usuarios *lista);
struct emprestimos *retornar_emprestimo_pnome(string p_titulo, struct emprestimos *lista);

void faixa_ano(int ano1, int ano2, struct livros *lista);

void mostrar_usuario_retornado(struct usuarios *lista);
void mostrar_livro_retornado(struct livros *lista);
void dar_baixa(struct livros *lista);

void retirar_enter_string(string str);
void formatar_maiuscula(string str);

// Gera��o de arquivos
void exportar_dados_usuarios_arquivo_texto(string nome_arq, struct usuarios *lista);
void exportar_dados_livros_arquivo_texto(string nome_arq, struct livros *lista);
void exportar_dados_emp_arquivo_texto(string nome_arq, struct emprestimos *lista);

void salvar_dados_livros_arquivo_binario(string nome, struct livros *lista);
void salvar_dados_usuarios_arquivo_binario(string nome, struct usuarios *lista);
void salvar_dados_emp_arquivo_binario(string nome, struct emprestimos *lista);
void exportar_dados_pendencias_arquivo_texto(string nome_arq, struct emprestimos *lista);
void exportar_dados_faixaano_arquivo_texto(string nome_arq, struct livros *lista, int ano1, int ano2);



// leitura de dados
void importar_usuarios_arquivo_texto(string nome_arq, struct usuarios **lista);
void importar_livros_arquivo_texto(string nome_arq, struct usuarios **lista);
void importar_emp_arquivo_texto(string nome_arq, struct usuarios **lista);

void ler_dados_usuarios_arquivo_binario(string nome, struct usuarios **lista);
void ler_dados_livros_arquivo_binario(string nome, struct livros **lista);
void ler_dados_emp_arquivo_binario(string nome, struct emprestimos **lista);

int main()
{
    int opcao, i, opcao2, ano1, ano2, qtd_dias;
    string p_titulo, nome;
    struct livros *lista_livros = NULL, *idx_livro = NULL, *temp_livro = NULL;
    struct emprestimos *lista_empretimos = NULL, *temp_emprestimos = NULL;
    struct usuarios *lista_usuarios = NULL, *idx_cliente = NULL, *temp_usuarios = NULL;


    printf("Importando dados ...\n");

    ler_dados_emp_arquivo_binario("emp.bin", &lista_empretimos);
    ler_dados_livros_arquivo_binario("livros.bin", &lista_livros);
    ler_dados_usuarios_arquivo_binario("usuarios.bin", &lista_usuarios);

    do {
            printf("\n1.Cadastro novos livros\n");

            printf("2.Cadastro novas pessoas\n");

            printf("3.Cadastro novo emprestimo de exemplares\n");

            printf("4.Cadastro nova devolucao de exemplares\n");

            printf("5.Baixa de exemplares\n");

            printf("6.Localizacao de exemplares por titulo, palavras-chave ou autor\n");

            printf("7.Localizacao de usuarios por nome\n");

            printf("8.Relatorios\n");

            printf("0.Sair do programa\n");

            printf("\nQual a sua opcao? ");

            scanf("%i", &opcao);
            getchar();

            switch (opcao) {
                case 1:
                        inserir_livro_lista(&lista_livros, criar_novo_livro());

                        break;

                case 2:
                        inserir_usuario_lista(&lista_usuarios, criar_novo_usuario());

                        break;

                case 3:
                        printf ("\nQual o titulo do livro que vc quer alugar?\n");
                        fgets(p_titulo, tam, stdin);
                        retirar_enter_string(p_titulo);
                        formatar_maiuscula(p_titulo);

                        idx_livro = retornar_livro_titulo(p_titulo, lista_livros);

                        if (idx_livro == NULL || idx_livro->baixa == 1) {
                            printf ("\nLivro nao existe!\n");
                        }
                        else {
                            if (idx_livro->status == idx_livro->quantidade){
                                printf ("\nLivro ja esta locado!\n");
                            }
                            else {
                                printf ("\nQual o nome do cliente?\n");
                                fgets (nome, tam, stdin);
                                retirar_enter_string(nome);
                                formatar_maiuscula(nome);


                                idx_cliente = retornar_usuario_pnome(nome, lista_usuarios);

                                if (idx_cliente == NULL){
                                    printf ("\nCliente nao existe!\n");
                                }
                                else {
                                    printf ("\nQual o dia que retirou o livro?\n");
                                    scanf ("%i", &qtd_dias);

                                    inserir_emprestimo_lista(&lista_empretimos, novo_emprestismo(idx_cliente, idx_livro, qtd_dias));

                                    printf ("Locado com sucesso!");
                                }
                            }
                        }

                        break;

                case 4:
                        printf ("\nQual o titulo do livro que vc quer devolver?\n");
                        fgets(p_titulo, tam, stdin);
                        retirar_enter_string(p_titulo);
                        formatar_maiuscula(p_titulo);

                        idx_livro = retornar_livro_titulo(p_titulo, lista_livros);

                        if (idx_livro == NULL) {
                            printf ("\nLivro nao existe!\n");
                        }

                        else {
                            printf ("\nQual o nome do cliente? \n");
                            fgets (nome, tam, stdin);
                            retirar_enter_string(nome);
                            formatar_maiuscula(nome);

                            idx_cliente = retornar_usuario_pnome(nome, lista_usuarios);

                            if (idx_cliente == NULL){
                                printf ("\nCliente nao existe!\n");
                            }

                            else {
                                temp_emprestimos = retornar_emprestimo_pnome(p_titulo, lista_empretimos);
                                temp_livro = retornar_livro_titulo(p_titulo, lista_livros);

                                temp_emprestimos->atv = 1; // inativo (retornado)
                                temp_livro++;
                                temp_livro->status -= 1; // disponivel

                                printf ("\nDevolucao realizada com sucesso!");

                            }
                        }

                        break;

                case 5: printf("\nBaixa de exemplares: \n");

                        printf ("Qual o livro que voce quer dar baixa? \n");
                        fgets(p_titulo, tam, stdin);
                        retirar_enter_string(p_titulo);
                        formatar_maiuscula(p_titulo);

                        temp_livro = retornar_livro_titulo(p_titulo, lista_livros);
                        if (temp_livro == NULL){
                            printf ("\nLivro nao existe!");
                        }
                        else {
                            dar_baixa(temp_livro);
                            printf ("\nBaixa concluida com sucesso! \n");
                        }

                        break;

                case 6: do {
                            printf ("\n1.Localizar por titulo\n");

                            printf ("2.Localizar por palavra-chave\n");

                            printf ("3.Localizar por autor\n");

                            printf ("0.Sair\n");

                            scanf ("%i", &opcao2);

                                switch (opcao2){

                                    case 1: getchar();
                                            printf ("\nDigite o titulo: \n");
                                            fgets (p_titulo, tam, stdin);
                                            retirar_enter_string(p_titulo);
                                            formatar_maiuscula(p_titulo);

                                            temp_livro = retornar_livro_titulo(p_titulo, lista_livros);
                                            if (temp_livro == NULL){
                                                printf ("\nLivro nao encontrado!");
                                            }
                                            else {
                                                printf ("\nLivro nao encontrado!");
                                                mostrar_livro_retornado(temp_livro);
                                            }

                                            break;

                                            case 2: getchar();
                                            printf ("\nDigite uma palavra-chave: \n");
                                            fgets (p_titulo, tam, stdin);
                                            retirar_enter_string(p_titulo);
                                            formatar_maiuscula(p_titulo);

                                            temp_livro = retornar_livro_pchave(p_titulo, lista_livros);
                                            if (temp_livro != NULL){
                                            mostrar_livro_retornado(temp_livro);
                                            }
                                            else {
                                                printf ("\nLivro nao encontrado!");
                                            }


                                            break;

                                            case 3: getchar();
                                            printf ("\nDigite o nome de um autor: \n");
                                            fgets (p_titulo, tam, stdin);
                                            retirar_enter_string(p_titulo);
                                            formatar_maiuscula(p_titulo);

                                            temp_livro = retornar_livro_pautor(p_titulo, lista_livros);
                                            if (temp_livro != NULL){
                                            mostrar_livro_retornado(lista_livros);
                                            }
                                            else {
                                                printf ("\nLivro nao encontrado!");
                                            }


                                            break;
                                }
                            } while (opcao2 != 0);

                case 7: printf ("\nDigite o nome: \n");
                        fgets (p_titulo, tam, stdin);
                        retirar_enter_string(p_titulo);
                        formatar_maiuscula(p_titulo);

                        temp_usuarios = retornar_usuario_pnome(p_titulo, lista_usuarios);

                        if (temp_usuarios == NULL) {
                            printf ("Nao encontrado!");
                        }
                        else {
                            mostrar_usuario_retornado(temp_usuarios);
                        }


                        break;


                case 8: do {
                            printf ("\n1.Relatorio de acervo\n");

                            printf ("2.Relatorio de usuarios\n");

                            printf ("3.Relatorio de emprestimos\n");

                            printf ("4.Relatorio de pendencias\n");

                            printf ("5.Relatorio de livros editados em uma determinada faixa de ano\n");

                            printf ("0.Sair\n");

                            scanf ("%i", &opcao2);

                                switch (opcao2){
                                            case 1: getchar();
                                                    if ( menu_relatorios() == 2 ){
                                                        printf ("Qual o nome que vc quer botar no arquivo?\n");
                                                        fgets (p_titulo, tam, stdin);
                                                        retirar_enter_string(p_titulo);
                                                        exportar_dados_livros_arquivo_texto(p_titulo, lista_livros);
                                                        printf("Arquivo gerado!");

                                                    }
                                                    else {
                                                        printf ("\nAcervo: \n");
                                                        mostrar_livros(lista_livros);
                                                    }

                                            break;

                                            case 2: getchar();
                                                    if ( menu_relatorios() == 2 ){
                                                        printf ("Qual o nome que vc quer botar no arquivo?\n");
                                                        fgets (p_titulo, tam, stdin);
                                                        retirar_enter_string(p_titulo);
                                                        exportar_dados_usuarios_arquivo_texto(p_titulo, lista_usuarios);
                                                        printf("Arquivo gerado!");

                                                    }
                                                    else {
                                                        printf ("\nUsuarios: \n");
                                                        mostrar_usuarios(lista_usuarios);
                                                    }
                                            break;

                                            case 3: getchar();
                                                    if ( menu_relatorios() == 2 ){
                                                        printf ("Qual o nome que vc quer botar no arquivo?\n");
                                                        fgets (p_titulo, tam, stdin);
                                                        retirar_enter_string(p_titulo);
                                                        exportar_dados_emp_arquivo_texto(p_titulo, lista_empretimos);
                                                        printf("Arquivo gerado!");

                                                    }
                                                    else {
                                                        printf ("\nEmprestimos: \n");
                                                        mostrar_emprestimos(lista_empretimos);
                                                    }

                                            break;

                                            case 4: getchar();
                                                    if ( menu_relatorios() == 2 ){
                                                        printf ("Qual o nome que vc quer botar no arquivo?\n");
                                                        fgets (p_titulo, tam, stdin);
                                                        retirar_enter_string(p_titulo);
                                                        exportar_dados_pendencias_arquivo_texto(p_titulo, lista_empretimos);
                                                        printf("Arquivo gerado!");

                                                    }
                                                    else {
                                                        printf("\nPendencias: \n");
                                                        mostrar_pendencias(lista_empretimos);
                                                    }

                                            break;


                                            case 5: getchar();
                                                    printf ("\nDigite a faixa de ano(Ex. 2020 (enter) 2024): \n");
                                                    scanf("%i", &ano1);
                                                    scanf("%i", &ano2);

                                                    if ( menu_relatorios() == 2 ){
                                                        printf ("Qual o nome que vc quer botar no arquivo?\n");
                                                        fgets (p_titulo, tam, stdin);
                                                        retirar_enter_string(p_titulo);
                                                        exportar_dados_faixaano_arquivo_texto(p_titulo, lista_livros, ano1, ano2);
                                                        printf("Arquivo gerado!");

                                                    }
                                                    else {
                                                        faixa_ano(ano1, ano2, lista_livros);
                                                    }


                                                    break;


                                }

                            } while (opcao2 != 0);


                case 0:

                        printf("Salvando dados ...\n");

                        salvar_dados_emp_arquivo_binario("emp.bin", lista_empretimos);
                        salvar_dados_livros_arquivo_binario("livros.bin", lista_livros);
                        salvar_dados_usuarios_arquivo_binario("usuarios.bin", lista_usuarios);

                        printf("Tchauuu, dados salvos!!\n");


            }

    } while (opcao != 0);

    return 0;
}

int menu_relatorios()
{
    int opc;

    printf ("1. Mostrar na tela\n");
    printf ("2. Salvar em arq texto\n");

    scanf ("%i", &opc);
    getchar();

    return opc;

}

void mostrar_usuario_retornado(struct usuarios *lista)
{

    printf ("\nNome....: %s", lista->nome);

    printf ("\nEmail...: %s", lista->email);

    printf ("\nEndereco: %s", lista->endereco);

    printf ("\nStatus..: %s", lista->status);

    printf ("\nTelefone: %i", lista->telefone);

    printf ("\nCracha..: %i\n", lista->cracha);

}

struct usuarios *retornar_usuario_pnome(string p_titulo, struct usuarios *lista)
{

    while (lista){
        if ( strcmp(p_titulo, lista->nome) == 0){
            return lista;
        }
        lista = lista->prox;
    }
    return NULL;

}

struct livros *retornar_livro_pautor(string p_titulo, struct livros *lista)
{

    while(lista){
        if ( strcmp(p_titulo, lista->autor) == 0 || strcmp(p_titulo, lista->autor2) == 0 || strcmp(p_titulo, lista->autor3) == 0){
            return lista;
        }
        lista = lista->prox;
    }

    return NULL;

}

struct livros *retornar_livro_pchave(string p_titulo, struct livros *lista)
{

    while (lista) {
        if ( strcmp(p_titulo, lista->palavras_chave) == 0){
            return lista;
        }
        lista = lista->prox;
    }

    return NULL;


}

void mostrar_livro_retornado(struct livros *lista)
{

        if (lista->baixa == 0){

        printf ("\nTitulo.............: %s", lista->titulo);

        printf ("\nEditora............: %s", lista->editora);

        printf ("\nAutor 1............: %s", lista->autor);

        printf ("\nAutor 2............: %s", lista->autor2);

        printf ("\nAutor 3............: %s", lista->autor3);

        printf ("\nLocal da publicacao: %s", lista->local_publi);

        printf ("\nPalavras chave.....: %s", lista->palavras_chave);

        printf ("\nQuantidade.........: %i", lista->quantidade);

        printf ("\nPaginas............: %i", lista->paginas);

        printf ("\nEdicao.............: %i", lista->edicao);

        printf ("\nAno de publicacao..: %i", lista->ano_publi);

        printf ("\nStatus.............: %i", lista->status);

        }

}


struct livros *retornar_livro_titulo(string p_titulo, struct livros *lista)
{

    while (lista){
        if ( strcmp(p_titulo, lista->titulo) == 0){
            return lista;
        }
        lista = lista->prox;
    }

    return NULL;

}

void mostrar_livros(struct livros *lista)
{
    while (lista){
        if (lista->status != 5 && lista->baixa == 0){

        printf ("\nTitulo...................: %s\n", lista->titulo);

        printf ("Editora....................: %s\n", lista->editora);

        printf ("Autor......................: %s\n", lista->autor);

        printf ("Autor 2....................: %s\n", lista->autor2);

        printf ("Autor 3....................: %s\n", lista->autor3);

        printf ("Local da publicacao........: %s\n", lista->local_publi);

        printf ("Palavras chave.............: %s\n", lista->palavras_chave);

        printf ("Quantidade.................: %i\n", lista->quantidade);

        printf ("Paginas....................: %i\n", lista->paginas);

        printf ("Edicao.....................: %i\n", lista->edicao);

        printf ("Ano de publicacao..........: %i\n", lista->ano_publi);

        printf ("Quantidade de livros locados: %i\n", lista->status);
        }
        lista = lista->prox;
    }
}

void mostrar_usuarios(struct usuarios *lista)
{

    while (lista){

        printf ("\nNome....: %s", lista->nome);

        printf ("\nEmail...: %s", lista->email);

        printf ("\nEndereco: %s", lista->endereco);

        printf ("\nStatus..: %s", lista->status);

        printf ("\nTelefone: %i", lista->telefone);

        printf ("\nCracha..: %i\n", lista->cracha);

        lista = lista->prox;
    }

}

void mostrar_emprestimos(struct emprestimos *lista)
{

    while (lista) {
        if (lista->atv == 0){
        printf ("\n\nCracha do usuario.......................: %i", lista->id_usuario);

        printf ("\nTitulo do livro.........................: %s", lista->titulo_livro);

        printf ("\nQuantidade de dias......................: %i", lista->qtd_dias);

        printf ("\nJa foi devolvido(1 para sim, 0 para nao): %i", lista->atv);
        }
        lista = lista->prox;
    }
}


struct livros *criar_novo_livro()
{
    struct livros *novo = NULL;

    novo = (struct livros*)malloc(sizeof(struct livros));

    fflush(stdin);

    printf("Digite o titulo................................................: ");
    fgets(novo->titulo, tam, stdin);
    retirar_enter_string(novo->titulo);
    formatar_maiuscula(novo->titulo);

    printf("Digite a editora...............................................: ");
    fgets(novo->editora, tam, stdin);
    retirar_enter_string(novo->editora);
    formatar_maiuscula(novo->editora);

    printf("Digite o autor 1...............................................: ");
    fgets(novo->autor, tam, stdin);
    retirar_enter_string(novo->autor);
    formatar_maiuscula(novo->autor);

    printf("Digite o autor 2 (se nao tiver o segundo autor precione ENTER).: ");
    fgets(novo->autor2, tam, stdin);
    retirar_enter_string(novo->autor2);
    formatar_maiuscula(novo->autor2);

    printf("Digite o autor 3 (se nao tiver o terceiro autor precione ENTER): ");
    fgets(novo->autor3, tam, stdin);
    retirar_enter_string(novo->autor3);
    formatar_maiuscula(novo->autor3);

    printf("Digite o local da publicacao...................................: ");
    fgets(novo->local_publi, tam, stdin);
    retirar_enter_string(novo->local_publi);
    formatar_maiuscula(novo->local_publi);

    printf("Digite uma paravra chave.......................................: ");
    fgets(novo->palavras_chave, tam, stdin);
    retirar_enter_string(novo->palavras_chave);
    formatar_maiuscula(novo->palavras_chave);

    printf("Digite a quantidade de exemplares..............................: ");
    scanf("%i", &novo->quantidade);

    printf("Digite a quantidade de paginas.................................: ");
    scanf("%i", &novo->paginas);

    printf("Digite a edicao................................................: ");
    scanf("%i", &novo->edicao);

    printf("Digite o ano de publicacao.....................................: ");
    scanf("%i", &novo->ano_publi);

    novo->status = 0;
    novo->baixa = 0;
    novo->prox = NULL;

    return novo;
};

struct usuarios *criar_novo_usuario()
{
    struct usuarios *novo = NULL;

    novo = (struct usuarios*)malloc(sizeof(struct usuarios));

    printf("Digite o nome.........................: ");
    fgets(novo->nome, tam, stdin);
    retirar_enter_string(novo->nome);
    formatar_maiuscula(novo->nome);

    printf("Digite o endereco.....................: ");
    fgets(novo->endereco, tam, stdin);
    retirar_enter_string(novo->endereco);
    formatar_maiuscula(novo->endereco);

    printf("Digite o email........................: ");
    fgets(novo->email, tam, stdin);
    retirar_enter_string(novo->email);
    formatar_maiuscula(novo->email);

    printf("Digite o status (ativo ou inativo)....: ");
    fgets(novo->status, tam, stdin);
    retirar_enter_string(novo->status);
    formatar_maiuscula(novo->status);

    printf("Digite o telefone.....................: ");
    scanf("%i", &novo->telefone);

    printf("Digite o cracha.......................: ");
    scanf("%i", &novo->cracha);

    novo->prox = NULL;

    return novo;
};

struct emprestimos *novo_emprestismo(struct usuarios *cliente, struct livros *livro, int dias)
{
    struct emprestimos *novo = NULL;

    novo = (struct emprestimos*)malloc(sizeof(struct emprestimos));

    strcpy (novo->titulo_livro, livro->titulo); // copiando livro

    novo->id_usuario = cliente->cracha; // copiando usuario

    novo->qtd_dias = dias; // quantos dias esta locado

    novo->atv = 0; // ativo

    novo->prox = NULL;

    livro->status += 1; // locado

    return novo;
};

void retirar_enter_string(string str)
{
    int tamanho;

    tamanho = strlen(str);

    str[tamanho - 1] = '\0';
}

void formatar_maiuscula(string str)
{
    int i;

    for (i = 0; i < strlen(str); i++) {
        str[i] = toupper(str[i]);
    }
}

struct emprestimos *retornar_emprestimo_pnome(string p_titulo, struct emprestimos *lista)
{

    while (lista){
        if ( strcmp(p_titulo, lista->titulo_livro) == 0){
            return lista;
        }
        lista = lista->prox;
    }

    return NULL;
}

void mostrar_pendencias(struct emprestimos *lista)
{
    int dia;

    printf ("Qual o data de hj? ");
    scanf("%i", &dia);


    while (lista) {
        if (dia - lista->qtd_dias > 5 && lista->atv == 0){ // maximo de 5 dias

        printf ("\n\nCracha do usuario.......................: %i", lista->id_usuario);

        printf ("\nTitulo do livro.........................: %s", lista->titulo_livro);

        printf ("\nQuantidade de dias......................: %i", lista->qtd_dias);

        printf ("\nJa foi devolvido(1 para sim, 0 para nao): %i", lista->atv);
        }
        lista = lista->prox;
    }


}
void exportar_dados_pendencias_arquivo_texto(string nome_arq, struct emprestimos *lista)
{
    FILE *fp = fopen(nome_arq, "w");

    int dia;

    printf ("Qual o data de hj? ");
    scanf("%i", &dia);


    while (lista) {
        if (dia - lista->qtd_dias > 5 && lista->atv == 0){ // maximo de 5 dias

        fprintf (fp, "\n%i", lista->id_usuario);

        fprintf (fp, "\n%s", lista->titulo_livro);

        fprintf (fp, "\n%i", lista->qtd_dias);

        fprintf (fp, "\n%i", lista->atv);
        }
        lista = lista->prox;
    }

    fclose(fp);
}


void dar_baixa(struct livros *lista)
{
    if (lista->quantidade > 1){
        lista->quantidade =  lista->quantidade - 1;
    }
    else {

    lista->quantidade = 0;

    lista->paginas = 0;

    lista->edicao = 0;

    lista->ano_publi = 0;

    lista->status = 5;

    lista->baixa = 1;

    }
}


void faixa_ano(int ano1, int ano2, struct livros *lista)
{

    while (lista) {
        if ( lista->ano_publi > ano1 && lista->ano_publi < ano2){
            printf ("\nTitulo...................: %s\n", lista->titulo);

            printf ("Editora....................: %s\n", lista->editora);

            printf ("Autor......................: %s\n", lista->autor);

            printf ("Autor 2....................: %s\n", lista->autor2);

            printf ("Autor 3....................: %s\n", lista->autor3);

            printf ("Local da publicacao........: %s\n", lista->local_publi);

            printf ("Palavras chave.............: %s\n", lista->palavras_chave);

            printf ("Quantidade.................: %i\n", lista->quantidade);

            printf ("Paginas....................: %i\n", lista->paginas);

            printf ("Edicao.....................: %i\n", lista->edicao);

            printf ("Ano de publicacao..........: %i\n", lista->ano_publi);

            printf ("Quantidade de livros locados: %i\n", lista->status);
            }

            lista = lista->prox;
    }
}

void exportar_dados_faixaano_arquivo_texto(string nome_arq, struct livros *lista, int ano1, int ano2)
{

    FILE *fp = NULL;

    fp = fopen(nome_arq, "w");

    if (fp == NULL) {
        printf("nao foi possivel abrir o arq");
    }


    while (lista) {
        if ( lista->ano_publi > ano1 && lista->ano_publi < ano2){
            fprintf(fp, "%s\n", lista->titulo);
            fprintf(fp, "%s\n", lista->editora);
            fprintf(fp, "%s\n", lista->autor);
            fprintf(fp, "%s\n", lista->autor2);
            fprintf(fp, "%s\n", lista->autor3);
            fprintf(fp, "%s\n", lista->local_publi);
            fprintf(fp, "%s\n", lista->palavras_chave);
            fprintf(fp, "%i\n", lista->quantidade);
            fprintf(fp, "%i\n", lista->paginas);
            fprintf(fp, "%i\n", lista->edicao);
            fprintf(fp, "%i\n", lista->ano_publi);
            fprintf(fp, "%i\n", lista->status);
            fprintf(fp, "%i\n", lista->baixa);
        }

        lista = lista->prox;

    }

     fclose(fp);
}


void inserir_livro_lista(struct livros **lista_livros, struct livros *novo)
{
    if (*lista_livros != NULL) {
        novo->prox = *lista_livros;
    }
    *lista_livros = novo;
}

void inserir_usuario_lista(struct usuarios **lista_usuarios, struct usuarios *novo)
{
    if (*lista_usuarios != NULL) {
        novo->prox = *lista_usuarios;
    }
    *lista_usuarios = novo;
}

void inserir_emprestimo_lista(struct emprestimos **lista_emp, struct emprestimos *novo)
{
    if (*lista_emp != NULL) {
    novo->prox = *lista_emp;
    }
    *lista_emp = novo;
}

void exportar_dados_usuarios_arquivo_texto(string nome_arq, struct usuarios *lista)
{
    FILE *fp = fopen(nome_arq, "w");

    while (lista) {
        fprintf(fp, "%s\n", lista->nome);
        fprintf(fp, "%s\n", lista->endereco);
        fprintf(fp, "%s\n", lista->email);
        fprintf(fp, "%s\n", lista->status);
        fprintf(fp, "%i\n", lista->telefone);
        fprintf(fp, "%i\n", lista->cracha);
        fprintf(fp, "%i\n", lista->id);

        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_livros_arquivo_texto(string nome_arq, struct livros *lista)
{

    FILE *fp = NULL;

    fp = fopen(nome_arq, "w");

    if (fp == NULL) {
        printf("nao foi possivel abrir o arq");
    }

    while (lista) {
        fprintf(fp, "%s\n", lista->titulo);
        fprintf(fp, "%s\n", lista->editora);
        fprintf(fp, "%s\n", lista->autor);
        fprintf(fp, "%s\n", lista->autor2);
        fprintf(fp, "%s\n", lista->autor3);
        fprintf(fp, "%s\n", lista->local_publi);
        fprintf(fp, "%s\n", lista->palavras_chave);
        fprintf(fp, "%i\n", lista->quantidade);
        fprintf(fp, "%i\n", lista->paginas);
        fprintf(fp, "%i\n", lista->edicao);
        fprintf(fp, "%i\n", lista->ano_publi);
        fprintf(fp, "%i\n", lista->status);
        fprintf(fp, "%i\n", lista->baixa);

        lista = lista->prox;
    }

    fclose(fp);
}



void exportar_dados_emp_arquivo_texto(string nome_arq, struct emprestimos *lista)
{
    FILE *fp = fopen(nome_arq, "w");

    while (lista) {
        fprintf(fp, "i\n", lista->id_usuario);
        fprintf(fp, "%s\n", lista->titulo_livro);
        fprintf(fp, "%i\n", lista->qtd_dias);
        fprintf(fp, "%i\n", lista->atv);

        lista = lista->prox;
    }

    fclose(fp);
}

// Importar dados
void importar_usuarios_arquivo_texto(string nome_arq, struct usuarios **lista)
{
    FILE *fp = fopen(nome_arq, "r");
    struct usuarios *novo = NULL;

    while (!feof(fp)) {
        // Aloca o registro na memoria heap
        novo = (struct usuarios*)malloc(sizeof(struct usuarios));

        fgets(novo->nome, tam, fp);
        retirar_enter_string(novo->nome);
        formatar_maiuscula(novo->nome);

        fgets(novo->endereco, tam, fp);
        retirar_enter_string(novo->endereco);
        formatar_maiuscula(novo->endereco);

        fgets(novo->email, tam, fp);
        retirar_enter_string(novo->email);
        formatar_maiuscula(novo->email);

        fgets(novo->status, tam, fp);
        retirar_enter_string(novo->status);
        formatar_maiuscula(novo->status);

        fscanf(fp, "%i\n", &novo->telefone);

        fscanf(fp, "%i\n", &novo->cracha);

        novo->prox = NULL;

        // Inserir novo cliente na lista encadeada
        inserir_usuario_lista(lista, novo);
    }

    fclose(fp);

}
void salvar_dados_usuarios_arquivo_binario(string nome, struct usuarios *lista)
{
    FILE *fp = fopen(nome, "wb");

    if (fp == NULL) {
        printf("Nao foi possivel abrir o arquivo %s\n", nome);
        return;
    }

    while (lista) {
       fwrite(lista, sizeof(struct usuarios), 1, fp);
       lista = lista->prox;
    }

    fclose(fp);
}

void ler_dados_usuarios_arquivo_binario(string nome, struct usuarios **lista)
{
    FILE *fp = fopen(nome, "rb");
    struct usuarios *aux = NULL;

    if (fp == NULL) {
        printf("Nao foi possivel abrir o arquivo %s\n", nome);
        return;
    }

    while (!feof(fp)) {
        aux = (struct usuarios*)malloc(sizeof(struct usuarios));
        fread(aux, sizeof(struct usuarios), 1, fp);
        aux->prox = NULL;
        if (!feof(fp)) {
            inserir_usuario_lista(lista, aux);
        }
        else {
            free(aux);
        }
    }

    fclose(fp);
}

void salvar_dados_livros_arquivo_binario(string nome, struct livros *lista)
{
    FILE *fp = fopen(nome, "wb");

    if (fp == NULL) {
        printf("Nao foi possivel abrir o arquivo %s\n", nome);
        return;
    }

    while (lista) {
       fwrite(lista, sizeof(struct livros), 1, fp);
       lista = lista->prox;
    }

    fclose(fp);
}

void ler_dados_livros_arquivo_binario(string nome, struct livros **lista)
{
    FILE *fp = fopen(nome, "rb");
    struct livros *aux = NULL;

    if (fp == NULL) {
        printf("Nao foi possivel abrir o arquivo %s\n", nome);
        return;
    }

    while (!feof(fp)) {
        aux = (struct livros*)malloc(sizeof(struct livros));
        fread(aux, sizeof(struct livros), 1, fp);
        aux->prox = NULL;
        if (!feof(fp)) {
            inserir_livro_lista(lista, aux);
        }
        else {
            free(aux);
        }
    }

    fclose(fp);
}

void salvar_dados_emp_arquivo_binario(string nome, struct emprestimos *lista)
{
    FILE *fp = fopen(nome, "wb");

    if (fp == NULL) {
        printf("Nao foi possivel abrir o arquivo %s\n", nome);
        return;
    }

    while (lista) {
       fwrite(lista, sizeof(struct emprestimos), 1, fp);
       lista = lista->prox;
    }

    fclose(fp);
}

void ler_dados_emp_arquivo_binario(string nome, struct emprestimos **lista)
{
    FILE *fp = fopen(nome, "rb");
    struct emprestimos *aux = NULL;

    if (fp == NULL) {
        printf("Nao foi possivel abrir o arquivo %s\n", nome);
        return;
    }

    while (!feof(fp)) {
        aux = (struct emprestimos*)malloc(sizeof(struct emprestimos));
        fread(aux, sizeof(struct emprestimos), 1, fp);
        aux->prox = NULL;
        if (!feof(fp)) {
            inserir_emprestimo_lista(lista, aux);
        }
        else {
            free(aux);
        }
    }

    fclose(fp);
}



