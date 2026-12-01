#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

int partitionArray(vector<int>& arr, int low, int high, long long& comparisons)
{
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        comparisons++;

        if (arr[j] <= pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;
}

void randomizedQuickSort(vector<int>& arr, int low, int high,
                         long long& comparisons, mt19937& rng)
{
    if (low >= high)
        return;

    uniform_int_distribution<int> dist(low, high);
    int randomIndex = dist(rng);

    swap(arr[randomIndex], arr[high]);

    int pivotIndex = partitionArray(arr, low, high, comparisons);

    randomizedQuickSort(arr, low, pivotIndex - 1, comparisons, rng);
    randomizedQuickSort(arr, pivotIndex + 1, high, comparisons, rng);
}

vector<int> generateInput(int n, mt19937& rng)
{
    vector<int> arr(n);

    uniform_int_distribution<int> valueDist(1, 1000000);

    for (int i = 0; i < n; i++)
    {
        arr[i] = valueDist(rng);
    }

    return arr;
}

int main()
{
    mt19937 rng(123456);

    ofstream csvFile("randomized_quick_sort.csv");

    if (!csvFile)
    {
        cerr << "Error: Could not create randomized_quick_sort.csv" << endl;
        return 1;
    }

    csvFile << "n,comparisons,nlogn\n";

    for (int test = 0; test < 100; test++)
    {
        int n = static_cast<int>(
            round(30.0 + test * (1000.0 - 30.0) / 99.0)
        );

        vector<int> arr = generateInput(n, rng);

        long long comparisons = 0;

        randomizedQuickSort(arr, 0, n - 1, comparisons, rng);

        double nlogn = n * log2(static_cast<double>(n));

        csvFile << n << ","
                << comparisons << ","
                << fixed << setprecision(4) << nlogn << "\n";
    }

    csvFile.close();

    cout << "Randomized Quick Sort experiment completed successfully." << endl;
    cout << "100 inputs were tested with sizes from 30 to 1000." << endl;
    cout << "CSV file generated: randomized_quick_sort.csv" << endl;

    return 0;
}
