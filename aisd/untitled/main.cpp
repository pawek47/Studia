#include <cstdio>
#include <cmath>

const double EPS = 1e-9;

struct Task {
    int    id;
    double p;
};

struct TaskList {
    Task* data;
    int   size;
    int   capacity;
};

void initList(TaskList& L) {
    L.data     = nullptr;
    L.size     = 0;
    L.capacity = 0;
}

void freeList(TaskList& L) {
    delete[] L.data;
    L.data     = nullptr;
    L.size     = 0;
    L.capacity = 0;
}

static void ensureCapacity(TaskList& L, int needed) {
    if (needed <= L.capacity) return;
    int newCap = L.capacity == 0 ? 4 : L.capacity * 2;
    while (newCap < needed) newCap *= 2;

    Task* newData = new Task[newCap];
    for (int i = 0; i < L.size; i++) {
        newData[i] = L.data[i];
    }
    delete[] L.data;
    L.data = newData;
    L.capacity = newCap;
}

void pushBack(TaskList& L, const Task& t) {
    ensureCapacity(L, L.size + 1);
    L.data[L.size++] = t;
}

void insertAt(TaskList& L, int k, int id, double p) {
    if (k < 1) k = 1;
    if (k > L.size + 1) k = L.size + 1;

    ensureCapacity(L, L.size + 1);
    for (int i = L.size; i > k - 1; i--)
        L.data[i] = L.data[i - 1];
    L.data[k - 1] = {id, p};
    L.size++;
}

bool removeById(TaskList& L, int id) {
    for (int i = 0; i < L.size; i++) {
        if (L.data[i].id == id) {
            for (int j = i; j < L.size - 1; j++)
                L.data[j] = L.data[j + 1];
            L.size--;
            return true;
        }
    }
    return false;
}

bool cmpDesc(const Task& a, const Task& b) {
    if (a.p > b.p + EPS) return true;
    if (b.p > a.p + EPS) return false;
    return a.id < b.id;
}

bool cmpAsc(const Task& a, const Task& b) {
    if (a.p < b.p - EPS) return true;
    if (b.p < a.p - EPS) return false;
    return a.id < b.id;
}

void merge(Task* arr, int l, int m, int r, bool (*cmp)(const Task&, const Task&)) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Task* L = new Task[n1];
    Task* R = new Task[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (cmp(L[i], R[j])) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(Task* arr, int l, int r, bool (*cmp)(const Task&, const Task&)) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(arr, l, m, cmp);
    mergeSort(arr, m + 1, r, cmp);
    merge(arr, l, m, r, cmp);
}

struct SchedTask {
    int id;
    double end_time;
    bool preempted;
};

struct ProcList {
    SchedTask* tasks;
    int size;
    int capacity;
};

void initProc(ProcList& P) {
    P.tasks = nullptr;
    P.size = 0;
    P.capacity = 0;
}

void freeProc(ProcList& P) {
    delete[] P.tasks;
    P.tasks = nullptr;
    P.size = 0;
    P.capacity = 0;
}

void pushSched(ProcList& P, int id, double time, bool preempted = false) {
    if (P.size >= P.capacity) {
        P.capacity = P.capacity == 0 ? 4 : P.capacity * 2;
        SchedTask* newTasks = new SchedTask[P.capacity];
        for(int i = 0; i < P.size; i++) {
            newTasks[i] = P.tasks[i];
        }
        delete[] P.tasks;
        P.tasks = newTasks;
    }
    P.tasks[P.size++] = {id, time, preempted};
}

void printSchedule(ProcList* procs, int m, double cmax, double sigmac) {
    printf("Cmax: %g\n", cmax);
    printf("sigmaC: %g\n", sigmac);
    for (int i = 0; i < m; i++) {
        printf("M%d:", i + 1);
        for (int j = 0; j < procs[i].size; j++) {
            if (procs[i].tasks[j].preempted) {
                printf("( P%d = %g )", procs[i].tasks[j].id, procs[i].tasks[j].end_time);
            } else {
                printf("( C%d = %g )", procs[i].tasks[j].id, procs[i].tasks[j].end_time);
            }
        }
        printf("\n");
    }
}

void processBL(const TaskList& work, int m) {
    ProcList* procs = new ProcList[m];
    double* P_time = new double[m];
    for (int i = 0; i < m; i++) {
        initProc(procs[i]);
        P_time[i] = 0.0;
    }

    double sigmaC = 0.0;
    double Cmax = 0.0;

    for (int i = 0; i < work.size; i++) {
        int min_idx = 0;
        for (int j = 1; j < m; j++) {
            if (P_time[j] < P_time[min_idx] - EPS) min_idx = j;
        }
        P_time[min_idx] += work.data[i].p;
        pushSched(procs[min_idx], work.data[i].id, P_time[min_idx]);
        sigmaC += P_time[min_idx];
        if (P_time[min_idx] > Cmax) Cmax = P_time[min_idx];
    }

    printSchedule(procs, m, Cmax, sigmaC);

    for (int i = 0; i < m; i++) freeProc(procs[i]);
    delete[] procs;
    delete[] P_time;
}

