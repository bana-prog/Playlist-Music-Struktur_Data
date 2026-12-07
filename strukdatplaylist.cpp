#include <iostream>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

struct Lagu {
    int id;
    string judul, artis;
    int durasi; // detik
};

struct Node {
    Lagu data;
    Node *prev, *next;
    Node(Lagu l) : data(l), prev(nullptr), next(nullptr) {}
};

struct StackNode {
    Node* lagu;
    StackNode* next;
    StackNode(Node* n) : lagu(n), next(nullptr) {}
};

struct QueueNode {
    Node* lagu;
    QueueNode* next;
    QueueNode(Node* n) : lagu(n), next(nullptr) {}
};

string lowerCase(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

int inputInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Input tidak valid. Masukkan angka " << minVal << " sampai " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string inputText(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "Input tidak boleh kosong.\n";
    }
}

string formatDurasi(int detik) {
    return to_string(detik / 60) + ":" + (detik % 60 < 10 ? "0" : "") + to_string(detik % 60);
}


class Playlist {
private:
    Node *head, *tail, *current;
    StackNode *topHistory;
    QueueNode *frontQueue, *rearQueue;
    int jumlah, nextID;

    bool adaID(int id) {
        Node* p = head;
        while (p) { if (p->data.id == id) return true; p = p->next; }
        return false;
    }
    Node* cariID(int id) {
        Node* p = head;
        while (p) { if (p->data.id == id) return p; p = p->next; }
        return nullptr;
    }
    void pushHistory(Node* n) {
        if (!n) return;
        StackNode* s = new StackNode(n);
        s->next = topHistory;
        topHistory = s;
    }
    Node* popHistory() {
        if (!topHistory) return nullptr;
        StackNode* s = topHistory;
        Node* n = s->lagu;
        topHistory = s->next;
        delete s;
        return n;
    }
    void enqueue(Node* n) {
        QueueNode* q = new QueueNode(n);
        if (!rearQueue) frontQueue = rearQueue = q;
        else { rearQueue->next = q; rearQueue = q; }
    }
    Node* dequeue() {
        if (!frontQueue) return nullptr;
        QueueNode* q = frontQueue;
        Node* n = q->lagu;
        frontQueue = frontQueue->next;
        if (!frontQueue) rearQueue = nullptr;
        delete q;
        return n;
    }
    void mergeSortBy(Node*& first, Node*& last, int kunci, bool asc) {
        if (!first || !first->next) { last = first; return; }
        Node* slow = first; Node* fast = first->next;
        while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
        Node* second = slow->next; slow->next = nullptr;
        Node* lt = nullptr; Node* rt = nullptr;
        mergeSortBy(first, lt, kunci, asc); mergeSortBy(second, rt, kunci, asc);
        Node dummy({0,"","",0}); Node* t = &dummy;
        while (first && second) {
            bool leftFirst;
            if (kunci == 1) leftFirst = asc ? lowerCase(first->data.judul) <= lowerCase(second->data.judul) : lowerCase(first->data.judul) >= lowerCase(second->data.judul);
            else if (kunci == 2) leftFirst = asc ? lowerCase(first->data.artis) <= lowerCase(second->data.artis) : lowerCase(first->data.artis) >= lowerCase(second->data.artis);
            else leftFirst = asc ? first->data.durasi <= second->data.durasi : first->data.durasi >= second->data.durasi;
            if (leftFirst) { t->next = first; first = first->next; }
            else { t->next = second; second = second->next; }
            t = t->next;
        }
        t->next = first ? first : second;
        first = dummy.next;
        last = t;
        while (last && last->next) last = last->next;
    }
    void rebuildPrev() {
        Node* p = head; Node* prev = nullptr;
        while (p) { p->prev = prev; prev = p; p = p->next; }
        tail = prev;
        if (head) head->prev = nullptr;
        if (tail) tail->next = nullptr;
    }
    void play(Node* n, const string& info) {
        if (!n) { cout << "Lagu tidak ditemukan.\n"; return; }
        if (current && current != n) pushHistory(current);
        current = n;
        cout << "\nNow Playing: " << n->data.judul << " - " << n->data.artis << " [" << formatDurasi(n->data.durasi) << "]\n";
        cout << info << "\n";
    }
public:
    Playlist() : head(nullptr), tail(nullptr), current(nullptr), topHistory(nullptr), frontQueue(nullptr), rearQueue(nullptr), jumlah(0), nextID(1) {
        tambah("Negoro Angin", "Denny Chaknan", 245);
        tambah("Evaluasi", "Hindia", 230);
        tambah("Satu Bulan", "Bernadya", 210);
        tambah("Komang", "Raim Laode", 255);
        tambah("Untuk Perempuan yang Sedang dalam Pelukan", "Payung Teduh", 280);
    }
    ~Playlist() {
        Node* p = head; while (p) { Node* n = p->next; delete p; p = n; }
        while (topHistory) { StackNode* n = topHistory->next; delete topHistory; topHistory = n; }
        while (frontQueue) { QueueNode* n = frontQueue->next; delete frontQueue; frontQueue = n; }
    }
    int getJumlah() { return jumlah; }
    void tambah(string judul, string artis, int durasi) {
        Lagu l{nextID++, judul, artis, durasi}; Node* n = new Node(l);
        if (!head) head = tail = n;
        else { tail->next = n; n->prev = tail; tail = n; }
        jumlah++;
    }
    void tambahLagu() {
        string judul = inputText("Judul lagu: ");
        string artis = inputText("Nama artis: ");
        int menit = inputInt("Durasi menit (0-999): ", 0, 999);
        int detik = inputInt("Durasi detik (0-59): ", 0, 59);
        tambah(judul, artis, menit * 60 + detik);
        cout << "Lagu berhasil ditambahkan. ID lagu: " << nextID - 1 << "\n";
    }
    void hapusLagu() {
        if (!head) { cout << "Playlist kosong.\n"; return; }
        int id = inputInt("Masukkan ID lagu yang ingin dihapus: ", 1, 1000000);
        Node* n = cariID(id);
        if (!n) { cout << "ID lagu tidak ditemukan.\n"; return; }
        cout << "Lagu \"" << n->data.judul << "\" berhasil dihapus.\n";
        if (current == n) current = nullptr;
        if (n->prev) n->prev->next = n->next; else head = n->next;
        if (n->next) n->next->prev = n->prev; else tail = n->prev;
        // Remove this node from Queue and history to avoid dangling pointers.
        QueueNode* q = frontQueue; QueueNode* qprev = nullptr;
        while (q) { if (q->lagu == n) { QueueNode* del = q; q = q->next; if (qprev) qprev->next = q; else frontQueue = q; if (rearQueue == del) rearQueue = qprev; delete del; continue; } qprev = q; q = q->next; }
        StackNode* s = topHistory; StackNode* sprev = nullptr;
        while (s) { if (s->lagu == n) { StackNode* del = s; s = s->next; if (sprev) sprev->next = s; else topHistory = s; delete del; continue; } sprev = s; s = s->next; }
        delete n; jumlah--;
    }
    void tampilMaju() {
        if (!head) { cout << "Playlist kosong.\n"; return; }
        cout << "\n=== PLAYLIST (MAJU) ===\n"; Node* p = head;
        while (p) { cout << "ID " << p->data.id << " | " << p->data.judul << " - " << p->data.artis << " | " << formatDurasi(p->data.durasi) << (p == current ? "  < sedang diputar" : "") << "\n"; p = p->next; }
    }
    void tampilMundur() {
        if (!tail) { cout << "Playlist kosong.\n"; return; }
        cout << "\n=== PLAYLIST (MUNDUR) ===\n"; Node* p = tail;
        while (p) { cout << "ID " << p->data.id << " | " << p->data.judul << " - " << p->data.artis << " | " << formatDurasi(p->data.durasi) << "\n"; p = p->prev; }
    }
    void putarID() {
        if (!head) { cout << "Playlist kosong.\n"; return; }
        int id = inputInt("ID lagu yang ingin diputar: ", 1, 1000000);
        play(cariID(id), "Lagu dipilih berdasarkan ID.");
    }
    void next() {
        if (!head) { cout << "Playlist kosong.\n"; return; }
        if (!current) { play(head, "Memulai dari lagu pertama."); return; }
        Node* n = dequeue();
        if (n) play(n, "Memutar lagu dari antrean Play Next.");
        else if (current->next) play(current->next, "Memutar lagu berikutnya di playlist.");
        else cout << "Sudah berada di lagu terakhir.\n";
    }
    void previous() {
        if (!current) { cout << "Belum ada lagu yang diputar.\n"; return; }
        Node* n = popHistory();
        if (!n) { cout << "Tidak ada riwayat lagu sebelumnya.\n"; return; }
        current = n;
        cout << "Kembali ke: " << current->data.judul << " - " << current->data.artis << "\n";
    }
    void sorting() {
        if (jumlah < 2) { cout << "Lagu kurang dari dua, sorting tidak diperlukan.\n"; return; }
        int k = inputInt("Urut berdasarkan: 1. Judul  2. Artis  3. Durasi : ", 1, 3);
        int arah = inputInt("Arah: 1. Ascending  2. Descending : ", 1, 2);
        Node* last = nullptr; mergeSortBy(head, last, k, arah == 1); rebuildPrev();
        cout << "Playlist berhasil diurutkan menggunakan Merge Sort.\n";
        tampilMaju();
    }
    void tambahAntrean() {
        if (!head) { cout << "Playlist kosong. Tambahkan lagu terlebih dahulu.\n"; return; }
        int id = inputInt("ID lagu untuk Play Next: ", 1, 1000000);
        Node* n = cariID(id);
        if (!n) { cout << "ID lagu tidak ditemukan.\n"; return; }
        enqueue(n); cout << "\"" << n->data.judul << "\" masuk antrean Play Next.\n";
    }
    void lihatAntrean() {
        if (!frontQueue) { cout << "Antrean Play Next kosong.\n"; return; }
        cout << "\n=== ANTREAN PLAY NEXT ===\n"; QueueNode* q = frontQueue; int nomor = 1;
        while (q) { cout << nomor++ << ". " << q->lagu->data.judul << " - " << q->lagu->data.artis << " (ID " << q->lagu->data.id << ")\n"; q = q->next; }
    }
    void lihatHistory() {
        if (!topHistory) { cout << "Riwayat putar kosong.\n"; return; }
        cout << "\n=== RIWAYAT PUTAR (TERBARU) ===\n"; StackNode* s = topHistory; int nomor = 1;
        while (s) { cout << nomor++ << ". " << s->lagu->data.judul << " - " << s->lagu->data.artis << "\n"; s = s->next; }
    }
    void kembaliHistory() { previous(); }
    void ringkasan() {
        if (!head) { cout << "Playlist kosong.\n"; return; }
        int total = 0; Node* p = head;
        while (p) { total += p->data.durasi; p = p->next; }
        cout << "\n=== RINGKASAN PLAYLIST ===\nJumlah lagu: " << jumlah << "\nTotal durasi: " << total / 60 << " menit " << total % 60 << " detik\n";
        if (current) cout << "Lagu saat ini: " << current->data.judul << " - " << current->data.artis << "\n";
        else cout << "Lagu saat ini: Belum ada\n";
    }
    void cariLagu() {
        string kata = lowerCase(inputText("Masukkan judul atau nama artis yang dicari: "));
        Node* p = head; bool ditemukan = false;
        cout << "\n=== HASIL PENCARIAN ===\n";
        while (p) { if (lowerCase(p->data.judul).find(kata) != string::npos || lowerCase(p->data.artis).find(kata) != string::npos) { cout << "ID " << p->data.id << " | " << p->data.judul << " - " << p->data.artis << " | " << formatDurasi(p->data.durasi) << "\n"; ditemukan = true; } p = p->next; }
        if (!ditemukan) cout << "Lagu tidak ditemukan.\n";
    }
};

