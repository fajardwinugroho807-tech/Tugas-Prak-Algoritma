#include <iostream>
#include <iomanip>
using namespace std;

// STRUCT BAGASI
struct Bagasi {
    int flightTime;
    float berat;
};

// POHON TELUSUR BINER (BST)
struct NodePTB {
    Bagasi data;
    NodePTB* left;
    NodePTB* right;
};

NodePTB* root = NULL;

NodePTB* buatNodePTB(Bagasi b) {
    NodePTB* node = new NodePTB;
    node->data = b;
    node->left = NULL;
    node->right = NULL;
    return node;
}

NodePTB* insertPTB(NodePTB* node, Bagasi b) {
    if (node == NULL) return buatNodePTB(b);
    if (b.flightTime < node->data.flightTime)
        node->left = insertPTB(node->left, b);
    else if (b.flightTime > node->data.flightTime)
        node->right = insertPTB(node->right, b);
    return node;
}

bool adaDiPTB(NodePTB* node, int ft) {
    if (node == NULL) return false;
    if (ft == node->data.flightTime) return true;
    if (ft < node->data.flightTime) return adaDiPTB(node->left, ft);
    return adaDiPTB(node->right, ft);
}

void inorderCetak(NodePTB* node);

void hapusPTB(NodePTB* node) {
    if (node == NULL) return;
    hapusPTB(node->left);
    hapusPTB(node->right);
    delete node;
}

// CIRCULAR QUEUE
const int MAX_QUEUE = 100;

struct CircularQueue {
    Bagasi items[MAX_QUEUE];
    int front;
    int rear;
    int count;
};

CircularQueue cq;

void initQueue(CircularQueue &q) {
    q.front = 0;
    q.rear = -1;
    q.count = 0;
}

bool isQueueEmpty(CircularQueue q) {
    return q.count == 0;
}

bool isQueueFull(CircularQueue q) {
    return q.count == MAX_QUEUE;
}

void enqueue(CircularQueue &q, Bagasi b) {
    if (isQueueFull(q)) return;
    q.rear = (q.rear + 1) % MAX_QUEUE;
    q.items[q.rear] = b;
    q.count++;
}

Bagasi dequeue(CircularQueue &q) {
    Bagasi b = q.items[q.front];
    q.front = (q.front + 1) % MAX_QUEUE;
    q.count--;
    return b;
}

// STACK (Linked List)
struct NodeStack {
    Bagasi data;
    NodeStack* next;
};

NodeStack* topStack = NULL;

bool isStackEmpty() {
    return topStack == NULL;
}

void push(Bagasi b) {
    NodeStack* node = new NodeStack;
    node->data = b;
    node->next = topStack;
    topStack = node;
}

Bagasi pop() {
    Bagasi b = topStack->data;
    NodeStack* temp = topStack;
    topStack = topStack->next;
    delete temp;
    return b;
}

void hapusStack() {
    while (!isStackEmpty()) pop();
}

// HELPER: CETAK BAGASI
void cetakBagasi(Bagasi b) {
    cout << "[Flight:" << setfill('0') << setw(4) << b.flightTime
         << "|Berat:" << fixed << setprecision(1) << b.berat << "kg]";
}

// HELPER: VALIDASI FLIGHT TIME
bool isValidFlightTime(int ft) {
    int menit = ft % 100;
    int jam   = ft / 100;
    if (jam < 0 || jam > 23) return false;
    if (menit < 0 || menit > 59) return false;
    return true;
}


// INORDER PTB
void inorderCetak(NodePTB* node) {
    if (node == NULL) return;
    inorderCetak(node->left);
    cout << "   -> ";
    cetakBagasi(node->data);
    cout << "\n";
    inorderCetak(node->right);
}

void inorderToQueue(NodePTB* node, CircularQueue &q) {
    if (node == NULL) return;
    inorderToQueue(node->left, q);
    enqueue(q, node->data);
    inorderToQueue(node->right, q);
}

// CETAK QUEUE
void cetakQueue(CircularQueue q) {
    if (isQueueEmpty(q)) { cout << "   (Queue Kosong)\n"; return; }
    int i = q.front;
    while (true) {
        cout << "   -> ";
        cetakBagasi(q.items[i]);
        cout << "\n";
        if (i == q.rear) break;
        i = (i + 1) % MAX_QUEUE;
    }
}

// CETAK STACK
void cetakStack() {
    if (isStackEmpty()) { cout << "   (Stack Kosong)\n"; return; }
    NodeStack* curr = topStack;
    while (curr != NULL) {
        cout << "   [TOP] ";
        cetakBagasi(curr->data);
        cout << "\n";
        curr = curr->next;
    }
}

