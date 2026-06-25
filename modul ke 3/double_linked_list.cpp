#include "double_linked_list.h"
#include <iostream>
#include <stdexcept>

void DoubleLinkedList::init() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

bool DoubleLinkedList::is_empty() {
    return head == nullptr;
}

void DoubleLinkedList::add_front(char val) {
    Node* simpul_baru = new Node;
    simpul_baru->data = val;

    if (is_empty()) {
        head = tail = simpul_baru;
        head->next = head;
        head->prev = head;
    } else {
        simpul_baru->next = head;
        simpul_baru->prev = tail; 
        head->prev = simpul_baru;
        tail->next = simpul_baru;
        head = simpul_baru;
    }
    size++;
}

void DoubleLinkedList::add_back(char val) {
    Node* simpul_baru = new Node;
    simpul_baru->data = val;

    if (is_empty()) {
        head = tail = simpul_baru;
        head->next = head;
        head->prev = head;
    } else {
        simpul_baru->prev = tail;
        simpul_baru->next = head; 
        tail->next = simpul_baru;
        head->prev = simpul_baru;
        tail = simpul_baru;
    }
    size++;
}

void DoubleLinkedList::add_idx(char val, int idx) {
    if (idx < 0 || idx > size) return;

    if (idx == 0) {
        add_front(val);
        return;
    }
    if (idx == size) {
        add_back(val);
        return;
    }

    Node* petunjuk = head;
    for (int i = 0; i < idx - 1; i++) {
        petunjuk = petunjuk->next;
    }

    Node* simpul_baru = new Node;
    simpul_baru->data = val;
    simpul_baru->next = petunjuk->next;
    simpul_baru->prev = petunjuk;
    
    petunjuk->next->prev = simpul_baru;
    petunjuk->next = simpul_baru;
    size++;
}

void DoubleLinkedList::delete_front() {
    if (is_empty()) return;

    Node* hapus_simpul = head;
    if (size == 1) {
        head = tail = nullptr;
    } else {
        head = head->next;
        head->prev = tail; 
        tail->next = head;
    }
    delete hapus_simpul;
    size--;
}

void DoubleLinkedList::delete_back() {
    if (is_empty()) return;

    Node* hapus_simpul = tail;
    if (size == 1) {
        head = tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = head; 
        head->prev = tail; 
    }
    delete hapus_simpul;
    size--;
}

void DoubleLinkedList::delete_idx(int idx) {
    if (idx < 0 || idx >= size) return;

    if (idx == 0) {
        delete_front();
        return;
    }
    if (idx == size - 1) {
        delete_back();
        return;
    }

    Node* hapus_simpul = head;
    for (int i = 0; i < idx; i++) {
        hapus_simpul = hapus_simpul->next;
    }

    hapus_simpul->prev->next = hapus_simpul->next;
    hapus_simpul->next->prev = hapus_simpul->prev;

    delete hapus_simpul;
    size--;
}

void DoubleLinkedList::display() {
    if (is_empty()) return;

    Node* ptr_temp = head;
    do {
        std::cout << ptr_temp->data << " ";
        ptr_temp = ptr_temp->next;
    } while (ptr_temp != head); 
    
    std::cout << std::endl;
}

char DoubleLinkedList::get(int idx) {
    if (idx < 0 || idx >= size) throw std::out_of_range("Index");

    Node* ptr_temp = head;
    for (int i = 0; i < idx; i++) {
        ptr_temp = ptr_temp->next;
    }
    return ptr_temp->data;
}

void DoubleLinkedList::set(char val, int idx) {
    if (idx < 0 || idx >= size) throw std::out_of_range("Index");

    Node* ptr_temp = head;
    for (int i = 0; i < idx; i++) {
        ptr_temp = ptr_temp->next;
    }
    ptr_temp->data = val;
}

void DoubleLinkedList::clear() {
    while (!is_empty()) {
        delete_front();
    }
}
