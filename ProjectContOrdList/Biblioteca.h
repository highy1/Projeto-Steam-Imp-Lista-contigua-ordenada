#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H
#include <string>

typedef int TypeKey;

typedef struct {
	std::string titulo;
	int preco;
	std::string genero;
	TypeKey codigo;
} jogo;


class Biblioteca{
private:
	int wallet;
	static const int MAXTAMANHO = 100;
	int s;
	jogo entry[MAXTAMANHO + 1];

public:

	Biblioteca();
	
	int balance();

	void addfunds(int x);

	void spendfunds(int x);

	bool full();

	bool empty();

	int size();

	void insert(jogo jogo);

	void remove(TypeKey chave);

	int searchbin(TypeKey chave);

	void displaygame(int x);

	void displaybib();

	void searchbyindice(int indice, jogo &x);

};

#endif
