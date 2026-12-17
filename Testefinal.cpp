#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype> // serve para utilização do toupper
#include <cstdlib> // serve para utilitários gerais, como system pause, system cls, srand...
#include <ctime> // trabalha tempo no sistema, garante sorteio de palavras aleatório com base no horário atual. 
#include <algorithm> // dará acesso à função sort(), que serve para organizar o ranking do maior para o menor.

using namespace std;

struct Jogador {
    string nome; 
    int pontuacao = 0;
};

struct EstadoJogo {
	string nomejogadorSingle;
	string nomejogador1;
	string nomejogador2;
	int pontosJogador1 = 0;
	int pontosJogador2 = 0;
    string palavraSecreta;   // Palavra sorteada para a rodada
    string letrasTentadas; 	 // Letras já chutadas incorretamente
    string palavraAtual;	// Palavra exibida com progresso do jogador
    char letra;				// Última letra digitada
    int tentativas;			// Número de chances restantes
    bool venceu;			// Controle de vitória
};

int menu1() {
    int escolha1;
    cout << "|*******************************************************|" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                                                       |" << endl;    
    cout << "|                     JOGO DA FORCA                     |" << endl;
    cout << "|                         -----                         |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                     (1) SINGLE PLAYER                 |" << endl;
    cout << "|                     (2) MULTIPLAYER                   |" << endl;
    cout << "|                     (0) SAIR                          |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|Obs.: O programa nao aceita acentuacao e caracteres    |"	<< endl;  
    cout << "|especiais                                              |" << endl;  
    cout << "|                                                       |" << endl;
    cout << "|*******************************************************|" << endl;
	cout << endl;
    cout << "Informe a sua escolha: ";
    cin >> escolha1;
    return escolha1;
}


void selectPlayer(EstadoJogo &jogo, int escolha1) {
    if (escolha1 == 1) {
        cout << "Insira o nome do Jogador: ";
        cin.ignore(); 
        getline(cin, jogo.nomejogadorSingle);   
    } else if (escolha1 == 2) {
        cout << "Insira o nome do Jogador 1: ";
        cin.ignore(); 
        getline(cin, jogo.nomejogador1);  
        cout << "Insira o nome do Jogador 2: ";
        cin.ignore(); 
        getline(cin, jogo.nomejogador2);    
	}
}

int menu2() {
    int escolha2;
    cout << "|*******************************************************|" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                         FORCA                         |" << endl;
    cout << "|                         -----                         |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                     (1) FACIL                         |" << endl;
    cout << "|                     (2) MEDIO                         |" << endl;
    cout << "|                     (3) DIFICIL                       |" << endl;
    cout << "|                     (4) ADICIONAR PALAVRA             |" << endl;
    cout << "|                     (5) RANKING                       |" << endl;
    cout << "|                     (6) RETORNAR AO MENU ANTERIOR     |" << endl;
    cout << "|                     (0) SAIR                          |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|                                                       |" << endl;
    cout << "|Obs.: O programa nao aceita acentuacao e caracteres    |"	<< endl;  
    cout << "|especiais                                              |" << endl;  
    cout << "|                                                       |" << endl;
    cout << "|*******************************************************|" << endl;                
    cout << endl;
    cout << "Informe a sua escolha: ";
    cin >> escolha2;
    return escolha2;
}

