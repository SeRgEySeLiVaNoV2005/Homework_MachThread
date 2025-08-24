#pragma once
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <random>
#include <math.h>

using namespace std;

class Manager {
private:
	void CreateRandomVector(vector<int>& vec);
	vector<int> vec1, vec2;
	void SumElementsVector(vector<int>::iterator begin, vector<int>::iterator end);
	void OutputResults();
	void Logic(int countThread, int sizeVec);
	int sum = 0;
public:
	Manager();
	~Manager();
};