void processS(const TaskList& workAsc, int m) {
    TaskList* pTasks = new TaskList[m];
    for (int i = 0; i < m; i++) initList(pTasks[i]);

    int proc_idx = 0;
    for (int i = workAsc.size - 1; i >= 0; i--) {
        pushBack(pTasks[proc_idx], workAsc.data[i]);
        proc_idx = (proc_idx + 1) % m;
    }

    ProcList* procs = new ProcList[m];
    double sigmaC = 0.0;
    double Cmax = 0.0;

    for (int i = 0; i < m; i++) {
        initProc(procs[i]);
        if (pTasks[i].size > 0) {
            mergeSort(pTasks[i].data, 0, pTasks[i].size - 1, cmpAsc);
        }

        double t = 0.0;
        for (int j = 0; j < pTasks[i].size; j++) {
            t += pTasks[i].data[j].p;
            pushSched(procs[i], pTasks[i].data[j].id, t);
            sigmaC += t;
        }
        if (t > Cmax) Cmax = t;
        freeList(pTasks[i]);
    }

    printSchedule(procs, m, Cmax, sigmaC);

    for (int i = 0; i < m; i++) freeProc(procs[i]);
    delete[] procs;
    delete[] pTasks;
}

void processM(const TaskList& L, int m) {
    double sum = 0.0, max_p = 0.0;
    for (int i = 0; i < L.size; i++) {
        sum += L.data[i].p;
        if (L.data[i].p > max_p) max_p = L.data[i].p;
    }

    double cmax = sum / m;
    if (max_p > cmax) cmax = max_p;

    ProcList* procs = new ProcList[m];
    for (int i = 0; i < m; i++) initProc(procs[i]);

    int curr_proc = 0;
    double curr_time = 0.0;
    double sigmaC = 0.0;

    for (int i = 0; i < L.size; i++) {
        double rem = L.data[i].p;
        int id = L.data[i].id;

        while (rem > EPS) {
            if (curr_time + rem <= cmax + EPS) {
                curr_time += rem;
                pushSched(procs[curr_proc], id, curr_time, false);
                rem = 0.0;
                sigmaC += curr_time;
                if (curr_time >= cmax - EPS) {
                    curr_proc++;
                    curr_time = 0.0;
                }
            } else {
                double chunk = cmax - curr_time;
                pushSched(procs[curr_proc], id, cmax, true);
                rem -= chunk;
                curr_proc++;
                curr_time = 0.0;
            }
        }
    }

    printSchedule(procs, m, cmax, sigmaC);

    for (int i = 0; i < m; i++) freeProc(procs[i]);
    delete[] procs;
}

void solveA(const TaskList& L, int task_idx, double* current_P, int m, double& opt_cmax) {
    if (task_idx == L.size) {
        double max_val = 0;
        for (int i = 0; i < m; i++) {
            if (current_P[i] > max_val) max_val = current_P[i];
        }
        if (max_val < opt_cmax) opt_cmax = max_val;
        return;
    }

    for (int i = 0; i < m; i++) {
        if (i > 0 && current_P[i] == 0 && current_P[i-1] == 0) continue;

        current_P[i] += L.data[task_idx].p;
        if (current_P[i] < opt_cmax) {
            solveA(L, task_idx + 1, current_P, m, opt_cmax);
        }
        current_P[i] -= L.data[task_idx].p;
    }
}

void processA(const TaskList& L, int m) {
    double opt_cmax = 1e9;
    double* current_P = new double[m]();

    solveA(L, 0, current_P, m, opt_cmax);

    printf("Copt: %g\n", opt_cmax);
    delete[] current_P;
}

void ensureSortedDesc(const TaskList& source, TaskList& sorted, bool& isSorted) {
    if (!isSorted) {
        sorted.size = 0;
        for (int i = 0; i < source.size; i++) {
            pushBack(sorted, source.data[i]);
        }
        if (sorted.size > 0) {
            mergeSort(sorted.data, 0, sorted.size - 1, cmpDesc);
        }
        isSorted = true;
    }
}

void ensureSortedAsc(const TaskList& source, TaskList& sorted, bool& isSorted) {
    if (!isSorted) {
        sorted.size = 0;
        for (int i = 0; i < source.size; i++) {
            pushBack(sorted, source.data[i]);
        }
        if (sorted.size > 0) {
            mergeSort(sorted.data, 0, sorted.size - 1, cmpAsc);
        }
        isSorted = true;
    }
}

int main() {
    TaskList list;
    initList(list);

    TaskList sortedListDesc;
    initList(sortedListDesc);
    bool isSortedDesc = false;

    TaskList sortedListAsc;
    initList(sortedListAsc);
    bool isSortedAsc = false;

    int totalAdded = 0;
    int n;

    if (scanf("%d", &n) == 1) {
        for (int i = 0; i < n; i++) {
            double p;
            scanf("%lf", &p);
            totalAdded++;
            insertAt(list, i + 1, totalAdded, p);
        }
    }

    char op;
    while (scanf(" %c", &op) == 1) {
        if (op == '+') {
            int k; double p;
            scanf("%d %lf", &k, &p);
            totalAdded++;
            insertAt(list, k, totalAdded, p);
            isSortedDesc = false;
            isSortedAsc = false;

        } else if (op == '-') {
            int id;
            scanf("%d", &id);
            if (removeById(list, id)) {
                isSortedDesc = false;
                isSortedAsc = false;
            }

        } else if (op == 'B') {
            int m; scanf("%d", &m);
            processBL(list, m);

        } else if (op == 'L') {
            int m; scanf("%d", &m);
            ensureSortedDesc(list, sortedListDesc, isSortedDesc);
            processBL(sortedListDesc, m);

        } else if (op == 'S') {
            int m; scanf("%d", &m);
            ensureSortedAsc(list, sortedListAsc, isSortedAsc);
            processS(sortedListAsc, m);

        } else if (op == 'M') {
            int m; scanf("%d", &m);
            processM(list, m);

        } else if (op == 'A') {
            int m; scanf("%d", &m);
            processA(list, m);
        }
    }

    freeList(list);
    freeList(sortedListDesc);
    freeList(sortedListAsc);
    return 0;
}