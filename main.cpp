#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <numeric>
#include <fstream>
#include <string>
#include <chrono>
#include "BFS.h"
#include "DFS.h"
#include "AStar.h"

using namespace std;
using namespace sf;

const int ROWS = 32;
const int COLS = 32;
const float CELL_SIZE = 23.0f;

class UnionFind {
private:
    vector<int> parent;
public:
    UnionFind(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) parent[root_i] = root_j;
    }
};

struct AVLNode {
    long long duration;
    string algoName;
    int height;
    AVLNode *left, *right;
    AVLNode(long long d, string name) : duration(d), algoName(name), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
private:
    int getHeight(AVLNode* n) { return n ? n->height : 0; }
    int getBalance(AVLNode* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }

    AVLNode* insertNode(AVLNode* node, long long duration, string algoName) {
        if (!node) return new AVLNode(duration, algoName);
        if (duration < node->duration)
            node->left = insertNode(node->left, duration, algoName);
        else
            node->right = insertNode(node->right, duration, algoName);

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && duration < node->left->duration) return rightRotate(node);
        if (balance < -1 && duration >= node->right->duration) return leftRotate(node);
        if (balance > 1 && duration >= node->left->duration) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && duration < node->right->duration) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void inOrder(AVLNode* root) {
        if (!root) return;
        inOrder(root->left);
        cout << "  -> [" << root->algoName << "] : " << root->duration << " mikrosaniye" << endl;
        inOrder(root->right);
    }

public:
    AVLNode* root = nullptr;
    void insert(long long duration, string algoName) {
        root = insertNode(root, duration, algoName);
    }
    bool search(long long target) {
        AVLNode* curr = root;
        while (curr) {
            if (curr->duration == target) return true;
            curr = (target < curr->duration) ? curr->left : curr->right;
        }
        return false;
    }
    void printSorted() {
        cout << "\n--- AVL Agaci In-Order Ciktisi (Kucukten Buyuge) ---" << endl;
        inOrder(root);
    }
};

void merge(vector<long long>& arr, int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    vector<long long> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<long long>& arr, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    merge(arr, l, m, r);
}

