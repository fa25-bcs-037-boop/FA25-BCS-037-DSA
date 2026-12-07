// ============================================================
// Lab 12 - Minimum Spanning Tree (MST)
// Project: Hospital Emergency Management System
// ------------------------------------------------------------
// Real-world use of MST in the hospital project
//   The hospital must lay an OXYGEN PIPELINE / ALARM CABLE that
//   reaches every department. Pipes can only follow the
//   corridors, and every metre costs money. The MST gives the
//   cheapest set of corridors that connects ALL departments
//   (no cycles, V-1 corridors, minimum total length).
//
//   Vertex = department / room       Edge = corridor
//   Weight = corridor length in metres
//
// Algorithms implemented
//   * Kruskal's algorithm (sort edges + Union-Find)
//   * Prim's algorithm    (priority queue, grows from a start)
//
// Menu
//   1. Display hospital map
//   2. Add new department
//   3. Add new corridor
//   4. MST using Kruskal
//   5. MST using Prim
//   6. Compare both algorithms
//   0. Exit
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <limits>
using namespace std;

struct Edge {
    int u, v, length;
};

bool byLength(const Edge &a, const Edge &b) {
    return a.length < b.length;
}

// ---------- Union-Find (Disjoint Set) for Kruskal ----------
class DisjointSet {
    vector<int> parent, rnk;
public:
    DisjointSet(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);   // path compression
        return parent[x];
    }
    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;                        // would form a cycle
        if (rnk[ra] < rnk[rb]) swap(ra, rb);
        parent[rb] = ra;
        if (rnk[ra] == rnk[rb]) rnk[ra]++;
        return true;
    }
};

class HospitalGraph {
private:
    vector<string> names;
    vector<Edge>   edges;                    // list of corridors
    vector<vector<pair<int,int> > > adj;     // adj[u] = (v, length)

    void printResult(const string &title, const vector<Edge> &mst, int total) const {
        cout << "\n" << title << "\n";
        for (size_t i = 0; i < mst.size(); i++)
            cout << "  " << names[mst[i].u] << " -- " << names[mst[i].v]
                 << "  (" << mst[i].length << " m)\n";
        cout << "  Corridors used : " << mst.size() << "\n";
        cout << "  Total length   : " << total << " metres\n";
    }

public:
    int size() const { return (int)names.size(); }

    int addPlace(const string &name) {
        names.push_back(name);
        adj.push_back(vector<pair<int,int> >());
        return (int)names.size() - 1;
    }

    bool addCorridor(int a, int b, int len) {
        if (a < 0 || b < 0 || a >= size() || b >= size() || a == b || len <= 0)
            return false;
        Edge e = { a, b, len };
        edges.push_back(e);
        adj[a].push_back(make_pair(b, len));
        adj[b].push_back(make_pair(a, len));
        return true;
    }

    void display() const {
        cout << "\n------------------ HOSPITAL MAP ------------------\n";
        for (int i = 0; i < size(); i++) {
            cout << i << ". " << names[i] << "  ->  ";
            if (adj[i].empty()) cout << "(no corridors)";
            for (size_t j = 0; j < adj[i].size(); j++)
                cout << names[adj[i][j].first] << "(" << adj[i][j].second << "m)  ";
            cout << "\n";
        }
        cout << "--------------------------------------------------\n";
    }

    // ---------- Kruskal ----------
    // returns the total length, or -1 if the graph is not connected
    int kruskal(bool print = true) const {
        vector<Edge> sorted = edges;
        sort(sorted.begin(), sorted.end(), byLength);

        DisjointSet ds(size());
        vector<Edge> mst;
        int total = 0;

        for (size_t i = 0; i < sorted.size(); i++) {
            if (ds.unite(sorted[i].u, sorted[i].v)) {    // skips cycle-forming edges
                mst.push_back(sorted[i]);
                total += sorted[i].length;
            }
        }
        if ((int)mst.size() != size() - 1) {
            if (print) cout << "\nKruskal: the hospital map is not fully connected, "
                               "no spanning tree exists.\n";
            return -1;
        }
        if (print) printResult("MST using KRUSKAL'S algorithm", mst, total);
        return total;
    }

