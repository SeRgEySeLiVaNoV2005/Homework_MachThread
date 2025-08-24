#include "Manager.h"

Manager::Manager() {
	OutputResults();
}

void Manager::Logic(int countThread, int sizeVec) {
	vector<thread> vecThread(countThread);
	vec1.resize(sizeVec);
	vec2.resize(sizeVec);
	CreateRandomVector(vec1);
	CreateRandomVector(vec2);
	vec1.insert(vec1.end(), vec2.begin(), vec2.end());
	for (int i = 0; i < vecThread.size(); i++) {
		vecThread[i] = thread(&Manager::SumElementsVector,this, vec1.begin() + int(vec1.size() / countThread) * i, vec1.begin() + int(vec1.size() / countThread) * (i + 1));
	}

	for (auto& threads : vecThread) {
		threads.join();
	}


}

void Manager::CreateRandomVector(vector<int>& vec) {
	mt19937 gen;
	uniform_int_distribution<int> dis(0, 1'000'000);
	auto randNum([=]() mutable {return dis(gen); });
	generate(vec.begin(), vec.end(), randNum);
}

//Суммирует элементы вектора не включая конец
void Manager::SumElementsVector(vector<int>::iterator begin,vector<int>::iterator end) {
	while (begin != end) {
		sum += *begin;
		begin++;
	}
}

void Manager::OutputResults() {
	vector<vector<chrono::duration<double>>> res(5, vector<chrono::duration<double>>(4));
	int c = 10;
	for (int row = 0; row < res.size(); row++) {
		cout << "Количество потоков: " << pow(2, row) << "   ";
		for (int values = 0; values < 4; values++) {
			auto start = chrono::steady_clock::now();
			Logic(pow(2, row), pow(c, values + 1));
			auto end = chrono::steady_clock::now();
			res[row][values] = end - start;
			cout << "   " << res[row][values].count();
		}
		cout << endl;
	}
}


Manager::~Manager() {
	vec1.clear();
	vec2.clear();
}