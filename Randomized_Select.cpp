#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int partitionArray(int arr[], int low, int high)
{
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;

            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;
}

int randomizedPartition(int arr[], int low, int high)
{
    int randomIndex = low + rand() % (high - low + 1);

    swap(arr[randomIndex], arr[high]);

    return partitionArray(arr, low, high);
}

int randomizedSelect(int arr[], int low, int high, int k)
{
    if (low == high)
        return arr[low];

    int pivotIndex = randomizedPartition(arr, low, high);

    int rank = pivotIndex - low + 1;

    if (k == rank)
        return arr[pivotIndex];

    else if (k < rank)
        return randomizedSelect(arr, low, pivotIndex - 1, k);

    else
        return randomizedSelect(
            arr,
            pivotIndex + 1,
            high,
            k - rank
        );
}


int main()
{
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Array size must be positive." << endl;
        return 0;
    }

    int* arr = new int[n];

    cout << "Enter " << n << " elements:" << endl;

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int k;
    cout << "Enter k (1 to " << n << "): ";
    cin >> k;

    if (k < 1 || k > n)
    {
        cout << "Invalid value of k." << endl;

        delete[] arr;
        return 0;
    }

    srand(time(0));

    int result = randomizedSelect(arr, 0, n - 1, k);

    cout << "\nThe " << k << "-th smallest element is: "
         << result << endl;

    delete[] arr;

    return 0;
}