    // ---------- Prim ----------
    int prim(int start, bool print = true) const {
        vector<bool> inTree(size(), false);
        vector<Edge> mst;
        int total = 0;

        // min-heap of (length, from, to)
        typedef pair<int, pair<int,int> > Item;
        priority_queue<Item, vector<Item>, greater<Item> > pq;

        inTree[start] = true;
        for (size_t i = 0; i < adj[start].size(); i++)
            pq.push(make_pair(adj[start][i].second,
                              make_pair(start, adj[start][i].first)));

        while (!pq.empty() && (int)mst.size() < size() - 1) {
            Item top = pq.top();
            pq.pop();
            int len = top.first, from = top.second.first, to = top.second.second;
            if (inTree[to]) continue;               // already connected

            inTree[to] = true;
            Edge e = { from, to, len };
            mst.push_back(e);
            total += len;

            for (size_t i = 0; i < adj[to].size(); i++)
                if (!inTree[adj[to][i].first])
                    pq.push(make_pair(adj[to][i].second,
                                      make_pair(to, adj[to][i].first)));
        }
        if ((int)mst.size() != size() - 1) {
            if (print) cout << "\nPrim: the hospital map is not fully connected, "
                               "no spanning tree exists.\n";
            return -1;
        }
        if (print) printResult("MST using PRIM'S algorithm (start: " + names[start] + ")",
                               mst, total);
        return total;
    }

    // total length of ALL corridors, to show how much the MST saves
    int totalAllCorridors() const {
        int t = 0;
        for (size_t i = 0; i < edges.size(); i++) t += edges[i].length;
        return t;
    }
};

// ---------- helpers ----------
int readInt(const string &prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) return v;
        cout << "  Invalid input. Enter a number from " << lo << " to " << hi << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int pickPlace(const HospitalGraph &g, const string &prompt) {
    return readInt(prompt + " (0-" + to_string(g.size() - 1) + "): ", 0, g.size() - 1);
}

void loadHospital(HospitalGraph &g) {
    int entrance = g.addPlace("Entrance");
    int reception= g.addPlace("Reception");
    int er       = g.addPlace("Emergency Room");
    int icu      = g.addPlace("ICU");
    int ot       = g.addPlace("Operation Theatre");
    int radio    = g.addPlace("Radiology");
    int lab      = g.addPlace("Laboratory");
    int opd      = g.addPlace("OPD");
    int pharmacy = g.addPlace("Pharmacy");
    int ward     = g.addPlace("General Ward");

    g.addCorridor(entrance, reception, 20);
    g.addCorridor(entrance, er,        30);
    g.addCorridor(reception, opd,      40);
    g.addCorridor(reception, pharmacy, 25);
    g.addCorridor(er, icu,             35);
    g.addCorridor(er, ot,              45);
    g.addCorridor(er, radio,           50);
    g.addCorridor(icu, ot,             20);
    g.addCorridor(radio, lab,          30);
    g.addCorridor(opd, lab,            35);
    g.addCorridor(opd, ward,           60);
    g.addCorridor(icu, ward,           55);
    g.addCorridor(pharmacy, ward,      70);
}

int main() {
    HospitalGraph hospital;
    loadHospital(hospital);
    int choice;

    do {
        cout << "\n====== HOSPITAL PIPELINE PLANNER (MST) ======\n";
        cout << "1. Display hospital map\n";
        cout << "2. Add new department\n";
        cout << "3. Add new corridor\n";
        cout << "4. MST using Kruskal\n";
        cout << "5. MST using Prim\n";
        cout << "6. Compare Kruskal and Prim\n";
        cout << "0. Exit\n";
        choice = readInt("Enter your choice: ", 0, 6);

        switch (choice) {
        case 1:
            hospital.display();
            break;
        case 2: {
            string name;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Department name: ";
            getline(cin, name);
            if (name.empty()) { cout << "Name cannot be empty.\n"; break; }
            int id = hospital.addPlace(name);
            cout << "Added \"" << name << "\" with number " << id << ".\n";
            break;
        }
        case 3: {
            hospital.display();
            int a = pickPlace(hospital, "First place");
            int b = pickPlace(hospital, "Second place");
            int d = readInt("Length in metres (1-1000): ", 1, 1000);
            if (hospital.addCorridor(a, b, d)) cout << "Corridor added.\n";
            else cout << "Could not add corridor (places must be different).\n";
            break;
        }
        case 4:
            hospital.kruskal();
            break;
        case 5: {
            hospital.display();
            int s = pickPlace(hospital, "Start place");
            hospital.prim(s);
            break;
        }
        case 6: {
            int k = hospital.kruskal(false);
            int p = hospital.prim(0, false);
            cout << "\nAll corridors together : " << hospital.totalAllCorridors() << " m\n";
            if (k == -1 || p == -1) {
                cout << "The map is not fully connected, so no spanning tree exists.\n";
            } else {
                cout << "Kruskal MST total      : " << k << " m\n";
                cout << "Prim MST total         : " << p << " m\n";
                cout << (k == p ? "Both give the same minimum total.\n"
                                : "Totals differ - check the input.\n");
                cout << "Pipeline saved         : " << hospital.totalAllCorridors() - k << " m\n";
            }
            break;
        }
        case 0:
            cout << "Exiting. Goodbye!\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
