#include <iostream>
#include <windows.h>

using namespace std;

int Min(int* a, const int size, int min, int i)
{
	if (a[i] < min)
		min = a[i];

	if (i < size - 1)
		return Min(a, size, min, i + 1);
	else
		return min;
}

int Sum(int* a, int n, int first, int last, int i) {
	
	if (a[i] > 0) {
			if (first == -1) first = i;
			last = i;
	}

	if (i == n) {
		if (first == -1) return 0;
		if (first == last) return a[first];
		return a[first] + a[last];
	}
	else
		return Sum(a, n, first, last, i + 1);
	
}

void move(int* a, int n, int* temp, int i = 0, int index = 0, int stage = 0) {
	if (i == n) {
		if (stage == 0) {
			move(a, n, temp, 0, index, 1);
			return;
		}

		for (int j = 0; j < n; j++)
			a[j] = temp[j];
		return;
	}

	if (stage == 0 && a[i] == 0)
		temp[index++] = a[i];
	else if (stage == 1 && a[i] != 0)
		temp[index++] = a[i];

	move(a, n, temp, i + 1, index, stage);
}

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int n;
	cout << "введіть кількість елементів масиву n: ";
	cin >> n;

	int* a = new int[n];
	cout << "введіть " << n << " елементів масиву:\n";
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}

	int min = Min(a, n, a[0], 0);
	cout << "мінімальний елемент масиву: " << min << endl;

	int first = -1;
	int last = -1;
	int sum = Sum(a, n, first, last, 0);
	cout << "сума елементів: " << sum << endl;

	int* temp = new int[n];
	move(a, n,temp);
	cout << "масив після перестановки:\n";
	for (int i = 0; i < n; i++) {
		cout << a[i] << " ";
	}
	cout << endl;

	delete[] temp;
	delete[] a;
	return 0;
}