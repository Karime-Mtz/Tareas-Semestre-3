// Karime Martinez
#ifndef HASH_H_
#define HASH_H_

#include <string>
#include <sstream>

template <class Key, class Value>
class Quadratic {
private:
	unsigned int (*func) (const Key);
	unsigned int size;
	unsigned int count;

	Key *keys;
	Key initialValue;
	Value *values;

	long indexOf(const Key) const;

public:
	Quadratic(unsigned int, Key, unsigned int (*f) (const Key)) ;
	~Quadratic();
	bool put(Key, Value) ;
	Value get(const Key) ;
	std::string toString() const;
};

template <class Key, class Value>
Quadratic<Key, Value>::Quadratic(unsigned int sze, Key init, unsigned int (*f) (const Key))  {
	size = sze;
	// cuando utilizas corchetes creas un arreglo
	keys = new Key[size];
	initialValue = init;
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = init;
	}
	values = new Value[size];
	for (int i = 0; i  < sze; i++){
        values[i] = 0;
    }

	func = f;
	count = 0;
}

template <class Key, class Value>
Quadratic<Key, Value>::~Quadratic() {
	delete [] keys;
	keys = 0;
	delete [] values;
	values = 0;
	size = 0;
	func = 0;
	count = 0;
}

template <class Key, class Value>
long Quadratic<Key, Value>::indexOf(const Key k) const {
	// llave
	unsigned int start = func(k) % size;
	for (unsigned int j = 0; j < size; j++) {
		// empieza en 0  para que primero se vaya al correspondiente 
		// y cheque si hay colisiones
		unsigned int idx = (start + j * j) % size;
		if (keys[idx] == k) {
			return idx;
		}
	}
	return -1;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::put(Key k, Value v) {
	// en caso de que ya exista una llave con un valor y se sobreescriba el nuevo
	long pos = indexOf(k);
	if (pos != -1) {
		values[pos] = v;
		return true;
	}

	// en caso de que no haya ninguna llave igual todavía
	unsigned int start = func(k) % size;
	for (unsigned int j = 0; j < size; j++) {
		unsigned int idx = (start + j * j) % size;
		if (keys[idx] == initialValue) {
			keys[idx] = k;
			values[idx] = v;
			count++;
			return true;
		}
	}
	return false;
}

template <class Key, class Value>
Value Quadratic<Key, Value>::get(const Key k)  {
	unsigned int i, start;
	long pos;

	pos = indexOf(k);
	if (pos != -1) {
		return values[pos];
	}
    return -1;
}

template <class Key, class Value>
std::string Quadratic<Key, Value>::toString() const {
	std::stringstream aux;

	for (unsigned int i = 0; i < size; i++) {
		if (keys[i] != initialValue) {
			aux << "(" << i << " " << keys[i] << " : " << values[i] << ") ";
		}
	}
	return aux.str();
}

#endif