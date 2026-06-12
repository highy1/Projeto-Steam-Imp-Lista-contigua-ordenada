#ifndef LOJA_H
#define LOJA_H

#include "Biblioteca.h"
#include <string>

typedef jogo LojaEntry;

class Loja {
private:
	static const int MAXTAMANHO = 100;
	jogo jogosdisponiveis[MAXTAMANHO + 1];
	int s;

public:
	Loja();

	bool fullL();

	bool emptyL();

	void deploy(jogo novojogo);

	void comprar(TypeKey codigo, Biblioteca &b);

	void reembolsar(jogo &jogo, Biblioteca &b);

	void vercatalogo();

	int searchbyname(std::string x);

	int searchbin(TypeKey codigo);

	bool thiscodeexist(TypeKey cod);
};

#endif