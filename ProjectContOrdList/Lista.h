#ifndef LISTAORDCONT_H
#define LISTAORDCONT_H

typedef int ListEntry;

class Lista {
private:
	static const int MAXTAMANHO = 100;
	int s;
	int lista[MAXTAMANHO + 1];

public:

	bool full();

	bool empty();
	
	int size();

	void insert(ListEntry x);

	void remove(ListEntry& x);

	void setMAXTAMANHO(int x);

	int getMAXTAMANHO();

};

#endif
