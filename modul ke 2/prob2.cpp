#include "queue.h"
#include <iostream>


using namespace std;

int main() {
    int n, k;
    if (!(cin >> n >> k)) return 0;

    int arr[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Jika k <= 0 atau k > n, tidak ada jendela yang bisa dibentuk
    if (k <= 0 || k > n) return 0;

    Queue q;
    init(&q);

    long long current_sum = 0;

    // 1. Isi jendela pertama (k elemen pertama)
    for (int i = 0; i < k; i++) {
        enqueue(&q, arr[i]);
        current_sum += arr[i];
    }
    cout << current_sum;

    // 2. Geser jendela ke kanan
    for (int i = k; i < n; i++) {
        // Ambil nilai yang paling depan untuk dikurangi dari total
        int keluar = front(&q);
        dequeue(&q);

        // Masukkan nilai baru
        enqueue(&q, arr[i]);

        // Update jumlah: (jumlah lama - nilai keluar + nilai masuk)
        current_sum = current_sum - keluar + arr[i];

        cout << " " << current_sum;
    }

    cout << endl;
    return 0;
}