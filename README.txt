Projeto: Quiz + Jogo da Velha (Tic-Tac-Toe)

Descrição:
Este programa mistura um quiz de perguntas verdadeiro/falso com o jogo da velha. 
Para jogar, os participantes devem responder corretamente a perguntas para poderem 
fazer sua jogada no tabuleiro. O jogo suporta dois jogadores, que inserem seus nomes
antes de começar. O programa aceita respostas com letras maiúsculas ou minúsculas, 
e trata erros de entrada.

Arquivos:
- quiz.c (código fonte principal)
- funcoes.h (cabeçalho com declarações e protótipos)
- perguntas.txt (arquivo com perguntas e respostas, formato linha a linha)
  
Formato do perguntas.txt:
Cada pergunta ocupa uma linha, e sua resposta correta ('V' ou 'F') fica na linha seguinte.
Exemplo:
O curso de Engenharia de Sistemas na UFMG é oferecido pelo Instituto de Ciências Exatas (ICEX).
V
A Engenharia de Sistemas na UFMG tem foco exclusivo em hardware e circuitos elétricos.
F
[...]

Como compilar:
Utilize um compilador C, por exemplo gcc, para compilar o programa.
No terminal (Linux, Mac) ou Prompt de Comando (Windows com gcc instalado), execute:

gcc quiz.c -o quiz

Isso gerará um executável chamado 'quiz' (ou 'quiz.exe' no Windows).

Como executar:
Certifique-se de que o arquivo perguntas.txt esteja no mesmo diretório do executável.
Execute o programa pelo terminal ou prompt de comando:

./quiz     (Linux/Mac)
quiz.exe   (Windows)

Instruções do jogo:
- Digite os nomes dos jogadores quando solicitado.
- Responda as perguntas com 'V' ou 'F' (maiúsculas ou minúsculas).
- Se acertar, escolha a linha e coluna onde quer jogar (1 a 3).
- O jogo termina quando alguém vencer ou empatar.
- Ao final, será perguntado se deseja jogar novamente.

Requisitos:
- Compilador C (gcc recomendado)
- Terminal/Prompt de comando
- Arquivo perguntas.txt no formato correto

Suporte:
Para dúvidas ou sugestões, entre em contato com Mateus Pinheiro, aluno de engenharia de Sistemas 2025/01

--------------------------------------------------------------------------------------------------------

Obrigado por jogar!
