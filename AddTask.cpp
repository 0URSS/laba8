#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

#define MAX_N 2000
#define TIME_REPEATS 1000

static volatile int result_sink = 0;

struct Node {
    int vertex;
    Node* next;
};

struct QueueNode {
    int data;
    QueueNode* next;
};

struct MyQueue {
    QueueNode* head;
    QueueNode* tail;
};

/* создаёт матрицу смежности порядка n, заполненную нулями */
int** createMatrix(int n) {
    int** a = (int**)malloc(n * sizeof(int*));
    if (!a) { printf("Ошибка выделения памяти\n"); exit(1); }
    for (int i = 0; i < n; i++) {
        a[i] = (int*)calloc(n, sizeof(int));
        if (!a[i]) { printf("Ошибка выделения памяти\n"); exit(1); }
    }
    return a;
}

/* освобождает память, занятую матрицей смежности */
void freeMatrix(int** a, int n) {
    if (!a) return;
    for (int i = 0; i < n; i++) free(a[i]);
    free(a);
}

/* заполняет матрицу случайного неориентированного графа, ребро появляется с вероятностью p процентов */
void generateMatrix(int** a, int n, int p) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (rand() % 100 < p) {
                a[i][j] = 1;
                a[j][i] = 1;
            }
        }
    }
}

/* выводит матрицу смежности на экран */
void printMatrix(int** a, int n) {
    printf("\nМатрица смежности:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }
}

/* строит списки смежности по матрице, соседи идут по возрастанию номеров */
Node** createLists(int** a, int n) {
    Node** list = (Node**)malloc(n * sizeof(Node*));
    if (!list) { printf("Ошибка выделения памяти\n"); exit(1); }

    for (int i = 0; i < n; i++) {
        list[i] = NULL;
        for (int j = n - 1; j >= 0; j--) {
            if (a[i][j] == 1) {
                Node* temp = (Node*)malloc(sizeof(Node));
                if (!temp) { printf("Ошибка выделения памяти\n"); exit(1); }
                temp->vertex = j;
                temp->next = list[i];
                list[i] = temp;
            }
        }
    }
    return list;
}

/* выводит списки смежности на экран */
void printLists(Node** list, int n) {
    printf("\nСписки смежности:\n");
    for (int i = 0; i < n; i++) {
        printf("%d -> ", i + 1);
        Node* temp = list[i];
        while (temp != NULL) {
            printf("%d ", temp->vertex + 1);
            temp = temp->next;
        }
        printf("\n");
    }
}

/* освобождает память, занятую списками смежности */
void deleteLists(Node** list, int n) {
    if (!list) return;
    for (int i = 0; i < n; i++) {
        Node* temp = list[i];
        while (temp != NULL) {
            Node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(list);
}

/* добавляет элемент в конец очереди на односвязном списке */
void push(MyQueue& q, int value) {
    QueueNode* temp = new QueueNode;
    temp->data = value;
    temp->next = NULL;
    if (q.tail == NULL) {
        q.head = temp;
        q.tail = temp;
    }
    else {
        q.tail->next = temp;
        q.tail = temp;
    }
}

/* извлекает элемент из начала очереди и освобождает узел */
int pop(MyQueue& q) {
    QueueNode* temp = q.head;
    int value = temp->data;
    q.head = q.head->next;
    if (q.head == NULL) {
        q.tail = NULL;
    }
    delete temp;
    return value;
}

/* проверяет очередь на пустоту */
bool queueEmpty(MyQueue& q) {
    return q.head == NULL;
}

/* обход в ширину по матрице очередью из стандартной библиотеки */
int bfsMatrix(int** a, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));
    queue<int> q;
    int count = 0;

    if (!visited) { printf("Ошибка выделения памяти\n"); exit(1); }
    if (show) printf("\nОбход в ширину по матрице: ");

    for (int offset = 0; offset < n; offset++) {
        int source = (start + offset) % n;
        if (visited[source]) continue;

        visited[source] = true;
        q.push(source);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            count++;
            if (show) printf("%d ", v + 1);

            for (int i = 0; i < n; i++) {
                if (a[v][i] == 1 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
    }

    if (show) printf("\n");
    free(visited);
    return count;
}

/* обход в ширину по спискам очередью из стандартной библиотеки */
int bfsLists(Node** list, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));
    queue<int> q;
    int count = 0;

    if (!visited) { printf("Ошибка выделения памяти\n"); exit(1); }
    if (show) printf("\nОбход в ширину по спискам смежности: ");

    for (int offset = 0; offset < n; offset++) {
        int source = (start + offset) % n;
        if (visited[source]) continue;

        visited[source] = true;
        q.push(source);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            count++;
            if (show) printf("%d ", v + 1);

            Node* temp = list[v];
            while (temp != NULL) {
                int u = temp->vertex;
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
                temp = temp->next;
            }
        }
    }

    if (show) printf("\n");
    free(visited);
    return count;
}

/* обход в ширину по матрице собственной очередью на списке */
int bfsMyQueue(int** a, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));
    MyQueue q;
    int count = 0;

    if (!visited) { printf("Ошибка выделения памяти\n"); exit(1); }
    q.head = NULL;
    q.tail = NULL;
    if (show) printf("\nОбход в ширину с собственной очередью: ");

    for (int offset = 0; offset < n; offset++) {
        int source = (start + offset) % n;
        if (visited[source]) continue;

        visited[source] = true;
        push(q, source);

        while (!queueEmpty(q)) {
            int v = pop(q);
            count++;
            if (show) printf("%d ", v + 1);

            for (int i = 0; i < n; i++) {
                if (a[v][i] == 1 && !visited[i]) {
                    visited[i] = true;
                    push(q, i);
                }
            }
        }
    }

    if (show) printf("\n");
    free(visited);
    return count;
}

