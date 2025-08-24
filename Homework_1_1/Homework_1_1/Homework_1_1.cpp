#include <iostream>
#include <thread>
#include <chrono>
#include <locale.h>
using namespace std;

void ClientManager(int& count,int& maxCount) {
	while (count != maxCount) {
		this_thread::sleep_for(1s);
		count++;
		cout << "Клиент добавился в очередь. В данный момент в очереди " << count << " из максимально возможных " << maxCount << endl;
	}
}

void OperatorManager(int& count, int& maxCount) {
	while (count != 0) {
		this_thread::sleep_for(2s);
		count--;
		cout << "Оператор удалил клиента из очереди. В данный момент в очереди " << count << " из максимально возможных " << maxCount << endl;
	}
}


int main() {
	setlocale(LC_ALL, "Rus");
	int countClient = 0, maxCountClient;`1
	cout << "Введите максимальное количество клиентов: ";
	cin >> maxCountClient;
	thread clientM(ClientManager, ref(countClient), ref(maxCountClient));
	this_thread::sleep_for(1s);
	thread operatorM(OperatorManager, ref(countClient), ref(maxCountClient));
	clientM.join();
	operatorM.join();
	return 0;
}