// Função responsável por sortear uma palavra de acordo com a dificuldade escolhida
string sortearPalavra(int escolha2) {
    ifstream arquivo;
    if(escolha2 == 1) arquivo.open("facil.txt");
    else if(escolha2 == 2) arquivo.open("medio.txt");
    else if(escolha2 == 3) arquivo.open("dificil.txt");
    
    // Vetor que armazenará todas as palavras do arquivo
    vector<string> palavras; 
    // Variável usada para ler uma palavra por vez
    string palavraLida;
    
    if (arquivo.is_open()) {
        // Lê todas as linhas do arquivo
        while (getline(arquivo, palavraLida)) {
            // Ignora linhas vazias e adicionado a palavra ao vetor
            if (!palavraLida.empty()) {
                palavras.push_back(palavraLida);
            }
        }
        arquivo.close();
        // Verifica se existe alguma palavra cadastrada
        if(palavras.empty()){
            return ""; 
        }
        // Sorteia uma posição aleatória dentro do vetor de palavras e retorna a palavra sorteada
        int indiceAleatorio = rand() % palavras.size();
        return palavras[indiceAleatorio];
    }
    // Retorna vazio caso o arquivo não possa ser aberto
    return ""; 
}

// Função que permite adicionar novas palavras aos arquivos do jogo
void escrita() {
    string palavra; 
    int nivel;
    ofstream arquivo;
    cout << "Escolha o Nivel da Palavra: \n 1 - Facil \n 2 - Medio \n 3 - Dificil\n Opcao: ";
    cin >> nivel;
    
	// Limpa o buffer do teclado (tira o 'ENTER' que sobrou da digitação do nível)
    cin.ignore();
    cout << "Digite a palavra desejada: ";
	getline(cin, palavra);
	
    if (nivel == 1) arquivo.open("facil.txt", ios::app);
    else if (nivel == 2) arquivo.open("medio.txt", ios::app);
    else if (nivel == 3) arquivo.open("dificil.txt", ios::app);
    
    if(arquivo.is_open()){
        arquivo << palavra << endl; 
        arquivo.close();
        cout << ">>> SUCESSO: A palavra '" << palavra << "' foi escrita no arquivo!" << endl;
    } else {
        cout << ">>> ERRO CRITICO: Nao foi possivel abrir o arquivo para salvar!" << endl;
    }
    system("pause");
}

// Função recursiva que verifica se a letra digitada existe na palavra secreta e atualiza a palavra exibida ao jogador
bool verificarLetraRecursivo(string &secreta, string &atual, char letraDigitada, int indice = 0) {
    // Se o índice chegou ao final da palavra, encerra a busca
    if (indice == secreta.size()) {
        return false; 
    }
    // Guarda se a letra foi encontrada na posição atual
    bool acertouNestaPosicao = false;
    
    // Verifica se a letra digitada é igual à letra da posição atual
    if (secreta[indice] == letraDigitada) {
        // Atualiza a palavra exibida ao jogador e marca que a letra foi encontrada
        atual[indice] = letraDigitada;
        acertouNestaPosicao = true;
    }
    // A função chama a si mesma para verificar a próxima posição da palavra
    bool acertouNoRestante = verificarLetraRecursivo(secreta, atual, letraDigitada, indice + 1);
    
    // Retorna verdadeiro se encontrou a letra nesta posição ou em qualquer uma das próximas posições
    return (acertouNestaPosicao || acertouNoRestante);
}

// Função responsável por atualizar a pontuação dos jogadores no ranking
void atualizarRanking(string nome, int pontosAdicionais) {
	// Padroniza o nome para maiúsculo
    for (int i = 0; i < nome.size(); i++) {
        nome[i] = toupper((unsigned char)nome[i]);
    }
    // Vetor que armazenará os jogadores do ranking
    vector<Jogador> jogadores;
    // Abre o arquivo de ranking para leitura
    ifstream arquivoLeitura("ranking.txt");
    string nomeLido;
    int pontosLidos;
    // Indica se o jogador já existe no ranking
    bool jogadorEncontrado = false;

    if (arquivoLeitura.is_open()) {
        while (arquivoLeitura >> nomeLido >> pontosLidos) {
            // Se encontrar o jogador, soma os novos pontos
            if (nomeLido == nome) {
                pontosLidos += pontosAdicionais; 
                jogadorEncontrado = true;
            }
            
            // Cria um jogador com os dados lidos do arquivo
            Jogador jLeitura;
            jLeitura.nome = nomeLido;
            jLeitura.pontuacao = pontosLidos;
            // Adiciona o jogador ao final do vetor
            jogadores.push_back(jLeitura);
        }
        arquivoLeitura.close();
    }

    // Se o jogador ainda não existir no ranking, cria um novo registro
    if (!jogadorEncontrado) {
        Jogador jNovo;
        jNovo.nome = nome;
        jNovo.pontuacao = pontosAdicionais;
        // Adiciona o novo jogador ao vetor
        jogadores.push_back(jNovo);
    }

    // Abre o arquivo para reescrever o ranking atualizado
    ofstream arquivoEscrita("ranking.txt");
    for (int i = 0; i < jogadores.size(); i++) {
        arquivoEscrita << jogadores[i].nome << " " << jogadores[i].pontuacao << endl;
    }
    arquivoEscrita.close();
}
	// Função que compara a pontuação de dois jogadores, Utilizada para ordenar o ranking do maior para o menor
