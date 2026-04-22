#include <iostream>
#include <Windows.h>
using namespace std;

struct elem {
	int key;
	elem* next;
} *start = NULL;

void init(); //прототип
void add_e(int n); //прототип
void del_div_k(int k); //прототип
void list();  //прототип

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int num, k;

	//Инициализираме списъка.
	init();
	cout << "Въведете елементи на списъка (0 за край):\n";
	cin >> num;
	while (num != 0) {
		add_e(num);
		cin >> num;
	}

	//Показваме списъка преди изтриването.
	cout << "\nОригинален списък: ";
	list();

	cout << "Въведете к (изтриване на елементи кратни на к): ";
	cin >> k;

	del_div_k(k);

	//Показваме списъка след изтриването.
	cout << "Списък след изтриване: ";
	list();

	system("pause");
	return 0;
}

//Инициализация
void init() {
	start = NULL;
}

//Добавяне на елемент в края на списъка
void add_e(int n) {
	elem* p = start;
	elem* q = new elem;
	q->key = n;
	q->next = NULL;

	if (start) {
		while (p->next)
			p = p->next;
		p->next = q;
	}
	else {
		start = q;
	}
}

//Изключва всички елементи кратни на к
void del_div_k(int k) {
	//проверка за невъзможно деление на 0
	if (k == 0) {
		cout << "k не може да бъде 0!\n";
		return;
	}

	//изтриваме кратните елементи в началото на списъка
	while (start != NULL && start->key % k == 0) {
		elem* p = start;
		start = start->next;
		delete p;
		cout << "Изтрито: " << p->key << "\n";
	}


	if (start == NULL) return;

	elem* prev = start;
	elem* curr = start->next;

	while (curr != NULL) {
		if (curr->key % k == 0) {
			prev->next = curr->next;
			delete curr;
			curr = prev->next;
		}
		else {
			prev = curr;
			curr = curr->next;
		}
	}
}

void list() {
	elem* p = start;
	if (start) {
		while (p) {
			cout << p->key << " ";
			p = p->next;
		}
	}
	else {
		cout << "Празен списък: ";
	}
	cout << " \n\n";
}