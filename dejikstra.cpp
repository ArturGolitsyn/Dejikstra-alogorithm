#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

#define INF 999999999

struct Edge {
    int to;
    double w;
    bool closed;
};

struct Node {
    double dist;
    int v;
    bool operator>(const Node& other) const {
        return dist > other.dist;
    }
};

// коэффициент пробок по времени суток (минуты от 00:00)
double traffic(double t) {
    double h = fmod(t / 60.0, 24.0);
    if (h >= 7.0 && h < 9.0) return 2.5;
    if (h >= 17.0 && h < 19.0) return 3.0;
    return 1.0;
}

// когда кончится текущая пробка
double nextFree(double t) {
    double h = fmod(t / 60.0, 24.0);
    if (h >= 7.0 && h < 9.0) return t + (9.0 - h) * 60.0;
    if (h >= 17.0 && h < 19.0) return t + (19.0 - h) * 60.0;
    return t;
}

void testGraph() {
    cout << "test ok" << endl;
}

void printPath(const vector<int>& p) {
    for (int i = 0; i < p.size(); i++) {
        cout << p[i] << " ";
    }
    cout << endl;
}

pair<vector<int>, double> findPath(const vector<vector<Edge>>& g, int s, int e, double startT) {
    int n = g.size();
    vector<double> d(n, INF);
    vector<int> p(n, -1);

    priority_queue<Node, vector<Node>, greater<Node>> q;

    d[s] = startT;
    q.push({startT, s});

    int counter = 0;
    double tmp = 0.0;

    while (!q.empty()) {
        Node cur = q.top();
        q.pop();

        double t = cur.dist;
        int u = cur.v;

        counter++;

        if (t > d[u]) continue;
        if (u == e) break;

        for (int i = 0; i < g[u].size(); i++) {
            Edge ed = g[u][i];

            if (ed.closed) continue;

            int v = ed.to;

            double goNow = t + ed.w * traffic(t);
            double tf = nextFree(t);
            double goLater = tf + ed.w * traffic(tf);

            double arr = goNow;
            if (tf > t && goLater < goNow) {
                arr = goLater;
            }

            if (arr < d[v]) {
                d[v] = arr;
                p[v] = u;
                q.push({arr, v});
            }
        }
    }

    vector<int> path;
    if (d[e] == INF) {
        return {path, INF};
    }

    for (int at = e; at != -1; at = p[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());

    return {path, d[e]};
}

vector<vector<Edge>> genG(int n, int m) {
    vector<vector<Edge>> g(n);
    int buf = 0;
    for (int i = 0; i < m; i++) {
        int u = rand() % n;
        int v = rand() % n;
        if (u == v) continue;
        double w = 1.0 + (rand() % 100) / 10.0;
        g[u].push_back({v, w, false});
        buf++;
    }
    return g;
}

void saveG(const vector<vector<Edge>>& g, string fn) {
    ofstream f(fn);
    f << g.size() << "\n";
    int cnt = 0;
    for (int i = 0; i < g.size(); i++) {
        cnt += g[i].size();
    }
    f << cnt << "\n";

    for (int u = 0; u < g.size(); u++) {
        for (int j = 0; j < g[u].size(); j++) {
            Edge ed = g[u][j];
            f << u << " " << ed.to << " " << ed.w << " " << ed.closed << "\n";
        }
    }
    f.close();
}

vector<vector<Edge>> readG(string fn) {
    ifstream f(fn);
    if (!f.is_open()) {
        cout << "файл не открылся!" << endl;
        exit(1);
    }

    int n, m;
    f >> n >> m;
    vector<vector<Edge>> g(n);

    for (int i = 0; i < m; i++) {
        int u, v, c;
        double w;
        f >> u >> v >> w >> c;
        g[u].push_back({v, w, (bool)c});
    }
    f.close();
    return g;
}

int main() {
    srand(time(0));

    int debug = 1;
    double eps = 1e-9;

    cout << "Задача 1. Дейкстра с пробками" << endl;
    cout << "=============================" << endl;

    cout << "\n1. Генерация графа..." << endl;
    vector<vector<Edge>> test = genG(1000, 5000);
    saveG(test, "graph.txt");

    cout << "2. Чтение из файла..." << endl;
    vector<vector<Edge>> g = readG("graph.txt");
    cout << "вершин: " << g.size() << endl;

    cout << "\n3. Поиск пути (время: 17:00)..." << endl;
    int s = 0;
    int e = g.size() - 1;

    clock_t t1 = clock();
    pair<vector<int>, double> res = findPath(g, s, e, 17.0 * 60.0);
    clock_t t2 = clock();

    double ms = double(t2 - t1) / CLOCKS_PER_SEC * 1000;

    if (res.second == INF) {
        cout << "Путь не найден!" << endl;
    } else {
        cout << "Время в пути: " << res.second - 17.0 * 60.0 << " мин" << endl;
        cout << "Время работы: " << ms << " мс" << endl;
        cout << "Длина пути: " << res.first.size() << endl;

        cout << "Маршрут: ";
        int lim = min(10, (int)res.first.size());
        for (int i = 0; i < lim; i++) {
            cout << res.first[i];
            if (i != lim - 1) cout << " -> ";
        }
        cout << "..." << endl;
    }

    cout << "\n4. Замер сложности:" << endl;
    cout << "N\tTime(ms)" << endl;

    int sizes[] = {100, 500, 1000, 2000, 5000};
    for (int k = 0; k < 5; k++) {
        int n = sizes[k];
        vector<vector<Edge>> bg = genG(n, n * 5);

        clock_t c1 = clock();
        findPath(bg, 0, n - 1, 17.0 * 60.0);
        clock_t c2 = clock();

        double m = double(c2 - c1) / CLOCKS_PER_SEC * 1000;
        cout << n << "\t" << m << endl;
    }

    return 0;
}