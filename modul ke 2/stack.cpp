#include "stack.h"
#include <stdexcept> // Diperlukan untuk menggunakan throw exception

// 1. Inisialisasi Stack
void init(Stack* s) {
    s->top = nullptr; // Awalnya pointer top tidak menunjuk ke mana pun
}

// 2. Cek apakah Stack kosong
bool isEmpty(const Stack* s) {
    return s->top == nullptr;
}

// 3. Cek apakah Stack penuh
bool isFull(const Stack* s) {
    // Jika kosong, pasti tidak penuh
    if (isEmpty(s)) return false;
    // Stack penuh jika top menunjuk ke elemen terakhir array (index MAX-1)
    return (s->top == &(s->data[MAX - 1]));
}

// 4. Menambah elemen ke Stack
void push(Stack* s, int value) {
    if (isFull(s)) {
        throw std::overflow_error("Stack Overflow: Kapasitas penuh!");
    }
    
    if (isEmpty(s)) {
        // Jika pertama kali isi, arahkan ke index 0
        s->top = &(s->data[0]);
    } else {
        // Jika sudah ada isinya, geser pointer ke alamat berikutnya
        s->top++;
    }
    
    // Isi data ke alamat yang sedang ditunjuk top
    *(s->top) = value;
}

// 5. Menghapus elemen teratas
void pop(Stack* s) {
    if (isEmpty(s)) {
        throw std::underflow_error("Stack Underflow: Stack kosong!");
    }

    if (s->top == &(s->data[0])) {
        // Jika elemen yang dihapus adalah elemen terakhir, balikkan ke nullptr
        s->top = nullptr;
    } else {
        // Geser pointer mundur ke elemen di bawahnya
        s->top--;
    }
}

// 6. Melihat elemen teratas tanpa menghapus
// WAJIB pakai 'const' agar cocok dengan deklarasi di stack.h
int peek(const Stack* s) {
    if (isEmpty(s)) {
        throw std::runtime_error("Stack Empty: Tidak ada data!");
    }
    return *(s->top);
}