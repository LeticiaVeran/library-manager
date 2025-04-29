-Sistema de Gerenciamento de Biblioteca

Este projeto é um sistema simples desenvolvido em C para gerenciamento de biblioteca. Ele permite o cadastro de livros, usuários e o controle de empréstimos, além de fornecer funcionalidades de baixa de exemplares, localização de itens e geração de relatórios.

-Funcionalidades:

1.Cadastro de Livros

Permite cadastrar novos livros, com informações como título, editora, autores (até três), local de publicação, palavras-chave, quantidade de exemplares, número de páginas, edição, ano de publicação, status e flag de baixa.

2.Cadastro de Usuários

Permite cadastrar novos usuários, com informações como nome, endereço, e-mail, status, telefone, crachá e um identificador.

3.Gerenciamento de Empréstimos

Permite registrar novos empréstimos e devoluções. Ao realizar o empréstimo, o sistema aumenta o status do livro (exemplares locados) e, na devolução, atualiza o status para indicar que o livro foi retornado.

4.Baixa de Exemplares

Permite dar baixa em exemplares. Caso a quantidade seja maior que 1, decrementa a quantidade; caso contrário, reseta informações do livro e indica que o exemplar foi apagado.

5.Localização

Possui opções de localizar livros por título, palavra-chave e autor, e localizar usuários por nome.

6.Relatórios

Oferece a geração de relatórios:

Acervo (lista de livros)

Usuários cadastrados

Empréstimos realizados

Pendências (empréstimos pendentes de devolução com atraso)

Livros publicados dentro de uma faixa de ano determinada

Os relatórios podem ser exibidos na tela ou salvos em arquivos de texto.

7.Persistência dos Dados

Os dados são salvos e lidos tanto em arquivos binários (livros.bin, usuarios.bin, emp.bin) quanto em arquivos de texto para relatórios.

-Organização do Código

O código está organizado utilizando estruturas de dados encadeadas:

struct livros: Armazena os dados dos livros e aponta para o próximo registro.

struct usuarios: Armazena os dados dos usuários e aponta para o próximo registro.

struct emprestimos: Armazena os dados dos empréstimos (relacionando usuários e livros) e possui um campo de status para indicar se o empréstimo está ativo ou inativo.


-Principais Funções:

menu_relatorios() - Menu para escolha entre exibir os relatórios na tela ou salvar em arquivo texto.

criar_novo_livro() – Coleta os dados do livro e cria um novo nó na lista de livros.

inserir_livro_lista() – Insere o novo livro na lista encadeada.

criar_novo_usuario() – Coleta os dados do usuário e cria um novo nó na lista de usuários.

inserir_usuario_lista() – Insere o novo usuário na lista encadeada.

novo_emprestismo() – Cria um novo empréstimo associando usuário e livro, atualizando o status do livro.

inserir_emprestimo_lista() – Insere o novo empréstimo na lista de empréstimos.

mostrar_livros(), mostrar_usuarios(), mostrar_emprestimos() – Funções responsáveis por percorrer e exibir as listas.

retirar_enter_string() – Remove o caractere de nova linha do final da string.

formatar_maiuscula() – Converte os caracteres da string para maiúsculo.

-Como Compilar e Executar:

Compilação - Utilize o GCC (ou outro compilador C) para compilar o código.

Exemplo:

gcc -o biblioteca main.c (Substitua "main.c" pelo nome do arquivo fonte, se necessário.)

Execução -> Após a compilação, execute o programa:

./biblioteca

Ao iniciar, o sistema tentará importar os dados dos arquivos binários (emp.bin, livros.bin, usuarios.bin).

Utilize os menus apresentados para:

Cadastrar livros e usuários.

Registrar empréstimos e devoluções.

Gerar relatórios e realizar baixas.

Encerrar o programa, salvando automaticamente os dados nos arquivos binários.

-Considerações Finais:

O sistema utiliza listas encadeadas para o gerenciamento dinâmico dos registros.

Para garantir a persistência dos dados, é importante que os arquivos livros.bin, usuarios.bin e emp.bin estejam no mesmo diretório do executável ou que seus caminhos sejam adequados.

Este projeto é um exemplo de como implementar um sistema básico de gerenciamento de biblioteca em C, exercitando conceitos de estruturas, ponteiros, manipulação de arquivos e listas encadeadas.