bool compararJogadores(Jogador a, Jogador b) {
    return a.pontuacao > b.pontuacao;
}

// Exibe o ranking geral dos jogadores ordenado por pontuação
void exibirRanking() {
    // Vetor que armazena todos os jogadores lidos do arquivo
    vector<Jogador> jogadores;
    ifstream arquivo("ranking.txt");
    string nomeLido;
    int pontosLidos;

    if (arquivo.is_open()) {
        while (arquivo >> nomeLido >> pontosLidos) {
            // Cria-se o objeto Jogador para organizar os dados na memória
            Jogador jLido;
            jLido.nome = nomeLido;
            jLido.pontuacao = pontosLidos;
            // Adiciona o jogador ao vetor de ranking
            jogadores.push_back(jLido);
        }
        arquivo.close();
    }
    // Caso não exista nenhum jogador salvo no ranking
    if (jogadores.empty()) {
        cout << "\n>>> Ainda nao ha jogadores no ranking! Jogue uma partida primeiro." << endl;
        system("pause");
        return;
    }
    
    // Ordena os jogadores do maior para o menor número de pontos
	sort(jogadores.begin(), jogadores.end(), compararJogadores);
   
    system("CLS");
    cout << "=========================================" << endl;
    cout << "             RANKING GERAL               " << endl;
    cout << "=========================================" << endl;
   
    // Exibe o Top 10 jogadores
    for (int i = 0; i < jogadores.size() && i < 10; i++) { 
        cout << i + 1 << ". " << jogadores[i].nome << " - " << jogadores[i].pontuacao << " pts" << endl;
    }
    cout << "=========================================" << endl;
    system("pause");
}

void desenharForca(int tentativasRestantes, int totalTentativas) {
	// Calcula quantos erros o jogador já cometeu e desenha cada parte do boneco
    int erros = totalTentativas - tentativasRestantes;
    int estado = (erros * 6) / totalTentativas; 

    cout << "  _______       \n";
    cout << " |/      |      \n";
    cout << " |      " << (estado >= 1 ? "( )" : "   ") << "\n";
    cout << " |      " << (estado >= 3 ? "/" : " ") << (estado >= 2 ? "|" : " ") << (estado >= 4 ? "\\" : " ") << "\n";
    cout << " |       " << (estado >= 2 ? "|" : " ") << "\n";
    cout << " |      " << (estado >= 5 ? "/" : " ") << " " << (estado >= 6 ? "\\" : " ") << "\n";
    cout << " |              \n";
    cout << " |              \n";
    cout << " |              \n";
    cout << " |              \n";
    cout << " |              \n";
    cout << " |              \n";
    cout << " |              \n";
    cout << "_|___           \n\n";
}