// MENU FUNCTIONS
void menu1() {
    cout << "\n--- Input Data Bagasi Baru ---\n";
    Bagasi b;

    while (true) {
        cout << "Flight Time (Format HHMM, cth: 1430): ";
        cin >> b.flightTime;
        if (!isValidFlightTime(b.flightTime)) {
            cout << "ERROR: Format jam tidak valid (0000 - 2359, menit 00-59).\n";
            continue;
        }
        if (adaDiPTB(root, b.flightTime)) {
            cout << "ERROR: Flight time sudah ada. Gunakan waktu yang unik.\n";
            continue;
        }
        break;
    }

    while (true) {
        cout << "Berat Bagasi (kg, harus > 0): ";
        cin >> b.berat;
        if (b.berat <= 0) {
            cout << "ERROR: Berat harus positif.\n";
            continue; // [REVISI] Diganti dari return menjadi continue agar user bisa input ulang
                      // [REVISI] Dihapus: cin.ignore(), cin.get(), dan return yang menyebabkan
                      //          fungsi langsung keluar tanpa memberi kesempatan input ulang
        }
        break;
    }

    root = insertPTB(root, b);
    cout << "\n-> Data berhasil masuk ke Database PTB.\n";
}

void menu2() {
    cout << "\n--- Isi Database Bagasi (PTB) ---\n";
    if (root == NULL) {
        cout << "   (Database Kosong)\n";
    } else {
        inorderCetak(root);
    }
}

void menu3() {
    cout << "\n--- Memindahkan Data ke Konveyor ---\n";
    if (root == NULL) {
        cout << "GAGAL: PTB Kosong! Input data dulu di Menu 1.\n";
        return;
    }
    inorderToQueue(root, cq);
    hapusPTB(root);
    root = NULL;
    cout << "-> SUKSES: Semua data dipindahkan dari PTB ke Queue Konveyor.\n";
    cout << "-> INFO: Database PTB sekarang telah dikosongkan.\n";
}

void menu4() {
    cout << "\n--- Isi Antrian Konveyor (Queue) ---\n";
    cetakQueue(cq);
}

void menu5() {
    cout << "\n--- Memulai Proses Scanning X-Ray ---\n";
    if (isQueueEmpty(cq)) {
        cout << "GAGAL: Konveyor kosong! Load data dulu di Menu 3.\n";
        return;
    }
    cout << "Aturan Filter: Berat > 9.3 kg = OVERWEIGHT (masuk Stack)\n\n";
    while (!isQueueEmpty(cq)) {
        Bagasi b = dequeue(cq);
        cout << "Scan: ";
        cetakBagasi(b);
        if (b.berat > 9.3f) {
            push(b);
            cout << " -> STATUS: OVERWEIGHT! (Push ke Stack)\n";
        } else {
            cout << " -> STATUS: AMAN (Lolos ke Pesawat)\n";
        }
    }
    cout << "\n-> Konveyor telah kosong. Proses scanning selesai.\n";
}

void menu6() {
    cout << "\n--- Isi Area Isolasi (Tumpukan Stack) ---\n";
    cetakStack();
}

void menu7() {
    cout << "\n--- Pemeriksaan Manual (Pop Stack sampai habis) ---\n";
    if (isStackEmpty()) {
        cout << "INFO: Stack kosong. Tidak ada bagasi overweight.\n";
        return;
    }
    while (!isStackEmpty()) {
        Bagasi b = pop();
        cout << "Petugas memeriksa: ";
        cetakBagasi(b);
        cout << " -> SELESAI DIPERIKSA.\n";
    }
    cout << "\n-> Semua bagasi overweight telah diperiksa. Tumpukan kosong.\n";
}

int main() {
    initQueue(cq);
    int pilihan;

    do {
        cout << "\n=== Sistem Keamanan Bandara ===\n";
        cout << "1. [PTB] Check-In Bagasi (Input Data)\n";
        cout << "2. [PTB] Lihat Database Bagasi (Cetak PTB)\n";
        cout << "3. [PTB -> Queue] Pindahkan Semua ke Konveyor (Hapus PTB)\n";
        cout << "4. [Queue] Lihat Antrian Konveyor (Cetak Queue)\n";
        cout << "5. [Queue -> Stack] Proses Scanning X-Ray\n";
        cout << "6. [Stack] Lihat Tumpukan Overweight (Cetak Stack)\n";
        cout << "7. [Stack Process] Pemeriksaan Manual (Pop Semua)\n";
        cout << "0. Keluar\n";
        cout << "Pilihan Anda: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: menu1(); break;
            case 2: menu2(); break;
            case 3: menu3(); break;
            case 4: menu4(); break;
            case 5: menu5(); break;
            case 6: menu6(); break;
            case 7: menu7(); break;
            case 0:
                hapusPTB(root);
                root = NULL;
                hapusStack();
                cout << "\nKeluar dari program...\n";
                cout << "Terima kasih!\n";
                break;
            default:
                cout << "Pilihan tidak valid. Coba lagi.\n";
        }

        if (pilihan != 0) {
            cout << "\nPress any key to continue . . .";
            cin.ignore();
            cin.get();
        }

    } while (pilihan != 0);

    return 0;
}
