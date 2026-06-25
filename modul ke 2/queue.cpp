#include "queue.h"
#include <stdexcept>

// 1. Inisialisasi Queue
void init(Queue* q) {
    // Awalnya front dan rear tidak menunjuk ke mana pun (nullptr)
    q->front = nullptr;
    q->rear = nullptr;
}

// 2. Cek apakah Queue kosong
bool isEmpty(const Queue* q) {
    return q->front == nullptr;
}

// 3. Cek apakah Queue penuh
bool isFull(const Queue* q) {
    if (isEmpty(q)) return false;
    // Penuh jika rear sudah menunjuk ke elemen terakhir array
    return (q->rear == &(q->data[MAX - 1]));
}

// 4. Menambah elemen ke antrean (di belakang)
void enqueue(Queue* q, int value) {
    if (isFull(q)) {
        throw std::overflow_error("Queue Overflow: Antrean penuh!");
    }

    if (isEmpty(q)) {
        // Jika pertama kali isi, front dan rear menunjuk ke elemen pertama
        q->front = &(q->data[0]);
        q->rear = &(q->data[0]);
    } else {
        // Geser pointer rear ke alamat memori berikutnya
        q->rear++;
    }
    
    // Isi nilai di alamat yang ditunjuk rear
    *(q->rear) = value;
}

// 5. Menghapus elemen dari antrean (di depan)
void dequeue(Queue* q) {
    if (isEmpty(q)) {
        throw std::underflow_error("Queue Underflow: Antrean kosong!");
    }

    if (q->front == q->rear) {
        // Jika hanya ada satu elemen, setelah dihapus jadi kosong
        q->front = nullptr;
        q->rear = nullptr;
    } else {
        // Geser pointer front ke alamat berikutnya (maju)
        q->front++;
    }
}

// 6. Melihat elemen paling depan
int front(const Queue* q) {
    if (isEmpty(q)) {
        throw std::runtime_error("Queue Empty: Tidak ada elemen di depan.");
    }
    return *(q->front);
}

// 7. Melihat elemen paling belakang
int back(const Queue* q) {
    if (isEmpty(q)) {
        throw std::runtime_error("Queue Empty: Tidak ada elemen di belakang.");
    }
    return *(q->rear);
}