bool executarForca(EstadoJogo &jogo, int totalTentativas) {
    // Define quantas chances o jogador tem
	jogo.tentativas = totalTentativas;
	// Começamos o jogo assumindo que ele ainda não venceu 
    jogo.venceu = false; 
	// Limpa a palavra que aparece na tela (ex: _ _ _)              
    jogo.palavraAtual = ""; 
	// Limpa a lista de letras que o jogador já chutou          
    jogo.letrasTentadas = "";          

	//Converte a palavra secreta inteira para MAIÚSCULA
	for (int i = 0; i < jogo.palavraSecreta.size(); i++) {
    	jogo.palavraSecreta[i] = toupper((unsigned char)jogo.palavraSecreta[i]);
	}
    
    // Loop para criar a string de espaços (substitui letra por underline)
    for (int i = 0; i < jogo.palavraSecreta.size(); i++) {
        jogo.palavraAtual += "_";      
    }

    // Enquanto o jogador tiver tentativas E não tiver vencido, o jogo continua
    while (jogo.tentativas > 0 && !jogo.venceu) {
        system("CLS"); 
        
        cout << "--- JOGO DA FORCA ---" << endl;
        desenharForca(jogo.tentativas, totalTentativas);
        
        cout << "Tentativas restantes: " << jogo.tentativas << endl;
        cout << "Palavra: ";
        // Mostra o estado atual da palavra (ex: C _ S A)
        for(int i = 0; i < jogo.palavraAtual.size(); i++) {
    	cout << jogo.palavraAtual[i] << " ";
		}
		
        cout << "\nLetras erradas: " << jogo.letrasTentadas << endl;
        
        string entrada; // Cria uma variável temporária para ler a entrada
        
        // Loop que garante que o usuário digite apenas uma letra
        do {
            cout << "\nDigite uma letra: ";
            cin >> entrada;
            
            // Verifica: Se for maior que 1 letra OU se não for alfabético
            if (entrada.length() > 1 || !isalpha((unsigned char)entrada[0])) {
                cout << ">>> Entrada invalida! Digite apenas uma letra." << endl;
            }
        } while (entrada.length() > 1 || !isalpha((unsigned char)entrada[0]));
        
        // apenas a primeira letra da string é salva
        jogo.letra = toupper((unsigned char)entrada[0]);
        
       // Verifica se a letra já foi tentada (nas certas ou nas erradas)
        bool letraRepetida = false;
        // Procura a letra na lista de letras erradas
        for (int i = 0; i < jogo.letrasTentadas.size(); i++) {
            if (jogo.letrasTentadas[i] == jogo.letra) {
                letraRepetida = true;
            }
        }
        // Procura a letra na palavra que está na tela (letras certas)
        for (int i = 0; i < jogo.palavraAtual.size(); i++) {
            if (jogo.palavraAtual[i] == jogo.letra) {
                letraRepetida = true;
            }
        }
        // Se a variável virou 'true' em alguma das buscas acima, exibe o erro
        if (letraRepetida == true) {
            cout << "\n>>> ATENCAO: Voce ja digitou a letra '" << jogo.letra << "'! Tente outra.\n" << endl;
            system("pause"); // Pausa para o jogador conseguir ler o aviso
            continue;        // Pula de volta para o inicio do while (não desconta tentativa)
        }
        
        // Verifica se a letra existe na palavra secreta usando a função recursiva
        if (!verificarLetraRecursivo(jogo.palavraSecreta, jogo.palavraAtual, jogo.letra)) {
            jogo.tentativas--; // Se errou, diminui as tentativas
            
            // Armazena a letra errada para exibição na tela
                jogo.letrasTentadas += jogo.letra;
        }
        
        // Se a palavra que o jogador montou for igual à secreta, ele venceu
        if (jogo.palavraAtual == jogo.palavraSecreta) {
            jogo.venceu = true; 
        }
    }
    
    // necessário para que o jogador veja a última letra preenchida no painel
    system("CLS");
    cout << "--- JOGO DA FORCA ---" << endl;
    desenharForca(jogo.tentativas, totalTentativas);
    cout << "Tentativas restantes: " << jogo.tentativas << endl;
    cout << "Palavra: ";
	for (int i = 0; i < jogo.palavraAtual.size(); i++) {
    	cout << jogo.palavraAtual[i] << " ";
	}    
	cout << "\nLetras erradas: " << jogo.letrasTentadas << endl;
    
    // Retorna true se venceu, false se perdeu
    return jogo.venceu;
}

