#include "single_linked_list.h"
#include <iostream>
#include <stdexcept>

void SingleLinkedList::init() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

bool SingleLinkedList::is_empty() {
    return head == nullptr;
}

void SingleLinkedList::add_front(int val) {
    Node* simpul_baru = new Node{val, head};
    if (is_empty()) {
        head = tail = simpul_baru;
        simpul_baru->next = head;
    } else {
        head = simpul_baru;
        tail->next = head;
    }
    size++;
}

void SingleLinkedList::add_back(int val) {
    if (is_empty()) {
        add_front(val);
        return;
    }
    Node* simpul_baru = new Node{val, head};
    tail->next = simpul_baru;
    tail = simpul_baru;
    size++;
}

void SingleLinkedList::add_idx(int val, int idx) {
    if (idx < 0 || idx > size) throw std::out_of_range("Index out of range");
    if (idx == 0) { add_front(val); return; }
    if (idx == size) { add_back(val); return; }

    Node* penunjuk_skrg = head;
    for (int i = 0; i < idx - 1; i++) {
         penunjuk_skrg = penunjuk_skrg->next;
    }
    Node* simpul_baru = new Node{val, penunjuk_skrg->next};
    penunjuk_skrg->next = simpul_baru;
    size++;
}

void SingleLinkedList::delete_front() {
    if (is_empty()) throw std::underflow_error("List is empty");

    Node* target_hapus = head;
    if (head == tail) {
        head = tail = nullptr;
    } else {
        head = head->next;
        tail->next = head;
    }
    delete target_hapus;
    size--;
}

void SingleLinkedList::delete_back() {
    if (is_empty()) throw std::underflow_error("List is empty");

    if (head == tail) {
        delete_front();
    } else {
        Node* penunjuk_skrg = head;
        while (penunjuk_skrg->next != tail) {
            penunjuk_skrg = penunjuk_skrg->next;
        }
        delete tail;
        tail = penunjuk_skrg;
        tail->next = head;
        size--;
    }
}

void SingleLinkedList::delete_idx(int idx) {
    if (idx < 0 || idx >= size) throw std::out_of_range("Index out of range");
    if (idx == 0) { delete_front(); return; }
    if (idx == size - 1) { delete_back(); return; }

    Node* penunjuk_skrg = head;
    for (int i = 0; i < idx - 1; i++) {
        penunjuk_skrg = penunjuk_skrg->next;
    }
    Node* target_hapus = penunjuk_skrg->next;
    penunjuk_skrg->next = target_hapus->next;
    delete target_hapus;
    size--;
}

void SingleLinkedList::display() {
    if (is_empty()) {
        std::cout << std::endl;
        return;
    }
    Node* penunjuk_bantu = head;
    for (int i = 0; i < size; i++) {
        std::cout << penunjuk_bantu->data << " ";
        penunjuk_bantu = penunjuk_bantu->next;
    }
    std::cout << std::endl;
}

int SingleLinkedList::get(int idx) {
    if (idx < 0 || idx >= size) throw std::out_of_range("Index out of range");
    
    Node* penunjuk_bantu = head;
    for (int i = 0; i < idx; i++) {
        penunjuk_bantu = penunjuk_bantu->next;
    }
    return penunjuk_bantu->data;
}

void SingleLinkedList::set(int val, int idx) {
    if (idx < 0 || idx >= size) throw std::out_of_range("Index out of range");

    Node* penunjuk_bantu = head;
    for (int i = 0; i < idx; i++) {
        penunjuk_bantu = penunjuk_bantu->next;
    }
    penunjuk_bantu->data = val;
}

void SingleLinkedList::clear() {
    while (!is_empty()) {
        delete_front();
    }
}
