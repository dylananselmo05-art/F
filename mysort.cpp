// Name: Dylan Anselmo
// Class (CECS 325-01)
// Project Name: Prog 4 - Threads
// Due Date (04/16/2026)
//
// I certify that this program is my own original work. I did not copy any part of
// this program from any other source including inappropriate AI use. I did not
// share
// this program with anyone. I further certify that I typed each and every line of
// code in this program.

#include <iostream>
#include <fstream>
#include <thread>
#include <string>
#include <mutex>

using namespace std;

const int THREAD_COUNT = 16;

long long totalSwaps = 0;
mutex swapMutex;

void bubble(int arr[], int start, int end, int processNum) {
	long long localSwaps = 0;

	for (int pass = start; pass < end - 1; pass++) {
		bool swapped = false;

		for (int i = start; i < end - 1 - (pass - start); i++) {
			if (arr[i] > arr[i + 1]) {
				int temp = arr[i];
				arr[i] = arr[i + 1];
				arr[i + 1] = temp;
				localSwaps++;
				swapped = true;
			}
		}

		if (!swapped) {
			break;
		}
	}
	cout << "Process " << processNum << " swap count:" << localSwaps << "\n";

	lock_guard<mutex> lock(swapMutex);
	totalSwaps += localSwaps;
}

void mergeSections(int arr[], int leftStart, int leftEnd, int rightEnd) {
	int size = rightEnd - leftStart;
	int* temp = new int[size];

	int i = leftStart;
	int j = leftEnd;
	int k = 0;

	while (i < leftEnd && j < rightEnd) {
		if (arr[i] <= arr[j]) {
			temp[k++] = arr[i++];
		} else {
			temp[k++] = arr[j++];
		}
	}

	while (i < leftEnd) {
		temp[k++] = arr[i++];
	}

	while (j < rightEnd) {
		temp[k++] = arr[j++];
	}

	for (int m = 0; m < size; m++) {
		arr[leftStart + m] = temp[m];
	}

	delete[] temp;
}

int main(int argc, char* argv[]) {
	if (argc !=3 && argc !=4) {
		cerr << "Error: Usage: mysort inputfile outputfile [-test]\n";
		return 1;
	}

	bool testMode = false;
	if (argc == 4) {
		if (string(argv[3]) == "-test") {
			testMode = true;
		} else {
			cerr << "Error: Argument must be -test\n";
			return 1;
		}
	}

	string inputName = argv[1];
	string outputName = argv[2];
	int maxCount = testMode ? 10000 : 1000000;

	ifstream in(inputName);
	if (!in) {
		cerr << "Error: Couldn't open input file: " << inputName << "\n";
		return 1;
	}

	int* nums = new int[maxCount];
	int count = 0;
	while (count < maxCount && in >> nums[count]) {
		count++;
	}
	in.close();

	if (count == 0) {
		cerr << "Error: No numbers have been read.\n";
		delete[] nums;
		return 1;
	}

	int starts[THREAD_COUNT];
	int ends[THREAD_COUNT];

	int baseSize = count / THREAD_COUNT;
	int extra = count % THREAD_COUNT;

	int current = 0;
	for (int i = 0; i < THREAD_COUNT; i++) {
		starts[i] = current;
		int thisSize = baseSize + (i < extra ? 1 : 0);
		current += thisSize;
		ends[i] = current;
	}

	thread threads[THREAD_COUNT];

	cout << "Beginning my sort\n";

	for (int i = 0; i < THREAD_COUNT; i++) {
		threads[i] = thread(bubble, nums, starts[i], ends[i], i);
	}

	for (int i = 0; i < THREAD_COUNT; i++) {
		threads[i].join();
	}

	cout << "Swaps Performed:" << totalSwaps << "\n";

	int currentSections = THREAD_COUNT;

	while (currentSections > 1) {
		int newIndex = 0;

		for (int i = 0; i < currentSections; i += 2) {
			if (i + 1 < currentSections) {
				mergeSections(nums, starts[i], ends[i], ends[i + 1]);
				starts[newIndex] = starts[i];
				ends[newIndex] = ends[i + 1];
			} else {
				starts[newIndex] = starts[i];
				ends[newIndex] = ends[i];
			}
			newIndex++;
		}

		currentSections = newIndex;
	}

	ofstream out(outputName);
	if (!out) {
		cerr << "Error: Couldn't open output file: " << outputName << "\n";
		delete[] nums;
		return 1;
	}

	for (int i = 0; i < count; i++) {
		out << nums[i] << "\n";
	}

	out.close();
	delete[] nums;

	return 0;
}
