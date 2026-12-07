// ============================================================
// Lab 11 - Graph Implementation (Project)
// Project: Hospital Emergency Management System
// Part   : GRAPH (hospital map and patient routing)
// ------------------------------------------------------------
// Project idea
//   * Patients are registered in a PRIORITY QUEUE (most critical
//     condition is served first) - from the Priority Queue lab.
//   * The hospital building is a GRAPH:
//        Vertex = a department / room (Emergency Room, ICU, ...)
//        Edge   = a corridor between two places
//        Weight = corridor length in metres
//     When a patient is called, the graph is used to find the
//     SHORTEST route (Dijkstra) from the entrance to the
//     department they need. Corridors can be closed (blocked),
//     and the route is recalculated automatically.
//
// Menu
//   1. Display hospital map
//   2. Register patient
//   3. Call next patient and show route to their department
//   4. Display waiting list
//   5. Shortest route between any two places
//   6. Close / open a corridor
//   7. BFS traversal (places reachable by fewest corridors)
//   8. DFS traversal (recursive)
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <climits>
#include <limits>
using namespace std;

// ============================================================
// PART 1 : PATIENT + PRIORITY QUEUE (binary min-heap)
// ============================================================
struct Patient {
    int    id;
    string name;
    int    age;
    int    condition;      // 1=Critical 2=Serious 3=Moderate 4=Minor 5=Routine
    int    arrivalOrder;   // tie-breaker (first come, first served)
};

string conditionName(int c) {
    switch (c) {
        case 1:  return "Critical";
        case 2:  return "Serious";
        case 3:  return "Moderate";
        case 4:  return "Minor";
        case 5:  return "Routine";
        default: return "Unknown";
    }
}

class PriorityQueue {
private:
    static const int MAX = 100;
    Patient heap[MAX];
    int     size;

    bool higher(const Patient &a, const Patient &b) const {
        if (a.condition != b.condition) return a.condition < b.condition;
        return a.arrivalOrder < b.arrivalOrder;
    }
    void swapP(int i, int j) { Patient t = heap[i]; heap[i] = heap[j]; heap[j] = t; }
    void up(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (higher(heap[i], heap[p])) { swapP(i, p); i = p; } else break;
        }
    }
    void down(int i) {
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, b = i;
            if (l < size && higher(heap[l], heap[b])) b = l;
            if (r < size && higher(heap[r], heap[b])) b = r;
            if (b == i) break;
            swapP(i, b);
            i = b;
        }
    }
public:
    PriorityQueue() : size(0) {}
    bool isEmpty() const { return size == 0; }
    int  count()   const { return size; }

    bool enqueue(const Patient &p) {
        if (size == MAX) return false;
        heap[size] = p;
        up(size++);
        return true;
    }
    bool dequeue(Patient &out) {
        if (size == 0) return false;
        out = heap[0];
        heap[0] = heap[--size];
        down(0);
        return true;
    }
    void display() const {
        if (size == 0) { cout << "\nNo patients are waiting.\n"; return; }
        PriorityQueue temp = *this;      // copy, so the real queue is untouched
        Patient p;
        int pos = 1;
        cout << "\n------------------- WAITING LIST -------------------\n";
        while (temp.dequeue(p))
            cout << pos++ << ". [ID " << p.id << "] " << p.name << ", age " << p.age
                 << " - " << conditionName(p.condition) << "\n";
        cout << "----------------------------------------------------\n";
    }
};

// ============================================================
// PART 2 : HOSPITAL MAP (weighted undirected graph)
// ============================================================
struct Edge {
    int  to;
    int  length;      // metres
    bool blocked;     // true = corridor closed
};

class HospitalGraph {
private:
    vector<string>        names;
    vector<vector<Edge> > adj;

    void dfsRecursive(int v, vector<bool> &visited) const {
        visited[v] = true;
        cout << names[v] << "  ";
        for (size_t i = 0; i < adj[v].size(); i++)
            if (!adj[v][i].blocked && !visited[adj[v][i].to])
                dfsRecursive(adj[v][i].to, visited);
    }

public:
    int size() const { return (int)names.size(); }
    const string &nameOf(int i) const { return names[i]; }

    int addPlace(const string &name) {
        names.push_back(name);
        adj.push_back(vector<Edge>());
        return (int)names.size() - 1;
    }

    int findPlace(const string &name) const {
        for (int i = 0; i < size(); i++)
            if (names[i] == name) return i;
        return -1;
    }

    bool addCorridor(int a, int b, int len) {
        if (a < 0 || b < 0 || a >= size() || b >= size() || a == b || len <= 0)
            return false;
        Edge e1 = { b, len, false };
        Edge e2 = { a, len, false };
        adj[a].push_back(e1);
        adj[b].push_back(e2);
        return true;
    }

    // close (true) or open (false) the corridor between a and b
    bool setBlocked(int a, int b, bool state) {
        bool found = false;
        for (size_t i = 0; i < adj[a].size(); i++)
            if (adj[a][i].to == b) { adj[a][i].blocked = state; found = true; }
        for (size_t i = 0; i < adj[b].size(); i++)
            if (adj[b][i].to == a) adj[b][i].blocked = state;
        return found;
    }

