#include "Manager.h"
#include <locale.h>

int main() {
	setlocale(LC_ALL, "Rus");
	cout << "Количество аппаратных ядер - " << int(thread::hardware_concurrency()) << "\n\n";
	cout << "                   |     1'000   |    10'000   |   100'000   |  1'000'000" << endl;
	cout << "-------------------+-------------+-------------+-------------+-------------" << endl;
	Manager mg;
}