int partitionQS(vector<long long>& arr, int low, int high) {
    long long pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) swap(arr[++i], arr[j]);
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<long long>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionQS(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int binarySearch(const vector<long long>& arr, long long target) {
    int left = 0, right = (int)arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

struct Cell {
    int x, y;
    bool walls[4] = { true, true, true, true };
    bool visitedBySolver = false;
    int parentIndex = -1;
    bool isPath = false;
    bool isStart = false;
    bool isEnd = false;

    void draw(sf::RenderWindow& window) {
        float px = x * CELL_SIZE;
        float py = y * CELL_SIZE;
        RectangleShape bg(Vector2f(CELL_SIZE, CELL_SIZE));
        bg.setPosition(px, py);

        if (isStart) bg.setFillColor(Color::Blue);
        else if (isEnd) bg.setFillColor(Color::Red);
        else if (isPath) bg.setFillColor(Color::Green);
        else if (visitedBySolver) bg.setFillColor(Color(200, 160, 255, 100));
        else bg.setFillColor(Color::Black);

        window.draw(bg);

        Color wallColor = Color::White;
        float thickness = 2.0f;
        if (walls[0]) { RectangleShape line(Vector2f(CELL_SIZE, thickness)); line.setPosition(px, py); line.setFillColor(wallColor); window.draw(line); }
        if (walls[1]) { RectangleShape line(Vector2f(thickness, CELL_SIZE)); line.setPosition(px + CELL_SIZE - thickness, py); line.setFillColor(wallColor); window.draw(line); }
        if (walls[2]) { RectangleShape line(Vector2f(CELL_SIZE, thickness)); line.setPosition(px, py + CELL_SIZE - thickness); line.setFillColor(wallColor); window.draw(line); }
        if (walls[3]) { RectangleShape line(Vector2f(thickness, CELL_SIZE)); line.setPosition(px, py); line.setFillColor(wallColor); window.draw(line); }
    }

    void resetSolver() {
        visitedBySolver = false;
        isPath = false;
        parentIndex = -1;
    }
};

struct Edge { int u, v, wallU, wallV; };

class Buton {
public:
    RectangleShape sekil;
    Text yazi;
    Buton(float x, float y, float w, float h, Font& font, string metin, Color renk) {
        sekil.setPosition(x, y);
        sekil.setSize(Vector2f(w, h));
        sekil.setFillColor(renk);
        yazi.setFont(font);
        yazi.setString(metin);
        yazi.setCharacterSize(16);
        yazi.setFillColor(Color::White);
        FloatRect yaziKutusu = yazi.getLocalBounds();
        yazi.setOrigin(yaziKutusu.left + yaziKutusu.width / 2.0f, yaziKutusu.top + yaziKutusu.height / 2.0f);
        yazi.setPosition(x + w / 2.0f, y + h / 2.0f);
    }
    void ciz(RenderWindow& pencere) { pencere.draw(sekil); pencere.draw(yazi); }
    bool icindeMi(Vector2f fareKonumu) { return sekil.getGlobalBounds().contains(fareKonumu); }
};

void saveToCSV(const string& algo, long long duration) {
    ofstream file("sonuclar.csv", ios::app);
    if (file.is_open()) {
        file << algo << "," << duration << "\n";
        file.close();
    }
}

int main() {
    ofstream initCsv("sonuclar.csv");
    if (initCsv.is_open()) {
        initCsv << "Algoritma,Sure_Mikrosaniye\n";
        initCsv.close();
    }

    RenderWindow window(VideoMode(COLS * CELL_SIZE, (ROWS * CELL_SIZE + 100)), "Labirent Oyun Motoru");
    window.setFramerateLimit(60);

    Font font;
    if (!font.loadFromFile("src/fonts/Quantico-Bold.ttf")) {
        cout << "HATA: src/fonts/Quantico-Bold.ttf bulunamadi!" << endl;
        return -1;
    }

    Buton dfsSolveButton(5, 740, 115, 50, font, "DFS Coz", Color::Red);
    Buton bfsSolveButton(130, 740, 115, 50, font, "BFS Coz", Color(0, 150, 0));
    Buton aSolveButton(255, 740, 115, 50, font, "A* Coz", Color::Blue);
    Buton clearButton(380, 740, 115, 50, font, "Temizle", Color(100, 100, 100));
    Buton reportButton(505, 740, 220, 50, font, "Analiz & CSV Rapor", Color(180, 110, 0));

    Text sureText("Gecen Sure: 0 mikrosaniye", font, 18);
    sureText.setFillColor(Color::White);
    sureText.setPosition(10, 800);

    vector<Cell> grid;
    for (int y = 0; y < ROWS; ++y) for (int x = 0; x < COLS; ++x) grid.push_back({ x, y });

    vector<Edge> edges;
    for (int y = 0; y < ROWS; ++y) {
        for (int x = 0; x < COLS; ++x) {
            int current = y * COLS + x;
            if (x < COLS - 1) edges.push_back({ current, current + 1, 1, 3 });
            if (y < ROWS - 1) edges.push_back({ current, current + COLS, 2, 0 });
        }
    }
    shuffle(edges.begin(), edges.end(), mt19937(random_device()()));
    UnionFind uf(ROWS * COLS);
    for (const auto& edge : edges) {
        if (uf.find(edge.u) != uf.find(edge.v)) {
            uf.unite(edge.u, edge.v);
            grid[edge.u].walls[edge.wallU] = false;
            grid[edge.v].walls[edge.wallV] = false;
        }
    }

    grid[0].isStart = true;
    grid.back().isEnd = true;

    BFS bfsSolver; DFS dfsSolver; AStar aStarSolver;
    AVLTree avlKayitlar;
    vector<long long> sureListesi;

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) window.close();
            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                Vector2f mPos((float)Mouse::getPosition(window).x, (float)Mouse::getPosition(window).y);

                if (clearButton.icindeMi(mPos)) {
                    for (auto& cell : grid) cell.resetSolver();
                    sureText.setString("Sure: Sifirlandi");
                }
                else if (dfsSolveButton.icindeMi(mPos)) {
                    for (auto& cell : grid) cell.resetSolver();
                    auto start = chrono::high_resolution_clock::now();
                    dfsSolver.solve(grid, ROWS, COLS, 0, (int)grid.size() - 1, window, false);
                    auto end = chrono::high_resolution_clock::now();
                    long long dur = chrono::duration_cast<chrono::microseconds>(end - start).count();

                    sureText.setString("DFS Sure: " + to_string(dur) + " mikrosaniye");
                    avlKayitlar.insert(dur, "DFS");
                    sureListesi.push_back(dur);
                    saveToCSV("DFS", dur);

                    for (auto& cell : grid) cell.resetSolver();
                    dfsSolver.solve(grid, ROWS, COLS, 0, (int)grid.size() - 1, window, true);
                }
                else if (bfsSolveButton.icindeMi(mPos)) {
                    for (auto& cell : grid) cell.resetSolver();
                    auto start = chrono::high_resolution_clock::now();
                    bfsSolver.solve(grid, ROWS, COLS, 0, (int)grid.size() - 1, window, false);
                    auto end = chrono::high_resolution_clock::now();
                    long long dur = chrono::duration_cast<chrono::microseconds>(end - start).count();

                    sureText.setString("BFS Sure: " + to_string(dur) + " mikrosaniye");
                    avlKayitlar.insert(dur, "BFS");
                    sureListesi.push_back(dur);
                    saveToCSV("BFS", dur);

                    for (auto& cell : grid) cell.resetSolver();
                    bfsSolver.solve(grid, ROWS, COLS, 0, (int)grid.size() - 1, window, true);
                }
                else if (aSolveButton.icindeMi(mPos)) {
                    for (auto& cell : grid) cell.resetSolver();
                    auto start = chrono::high_resolution_clock::now();
                    aStarSolver.solve(grid, COLS, ROWS, 0, (int)grid.size() - 1, window, false);
                    auto end = chrono::high_resolution_clock::now();
                    long long dur = chrono::duration_cast<chrono::microseconds>(end - start).count();

                    sureText.setString("A* Sure: " + to_string(dur) + " mikrosaniye");
                    avlKayitlar.insert(dur, "A*");
                    sureListesi.push_back(dur);
                    saveToCSV("A*", dur);

                    for (auto& cell : grid) cell.resetSolver();
                    aStarSolver.solve(grid, COLS, ROWS, 0, (int)grid.size() - 1, window, true);
                }
                else if (reportButton.icindeMi(mPos)) {
                    if (sureListesi.empty()) {
                        cout << "\nHenuz cozum yapilmadi! Once DFS, BFS veya A* calistirin." << endl;
                    } else {
                        avlKayitlar.printSorted();

                        vector<long long> mergeArr = sureListesi;
                        vector<long long> quickArr = sureListesi;
                        mergeSort(mergeArr, 0, (int)mergeArr.size() - 1);
                        quickSort(quickArr, 0, (int)quickArr.size() - 1);

                        cout << "\nMergeSort ile Siralanmis Sureler: ";
                        for (auto s : mergeArr) cout << s << " ";
                        cout << "\nQuickSort ile Siralanmis Sureler: ";
                        for (auto s : quickArr) cout << s << " ";

                        long long aranan = mergeArr[0];
                        int idx = binarySearch(mergeArr, aranan);
                        cout << "\nBinary Search ile En Hizli Sure (" << aranan << " us) Indeksi: " << idx << endl;
                        cout << "Tum sonuclar 'sonuclar.csv' dosyasina kaydedildi.\n" << endl;
                        sureText.setString("Analiz konsola ve sonuclar.csv dosyasina yazildi!");
                    }
                }
            }
        }

        window.clear(Color::Black);
        for (Cell& cell : grid) cell.draw(window);
        dfsSolveButton.ciz(window);
        bfsSolveButton.ciz(window);
        aSolveButton.ciz(window);
        clearButton.ciz(window);
        reportButton.ciz(window);
        window.draw(sureText);
        window.display();
    }
    return 0;
}
