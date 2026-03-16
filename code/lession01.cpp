#include <iostream>
using namespace std;

int main()
{
    // bài tập: Nhập vào 1 mảng số nguyên 5 phần tử, tĩnh trung bình công và in ra phần tử nhỏ nhất, lớn nhất
    int arr[5];
    for (int i = 0; i < 5; i++)
    {
        cout << "Nhập vào phần tử thứ " << i + 1 << ": ";
        cin >> arr[i];
    }
    for (int i = 0; i < 5; i++)
    {
        cout << "arr[" << i << "] = " << arr[i] << "  ";
    }

    // tính trung bình cộng.
    int sum = 0;
    int min = arr[0];
    int max = arr[0];
    for (int i = 0; i < 5; i++)
    {
        sum = sum + arr[i];
        if (arr[i] < min)
        {
            min = arr[i];
        }
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    cout << "\nTrung bình cộng: " << sum / 5 << "\n";
    cout << "Phần tử nhỏ nhất: " << min << "\n";
    cout << "Phần tử lớn nhất: " << max << "\n";

    return 0;
}