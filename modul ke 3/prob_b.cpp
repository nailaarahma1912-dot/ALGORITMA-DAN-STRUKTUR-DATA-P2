#include "single_linked_list.h"
#include <iostream>

int main() {
    int total_batu;
    long long lompatan_awal;

    if (!(std::cin >> total_batu >> lompatan_awal)) return 0;

    SingleLinkedList daftar_batu;
    daftar_batu.init();

    for (int i = 0; i < total_batu; i++) {
        int nilai_batu;
        std::cin >> nilai_batu;
        daftar_batu.add_back(nilai_batu);
    }

    int ptr_indeks_sekarang = 0;
    long long lompatan_sekarang = lompatan_awal;

    while (daftar_batu.size > 1) {
        long long indeks_target = (ptr_indeks_sekarang + lompatan_sekarang - 1) % daftar_batu.size;

        if (indeks_target < 0) indeks_target += daftar_batu.size;

        int batu_hancur = daftar_batu.get(indeks_target);
        daftar_batu.delete_idx(indeks_target);

        if (batu_hancur % 2 == 0) {
            lompatan_sekarang++;
        } else {
            lompatan_sekarang--;
        }

        if (lompatan_sekarang <= 0) {
            lompatan_sekarang = lompatan_awal;
        }

        ptr_indeks_sekarang = indeks_target;
        if (ptr_indeks_sekarang >= daftar_batu.size) {
            ptr_indeks_sekarang = 0;
        }
    }

    std::cout << daftar_batu.get(0) << std::endl;
    daftar_batu.clear();

    return 0;
}