    void display() const {
        cout << "\n------------------ HOSPITAL MAP ------------------\n";
        for (int i = 0; i < size(); i++) {
            cout << i << ". " << names[i] << "  ->  ";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << names[adj[i][j].to] << "(" << adj[i][j].length << "m";
                if (adj[i][j].blocked) cout << ", CLOSED";
                cout << ")  ";
            }
            cout << "\n";
        }
        cout << "--------------------------------------------------\n";
    }

    // Dijkstra - shortest route that avoids closed corridors
    void shortestRoute(int src, int dest) const {
        if (src == dest) { cout << "\nAlready at " << names[src] << ".\n"; return; }
        vector<int> dist(size(), INT_MAX), parent(size(), -1);
        priority_queue<pair<int,int>, vector<pair<int,int> >,
                       greater<pair<int,int> > > pq;
        dist[src] = 0;
        pq.push(make_pair(0, src));

        while (!pq.empty()) {
            int d = pq.top().first, u = pq.top().second;
            pq.pop();
            if (d > dist[u]) continue;
            for (size_t i = 0; i < adj[u].size(); i++) {
                if (adj[u][i].blocked) continue;
                int v = adj[u][i].to, nd = d + adj[u][i].length;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    parent[v] = u;
                    pq.push(make_pair(nd, v));
                }
            }
        }

        if (dist[dest] == INT_MAX) {
            cout << "\nNo open route from " << names[src] << " to " << names[dest] << ".\n";
            return;
        }
        vector<int> path;
        for (int v = dest; v != -1; v = parent[v]) path.push_back(v);
        cout << "\nRoute: ";
        for (int i = (int)path.size() - 1; i >= 0; i--) {
            cout << names[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\nDistance: " << dist[dest] << " metres\n";
    }

    void BFS(int start) const {
        vector<bool> visited(size(), false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "\nBFS from " << names[start] << ":\n  ";
        while (!q.empty()) {
            int v = q.front(); q.pop();
            cout << names[v] << "  ";
            for (size_t i = 0; i < adj[v].size(); i++) {
                int n = adj[v][i].to;
                if (!adj[v][i].blocked && !visited[n]) { visited[n] = true; q.push(n); }
            }
        }
        cout << "\n";
    }

    void DFS(int start) const {
        vector<bool> visited(size(), false);
        cout << "\nDFS from " << names[start] << ":\n  ";
        dfsRecursive(start, visited);
        cout << "\n";
    }
};

// ============================================================
// PART 3 : HELPERS AND MAIN
// ============================================================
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

// which department a patient is sent to, based on condition
string departmentFor(int condition) {
    switch (condition) {
        case 1:  return "ICU";
        case 2:  return "Emergency Room";
        case 3:  return "Radiology";
        default: return "OPD";
    }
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
    PriorityQueue queueOfPatients;
    loadHospital(hospital);

    int nextId = 1, arrivalCounter = 0, choice;
    const int ENTRANCE = 0;

    do {
        cout << "\n====== HOSPITAL EMERGENCY MANAGEMENT SYSTEM ======\n";
        cout << "1. Display hospital map\n";
        cout << "2. Register patient\n";
        cout << "3. Call next patient and show route\n";
        cout << "4. Display waiting list\n";
        cout << "5. Shortest route between two places\n";
        cout << "6. Close / open a corridor\n";
        cout << "7. BFS traversal\n";
        cout << "8. DFS traversal\n";
        cout << "0. Exit\n";
        choice = readInt("Enter your choice: ", 0, 8);

        switch (choice) {
        case 1:
            hospital.display();
            break;

        case 2: {
            Patient p;
            p.id = nextId++;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Patient name: ";
            getline(cin, p.name);
            p.age = readInt("Age: ", 0, 120);
            cout << "Condition: 1=Critical 2=Serious 3=Moderate 4=Minor 5=Routine\n";
            p.condition = readInt("Condition (1-5): ", 1, 5);
            p.arrivalOrder = arrivalCounter++;
            if (queueOfPatients.enqueue(p))
                cout << "Registered. Patient ID: " << p.id
                     << " | Department: " << departmentFor(p.condition) << "\n";
            else
                cout << "Queue is full.\n";
            break;
        }

        case 3: {
            Patient p;
            if (!queueOfPatients.dequeue(p)) { cout << "\nNo patients are waiting.\n"; break; }
            string dept = departmentFor(p.condition);
            cout << "\nNow serving: [ID " << p.id << "] " << p.name << ", age " << p.age
                 << " - " << conditionName(p.condition)
                 << "\nSend to: " << dept;
            hospital.shortestRoute(ENTRANCE, hospital.findPlace(dept));
            break;
        }

        case 4:
            queueOfPatients.display();
            break;

        case 5: {
            hospital.display();
            int a = pickPlace(hospital, "From");
            int b = pickPlace(hospital, "To");
            hospital.shortestRoute(a, b);
            break;
        }

        case 6: {
            hospital.display();
            int a = pickPlace(hospital, "Corridor between (first place)");
            int b = pickPlace(hospital, "and (second place)");
            int s = readInt("1 = Close corridor, 2 = Open corridor: ", 1, 2);
            if (hospital.setBlocked(a, b, s == 1))
                cout << "Corridor " << (s == 1 ? "closed." : "opened.") << "\n";
            else
                cout << "No corridor exists between those two places.\n";
            break;
        }

        case 7:
            hospital.display();
            hospital.BFS(pickPlace(hospital, "Start place"));
            break;

        case 8:
            hospital.display();
            hospital.DFS(pickPlace(hospital, "Start place"));
            break;

        case 0:
            cout << "Exiting. Goodbye!\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
