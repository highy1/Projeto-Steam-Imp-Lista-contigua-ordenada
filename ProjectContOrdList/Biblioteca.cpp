#include "Biblioteca.h"
#include <iostream>

using namespace std;

Biblioteca::Biblioteca(): s(0), wallet(0) {}

bool Biblioteca::full() {
	return s == MAXTAMANHO;
}

bool Biblioteca::empty() {
	return s == 0;
}

int Biblioteca::size() {
	return s;
}

int Biblioteca::balance() {
	return wallet;
}

void Biblioteca::addfunds(int x) {
	if (x < 0) x = 0 - x;
	wallet = wallet + x;
}

void Biblioteca::spendfunds(int c) {
	wallet = wallet - c;
}

void Biblioteca::insert(jogo jogo) {
	if (!full()) {
			int pos = 1;
			while (pos <= s && jogo.codigo > entry[pos].codigo) {
				pos++;
			}

			for (int i = s + 1; i > pos; i--) {
				entry[i] = entry[i - 1];
			}

			entry[pos] = jogo;
			s++;
	}
	return;
}

int Biblioteca::searchbin(TypeKey codigo) {
	int inicio = 1;
	int fim = s;

	while (inicio <= fim) {
		int meio = (inicio + fim) / 2;

		if (entry[meio].codigo == codigo) {
			return meio;
		}
		else if (codigo > entry[meio].codigo) {
			inicio = meio + 1;
		}
		else {
			fim = meio - 1;
		}
	}

	return -1;
}

void Biblioteca::remove(TypeKey chave) {
	if (!empty()) {
		int pos = searchbin(chave);

		for (int i = pos; i < s; i++) {
			entry[i] = entry[i + 1];
		}
		s--;
	}

	return;	
}

void Biblioteca::displaygame(int x) {
	if (!empty()) {
		if (x > 0 && x <= s)
		{
			cout << "Jogo: " << entry[x].titulo << endl;
			cout << "Preco pago: " << entry[x].preco << endl;
			cout << "Genero: " << entry[x].genero << endl;
			cout << "Codigo do jogo: " << entry[x].codigo << endl;
		}
		else {
			cout << "Insira um jogo válido!" << endl;
		}
	}
}

void Biblioteca::displaybib() {
	if (!empty()) {
		cout << endl;
		for (int i = 1; i <= s; i++) {
			cout << i << ". " << entry[i].titulo << endl;
		}
	}
	else {
		cout << "Sua biblioteca esta vazia!" << endl;
	}
}


void Biblioteca::searchbyindice(int indice, jogo &encontrar) {

	jogo jogo_erro;
	jogo_erro.codigo = 0;

	if (indice <= s && indice > 0) {
		encontrar = entry[indice];
	}
	else {
		encontrar = jogo_erro;
	}
}