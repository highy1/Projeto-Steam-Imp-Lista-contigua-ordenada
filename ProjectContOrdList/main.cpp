#include "Biblioteca.h"
#include "Loja.h"
#include <iostream>

using namespace std;

int main() {
	Biblioteca b;
	Loja loja;
	int s1;
	int s2;
	int s3;

	while (true) {
		cout << "|||||||||||||||||||| Biblioteca de jogos com menu interativo ||||||||||||||||||||" << endl;
		cout << "1. Para ver jogos da sua biblioteca" << endl;
		cout << "2. Para abrir a loja" << endl;
		cout << "3. Para sair" << endl;

		cin >> s1;

		cout << endl;

		switch (s1) {
		case 1: {
			bool nabiblioteca = 1;
			while (nabiblioteca) {
				cout << "|||||||||||||||||||||| SUA BIBLIOTECA ||||||||||||||||||||||" << endl;
				cout << "SEUS JOGOS:" << endl;
				b.displaybib();
				cout << "\n\n";
				cout << "1. Para mostrar informacoes de um jogo" << endl;
				cout << "2. Para reembolsar um jogo" << endl;
				cout << "3. Para sair da biblioteca" << endl;
				cin >> s2;
				cout << endl;

				switch (s2) {
				case 1: 
					if (!b.empty())
					{
						int njogo;
						cout << "Insira o numero do jogo que as informacoes serao exibidas: ";
						cin >> njogo;
						cout << endl;
						b.displaygame(njogo);
					}
					else {
						cout << "Não há jogos para exibir informacoes!" << endl;
					}
					break;
				

				case 2: {
					if (b.empty()) {
						cout << "Nao ha jogos na sua biblioteca!" << endl;
					}
					else {
						int indreembolso;
						cout << "Insira o numero do jogo a ser reembolsado: ";
						cin >> indreembolso;
						cout << endl;

						jogo temp;
						b.searchbyindice(indreembolso, temp);

						if (temp.codigo != 0) {
							loja.reembolsar(temp, b);
							cout << "Jogo reembolsado com sucesso!" << endl;
						}
						else {
							cout << "ERRO: O indice inserido (" << indreembolso << ") nao retornou um jogo valido da biblioteca!" << endl;
						}
					}
					break;
				}

				case 3:
					nabiblioteca = false;
					break;

				default:
					cout << "Insira uma entrada valida!" << endl;
				
				}

			}
			break;
		}
		case 2: {
			bool naloja = 1;
			while (naloja) {
				cout << "\n \n \n";
				cout << "|||||||||||||||||||||| LOJA ||||||||||||||||||||||" << endl;
				loja.vercatalogo();

				cout << "Seu saldo e de: " << b.balance() << " BRL" << endl;
				cout << "1. Para comprar um jogo" << endl;
				cout << "2. Para  introduzir um jogo novo a loja" << endl;
				cout << "3. Para adicionar fundos a sua carteira" << endl;
				cout << "4. Para sair da loja" << endl;

				cin >> s3;


				cout << endl;

				switch (s3) {
				case 1: {
					cin.ignore();
					int w2 = -1;
					while (w2 == -1) {
						string nomejogo;
						cout << "Insira o nome do jogo que voce quer comprar: ";
						getline(cin, nomejogo);
						w2 = loja.searchbyname(nomejogo);
					}
					loja.comprar(w2, b);
					cout << "\n";
					break;
				}

				case 2: {
					jogo* ptr = new jogo;
					cout << "Insira o titulo do seu jogo: ";
					cin.ignore();
					getline(cin, ptr->titulo);
					cout << "\n";

					cout << "Insira o preco do seu jogo: ";
					cin >> ptr->preco;
					cout << "\n";

					cout << "Insira o genero do seu jogo: ";
					cin.ignore();
					getline(cin, ptr->genero);
					cout << "\n";
					bool codexiste = 1;
					while (codexiste) {
						cout << "Insira um codigo de 6 digitos para vincularmos ao seu jogo: ";
						cin >> ptr->codigo;
						cout << "\n";
						codexiste = loja.thiscodeexist(ptr->codigo);
						if (codexiste) {
							cout << "Esse codigo ja existe, insira um codigo diferente!" << endl;
						}
					}

					loja.deploy(*ptr);
					delete ptr;
					ptr = nullptr;
					cout << "Seu jogo foi debutado na loja com sucesso!" << endl;
					break;
				}

				case 3: {
					int valorinserir;
					cout << "Insira a quantia (em reais) a ser inserida na sua carteira: ";
					cin >> valorinserir;
					cout << "\n";
					b.addfunds(valorinserir);
					break;
				}

				case 4:
					naloja = 0;
					break;

				default:
					cout << "Insira uma entrada válida!" << endl;
					break;
				}

			}
			break;
		}

		case 3:
			return 0;
			break;

		default:
			cout << "Insira uma entrada valida!" << endl;
			break;
		}
	}
}