void iniciarJogoFacil(EstadoJogo &jogo) {
    // Executa o jogo da forca e guarda se o jogador venceu ou não
    bool ganhou = executarForca(jogo, 5);
    // Se o jogador acertar a palavra
    if (ganhou) {
	cout << "Parabens! Voce venceu!" << endl;
    // Adiciona 2 pontos ao ranking
    atualizarRanking(jogo.nomejogadorSingle, 2); 
       // Exibe a palavra correta caso o jogador perca
    } else cout << "Game Over! A palavra era: " << jogo.palavraSecreta << endl;
    // Aguarda o jogador pressionar uma tecla
    system("pause");
}

void iniciarJogoMedio(EstadoJogo &jogo) {
    bool ganhou = executarForca(jogo, 5);
    if (ganhou) {
	cout << "Parabens! Voce venceu!" << endl;
    // Adiciona 5 pontos ao ranking
    atualizarRanking(jogo.nomejogadorSingle, 5); 
    } else cout << "Game Over! A palavra era: " << jogo.palavraSecreta << endl;
    system("pause");
}

void iniciarJogoDificil(EstadoJogo &jogo) {
    bool ganhou = executarForca(jogo, 5);
    if (ganhou) { 
		cout << "Parabens! Voce venceu!" << endl;
    	// Adiciona 10 pontos ao ranking
    	atualizarRanking(jogo.nomejogadorSingle, 10); 
    } else  cout << "Game Over! A palavra era: " << jogo.palavraSecreta << endl;
    system("pause");
	
}

void iniciarJogoMultiplayer(EstadoJogo &jogo, int dificuldade) {
    // Define a quantidade total de rodadas
	int totalRodadas = 4; 
    // Zera a pontuação dos jogadores antes de iniciar a partida
    jogo.pontosJogador1 = 0;
    jogo.pontosJogador2 = 0;
    
	// Executa todas as rodadas da partida
    for (int rodada = 1; rodada <= totalRodadas; rodada++) {
        // Alterna entre jogador 1 (rodada 1, 3) e jogador 2 (rodada 2, 4)
        bool ehJogador1 = (rodada % 2 != 0);
        // Define o nome do jogador da vez
        string nomeAtual = ehJogador1 ? jogo.nomejogador1 : jogo.nomejogador2;

        system("CLS");
        // Exibe informações da rodada atual
        cout << "--- RODADA " << rodada << " ---" << endl;
        cout << "Vez de: " << nomeAtual << endl;
        // Aguarda o jogador iniciar sua rodada
        cout << "Pressione ENTER para começar o seu turno...";
        cin.ignore(); cin.get();

        // Sorteia uma palavra de acordo com a dificuldade escolhida
        jogo.palavraSecreta = sortearPalavra(dificuldade); 
        // Executa uma partida da forca
        bool ganhou = executarForca(jogo, 5);
        // Atualiza a pontuação caso o jogador vença
        if (ganhou) {
            cout << "\nPARABENS " << nomeAtual << "! Voce ganhou ponto nesta rodada!" << endl;
            if (ehJogador1) jogo.pontosJogador1++;
            else jogo.pontosJogador2++;
        } else {
            // Informa a derrota e revela a palavra
            cout << "\nQUE PENA, " << nomeAtual << ". Voce perdeu esta rodada." << endl;
            cout << "A palavra secreta era: " << jogo.palavraSecreta << endl; 
        }
        // Aguarda antes de passar a vez para o próximo jogador
        cout << "\nPressione ENTER para passar a vez...";
		// Limpa o ENTER anterior e aguarda o jogador pressionar ENTER
        cin.ignore(); cin.get();
    }

    system("CLS");
    cout << "=========================================" << endl;
    cout << "              PLACAR FINAL               " << endl;
    cout << "=========================================" << endl;
    cout << jogo.nomejogador1 << ": " << jogo.pontosJogador1 << " pontos" << endl;
    cout << jogo.nomejogador2 << ": " << jogo.pontosJogador2 << " pontos" << endl;
    cout << "=========================================" << endl;
   
   	atualizarRanking(jogo.nomejogador1, jogo.pontosJogador1);
	atualizarRanking(jogo.nomejogador2, jogo.pontosJogador2);
   
    system("pause");
}

