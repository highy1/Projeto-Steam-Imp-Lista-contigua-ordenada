#include "Loja.h"
#include <iostream>

using namespace std;

Loja::Loja() {
	jogosdisponiveis[1].titulo = "The Witcher 3";
	jogosdisponiveis[1].preco = 70;
	jogosdisponiveis[1].genero = "RPG, MUNDO ABERTO";
	jogosdisponiveis[1].codigo = 101285;

	jogosdisponiveis[2].titulo = "GTA V";
	jogosdisponiveis[2].preco = 100;
	jogosdisponiveis[2].genero = "ACAO, MUNDO ABERTO";
	jogosdisponiveis[2].codigo = 182346;

	jogosdisponiveis[3].titulo = "Counter-Strike";
	jogosdisponiveis[3].preco = 60;
	jogosdisponiveis[3].genero = "FPS";
	jogosdisponiveis[3].codigo = 193748;

	jogosdisponiveis[4].titulo = "Resident Evil 4";
	jogosdisponiveis[4].preco = 150;
	jogosdisponiveis[4].genero = "TERROR";
	jogosdisponiveis[4].codigo = 284716;

	jogosdisponiveis[5].titulo = "Minecraft";
	jogosdisponiveis[5].preco = 80;
	jogosdisponiveis[5].genero = "SANDBOX";
	jogosdisponiveis[5].codigo = 317865;

	jogosdisponiveis[6].titulo = "The Last of Us I";
	jogosdisponiveis[6].preco = 180;
	jogosdisponiveis[6].genero = "ACAO/TERROR";
	jogosdisponiveis[6].codigo = 473829;

	jogosdisponiveis[7].titulo = "God of War";
	jogosdisponiveis[7].preco = 160;
	jogosdisponiveis[7].genero = "ACAO";
	jogosdisponiveis[7].codigo = 539104;

	jogosdisponiveis[8].titulo = "Mortal Kombat I";
	jogosdisponiveis[8].preco = 190;
	jogosdisponiveis[8].genero = "LUTA";
	jogosdisponiveis[8].codigo = 625437;

	jogosdisponiveis[9].titulo = "Elden Ring";
	jogosdisponiveis[9].preco = 220;
	jogosdisponiveis[9].genero = "RPG";
	jogosdisponiveis[9].codigo = 748291;

	jogosdisponiveis[10].titulo = "Silent Hill 2";
	jogosdisponiveis[10].preco = 200;
	jogosdisponiveis[10].genero = "TERROR";
	jogosdisponiveis[10].codigo = 912397;

	s = 10;
}

bool Loja::fullL() {
	return s == MAXTAMANHO;
}

bool Loja::emptyL() {
	return s == 0;
}

void Loja::deploy(jogo jogonovo) {
	if (!fullL()) {
			int pos = 1;
			while (pos <= s && jogonovo.codigo > jogosdisponiveis[pos].codigo) {
				pos++;
			}

			for (int i = s + 1; i > pos; i--) {
				jogosdisponiveis[i] = jogosdisponiveis[i - 1];
			}

			jogosdisponiveis[pos] = jogonovo;
			s++;
	}
	else {
		cout << "A loja esta cheia! Nao foi possivel adicionar seu jogo a loja." << endl;
	}

}

void Loja::comprar(TypeKey codigo, Biblioteca &b) {
	if (!emptyL()) {
		int pos = searchbin(codigo);
		if (pos != -1) {
			if (b.balance() < jogosdisponiveis[pos].preco) {
				cout << "Nao foi possivel realizar a compra pois voce nao tem saldo o suficiente!\n";
				cout << "Seu saldo atual e de " << b.balance() << " reais." << endl;
			}
			else {
				b.insert(jogosdisponiveis[pos]);
				b.spendfunds(jogosdisponiveis[pos].preco);

				for (int i = pos; i < s; i++) {
					jogosdisponiveis[i] = jogosdisponiveis[i + 1];
				}
				s--;
			}
		}
		else {
			cout << "Jogo com codigo: " << codigo << " nao encontrado!" << endl;
		}
	}
	else {
		cout << "A loja esta vazia! Nao e possivel comprar jogos por enquanto." << endl;
	}
}

void Loja::reembolsar(jogo &jogo, Biblioteca &b) {
	if (!fullL()) {
		int pos = 1;
		while (pos <= s && jogo.codigo > jogosdisponiveis[pos].codigo) {
			pos++;
		}

		for (int i = s + 1; i > pos; i--) {
			jogosdisponiveis[i] = jogosdisponiveis[i - 1];
		}

		jogosdisponiveis[pos] = jogo;
		s++;
		b.remove(jogo.codigo);
		b.addfunds(jogo.preco);
	}
	else {
		cout << "Nao foi possivel reembolsar seu jogo pois o armazenamento de jogos da loja esta cheio." << endl;
	}
}

void Loja::vercatalogo() {
	for (int i = 1; i <= s; i++) {
		cout << "Jogo: " << jogosdisponiveis[i].titulo << endl;
		cout << "Preco: " << jogosdisponiveis[i].preco << " BRL" << endl;
		cout << "Genero: " << jogosdisponiveis[i].genero << endl;
		cout << "Codigo: " << jogosdisponiveis[i].codigo << endl;
		if(i != s) cout << "\n\n\n";
		if (i == s) cout << "\n";
	}
}

int Loja::searchbyname(string x) {

	for (int i = 1; i <= s; i++) {
		if (jogosdisponiveis[i].titulo == x) {
			return jogosdisponiveis[i].codigo;
		}
	}

	cout << "Jogo com titulo: " << x << " nao foi encontrado na loja!" << endl;
	return -1;
}

int Loja::searchbin(TypeKey codigo) {
	int inicio = 1;
	int fim = s;

	while (inicio <= fim) {
		int meio = (inicio + fim) / 2;

		if (jogosdisponiveis[meio].codigo == codigo) {
			return meio;
		}
		else if (codigo > jogosdisponiveis[meio].codigo) {
			inicio = meio + 1;
		}
		else {
			fim = meio - 1;
		}

	}
	return -1;
}

bool Loja::thiscodeexist(TypeKey cod) {
	if (!emptyL()) {
		for (int i = 1; i <= s; i++) {
			if (jogosdisponiveis[i].codigo == cod) {
				return true;
			}
		}
		return false;
	}

	return false;

}