/* обход в ширину по спискам собственной очередью на списке */
int bfsMyQueueLists(Node** list, int n, int start, bool show) {
    bool* visited = (bool*)calloc(n, sizeof(bool));
    MyQueue q;
    int count = 0;

    if (!visited) { printf("Ошибка выделения памяти\n"); exit(1); }
    q.head = NULL;
    q.tail = NULL;
    if (show) printf("\nОбход в ширину по спискам с собственной очередью: ");

    for (int offset = 0; offset < n; offset++) {
        int source = (start + offset) % n;
        if (visited[source]) continue;

        visited[source] = true;
        push(q, source);

        while (!queueEmpty(q)) {
            int v = pop(q);
            count++;
            if (show) printf("%d ", v + 1);

            Node* temp = list[v];
            while (temp != NULL) {
                int u = temp->vertex;
                if (!visited[u]) {
                    visited[u] = true;
                    push(q, u);
                }
                temp = temp->next;
            }
        }
    }

    if (show) printf("\n");
    free(visited);
    return count;
}

/* время работы BFS по матрице со стандартной очередью за repeats прогонов, секунды */
double timeStandard(int** a, int n, int repeats) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) {
        result_sink = result_sink + bfsMatrix(a, n, 0, false);
    }
    auto end = chrono::steady_clock::now();
    chrono::duration<double> elapsed = end - start;
    return elapsed.count();
}

/* время работы BFS по спискам со стандартной очередью за repeats прогонов, секунды */
double timeStandardLists(Node** list, int n, int repeats) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) {
        result_sink = result_sink + bfsLists(list, n, 0, false);
    }
    auto end = chrono::steady_clock::now();
    chrono::duration<double> elapsed = end - start;
    return elapsed.count();
}

/* время работы BFS по матрице с собственной очередью за repeats прогонов, секунды */
double timeMyQueue(int** a, int n, int repeats) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) {
        result_sink = result_sink + bfsMyQueue(a, n, 0, false);
    }
    auto end = chrono::steady_clock::now();
    chrono::duration<double> elapsed = end - start;
    return elapsed.count();
}

/* время работы BFS по спискам с собственной очередью за repeats прогонов, секунды */
double timeMyQueueLists(Node** list, int n, int repeats) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) {
        result_sink = result_sink + bfsMyQueueLists(list, n, 0, false);
    }
    auto end = chrono::steady_clock::now();
    chrono::duration<double> elapsed = end - start;
    return elapsed.count();
}

/* выводит строку сравнения времени для графа заданного порядка */
void printTimeRow(int n, int p, bool withDensity) {
    int** testMatrix = createMatrix(n);
    generateMatrix(testMatrix, n, p);
    Node** testList = createLists(testMatrix, n);

    double standardMatrix = timeStandard(testMatrix, n, TIME_REPEATS);
    double standardLists = timeStandardLists(testList, n, TIME_REPEATS);
    double myQueueMatrix = timeMyQueue(testMatrix, n, TIME_REPEATS);
    double myQueueLists = timeMyQueueLists(testList, n, TIME_REPEATS);

    char label[32];
    if (withDensity) {
        snprintf(label, sizeof(label), "%d (%d%%)", n, p);
    }
    else {
        snprintf(label, sizeof(label), "%d", n);
    }
    printf("%-15s %-18.6f %-18.6f %-18.6f %-18.6f\n",
        label, standardMatrix, standardLists, myQueueMatrix, myQueueLists);

    deleteLists(testList, n);
    freeMatrix(testMatrix, n);
}

/* точка входа: ввод графа, четыре обхода, сравнение времени */
int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int n, p, start;

    printf("Введите количество вершин (от 1 до %d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("неверное количество вершин\n");
        return 1;
    }

    printf("Введите вероятность появления ребра (от 0 до 100): ");
    if (scanf("%d", &p) != 1 || p < 0 || p > 100) {
        printf("неверная вероятность\n");
        return 1;
    }

    printf("Введите начальную вершину (от 1 до %d): ", n);
    if (scanf("%d", &start) != 1 || start < 1 || start > n) {
        printf("неверная начальная вершина\n");
        return 1;
    }
    start--;

    int** a = createMatrix(n);
    generateMatrix(a, n, p);

    printMatrix(a, n);
    bfsMatrix(a, n, start, true);

    Node** list = createLists(a, n);
    printLists(list, n);
    bfsLists(list, n, start, true);
    bfsMyQueue(a, n, start, true);
    bfsMyQueueLists(list, n, start, true);

    deleteLists(list, n);
    freeMatrix(a, n);

    printf("сравнение времени BFS\n");
    printf("%-15s %-18s %-18s %-18s %-18s\n",
        "Вершины",
        "Станд. + матрица",
        "Станд. + списки",
        "Своя + матрица",
        "Своя + списки");

    int sizes[] = { 5, 10, 50, 100, 200 };
    int sizeCount = sizeof(sizes) / sizeof(sizes[0]);
    for (int k = 0; k < sizeCount; k++) {
        printTimeRow(sizes[k], p, false);
    }

    printTimeRow(100, 30, true);
    printTimeRow(100, 80, true);

    return 0;
}