int main(){
    // srand usa o relógio (time) atual do PC. 
	srand(time(NULL));
    // estrutura principal que armazenará os dados da partida
    EstadoJogo estadojogo;
    // Controla a execução do programa principal
    bool executando = true;
    
	// Enquanto a variável 'executando' for verdadeira, o programa continua aberto
    while (executando) {
        system("CLS");
            
		// Exibe o menu principal e guarda a opção escolhida
        int escolha1 = menu1();
        
		// Se o usuário escolher 0, encerra o programa
        if (escolha1 == 0) {
            executando = false;
        } 
        // Opção 1: modo Single Player
        else if (escolha1 == 1) { 
            selectPlayer(estadojogo, escolha1);
            // Controla a permanência no segundo menu
            bool noMenu2 = true;
            // Enquanto estiver no menu 2
            while (noMenu2) {
                system("CLS");
                // Exibe o menu de dificuldades e opções extras
                int escolha2 = menu2();
                // Opção para adicionar uma nova palavra ao banco de palavras
                if (escolha2 == 4) escrita();
            	// Opções de jogo: Fácil, Médio ou Difícil
                else if (escolha2 >= 1 && escolha2 <= 3) {
                // Sorteia uma palavra do nível escolhido
                estadojogo.palavraSecreta = sortearPalavra(escolha2);
                // Verifica se foi encontrada alguma palavra no arquivo
                if(!estadojogo.palavraSecreta.empty()){
                // Inicia o jogo conforme a dificuldade escolhida
                if(escolha2 == 1) iniciarJogoFacil(estadojogo);
                        else if(escolha2 == 2) iniciarJogoMedio(estadojogo);
                        else if(escolha2 == 3) iniciarJogoDificil(estadojogo);
                    
						// Exibe erro caso o arquivo esteja vazio
                   		 } else cout << "Erro: Nenhuma palavra encontrada!" << endl;
                }
                // Encerra completamente o programa
                else if (escolha2 == 0) exit(0);
                // Exibe o ranking dos jogadores
                else if (escolha2 == 5) {
    				exibirRanking();
				}
				// Retorna ao menu principal
                else if (escolha2 == 6) noMenu2 = false;
            }
        } 
        // Opção 2: modo MultiPlayer
        else if (escolha1 == 2) { 
            selectPlayer(estadojogo, escolha1);
            
            int dif;
            system("CLS");
            cout << "=========================================" << endl;
            cout << "      ESCOLHA A DIFICULDADE DA PARTIDA   " << endl;
            cout << "=========================================" << endl;
            cout << " (1) FACIL" << endl;
            cout << " (2) MEDIO" << endl;
            cout << " (3) DIFICIL" << endl;
            cout << "=========================================" << endl;
            cout << " Opcao: ";
            cin >> dif;
            // Não permite que o jogador insira opção inválida
            if (dif >= 1 && dif <= 3) {
    			iniciarJogoMultiplayer(estadojogo, dif);
			} else {
    			cout << "Opcao invalida!" << endl;
    			system("pause");
			}
        }
    }
    return 0;
}