int main() {
    Playlist p;
    int menu;
    do {
        cout << "\n= APLIKASI PLAYLIST MUSIK =\n"
             << "1. Tambahkan lagu\n2. Hapus lagu\n3. Tampilkan playlist maju\n4. Tampilkan playlist mundur\n"
             << "5. Putar lagu berdasarkan ID\n6. Next (lagu selanjutnya)\n7. Previous (lagu sebelumnya)\n"
             << "8. Urutkan playlist\n9. Tambah antrean Play Next\n10. Lihat antrean\n"
             << "11. Lihat riwayat putar\n12. Kembali ke lagu terakhir diputar\n13. Ringkasan playlist\n14. Cari lagu\n0. Keluar\n";
        menu = inputInt("Pilih menu: ", 0, 14);
        switch (menu) {
            case 1: p.tambahLagu(); break;
            case 2: p.hapusLagu(); break;
            case 3: p.tampilMaju(); break;
            case 4: p.tampilMundur(); break;
            case 5: p.putarID(); break;
            case 6: p.next(); break;
            case 7: p.previous(); break;
            case 8: p.sorting(); break;
            case 9: p.tambahAntrean(); break;
            case 10: p.lihatAntrean(); break;
            case 11: p.lihatHistory(); break;
            case 12: p.kembaliHistory(); break;
            case 13: p.ringkasan(); break;
            case 14: p.cariLagu(); break;
            case 0: cout << "Program selesai. Terima kasih!\n"; break;
        }
    } while (menu != 0);
    return 0;
}
