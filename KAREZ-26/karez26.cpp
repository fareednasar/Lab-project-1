// KAREZ-26 Assignment 3 - water for the valley
// Rules followed: only iostream + iomanip, no string/vector/struct/pointers,
// no global variables (only global const values), no float/double.
#include <iostream>
#include <iomanip>
using namespace std;

// ===== EDIT THESE TWO LINES WITH YOUR OWN DETAILS =====
const char STUDENT_NAME[] = "Fareedullah Khan Nasar";
const char STUDENT_CMS[] = "not shared";
// ======================================================

const int MOD = 1000000007;   // signature modulus
const int MODW = 1000003;     // walk-count modulus (Part 5)
const int MAXN = 20;          // max mohallas
const int MAXM = 16;          // max tanker requests
const int MAXR = 20;          // max map rows
const int MAXC = 24;          // max map columns
const int MAXNR = 10;         // max reservoirs
const int MAXB = 480;         // max basins (one per cell)

const int P_N = 0, P_PCT = 1, P_VAR = 2, P_M = 3, P_Q = 4, P_R = 5, P_C = 6;
const int P_SM = 7, P_DIR = 8, P_KW = 9, P_KB = 10, P_NR = 11, P_K = 12;
const char PAR_NAMES[13][5] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};

// direction letters: 0 = N, 1 = E, 2 = S, 3 = W ; ORD[DIR] is the order to look
const int ORD[8][4] = {{0,1,2,3},{1,2,3,0},{2,3,0,1},{3,0,1,2},{0,3,2,1},{3,2,1,0},{2,1,0,3},{1,0,3,2}};
const int DR[4] = {-1, 0, 1, 0};
const int DC[4] = {0, 1, 0, -1};
const char TYPE_LETTERS[] = "HSRF";
const char CMD_NAMES[16][10] = {"", "ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES",
                                "REPORT", "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"};

// ---------------------------------------------------------------- generator
// Moves the random state one step. Input: state. Output: new state (also returned).
long long nextRandom(long long &state) {
    state = (state * 48271) % 2147483647;
    return state;
}

// Random whole number from lo to hi. Input: state, lo, hi. Output: the number.
int rnd(long long &state, int lo, int hi) {
    return lo + (int)(nextRandom(state) % (hi - lo + 1));
}

// Starts the generator for part p. Input: id, p. Output: state (after 10 warm-up calls).
void startPart(long long &state, int id, int p) {
    state = (long long)id * 10 + p;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

// Adds one number x into the signature S. Output: S changes.
void addSig(long long &S, long long x) {
    S = (S * 31 + x) % MOD;
}

// Own absolute value function.
int myAbs(int x) {
    return x < 0 ? -x : x;
}

// Prints a signature line like "P1 SIGNATURE = 123".
void printSig(int part, long long S) {
    cout << "P" << part << " SIGNATURE = " << S << endl;
}

// ---------------------------------------------------------------- text tools
// Length of a text (number of characters before the end mark).
int lengthText(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// Compares two texts. Output: 0 equal, negative if a < b, positive if a > b.
int cmpText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return (int)a[i] - (int)b[i];
}

// Copies text src into dst.
void copyText(char dst[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

// Changes small letters of s to capital letters.
void upperText(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = s[i] - 'a' + 'A';
}

// Splits a line into words (at most maxw). Output: words in w, returns how many.
int splitWords(char line[], char w[][101], int maxw) {
    int n = 0, i = 0;
    while (line[i] != '\0' && n < maxw) {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') i++;
        if (line[i] == '\0') break;
        int k = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            w[n][k] = line[i];
            k++;
            i++;
        }
        w[n][k] = '\0';
        n++;
    }
    return n;
}

// Text to number. Output: val. Returns 0 = ok, 1 = missing, 2 = bad number.
int textToNum(const char s[], int &val) {
    int n = lengthText(s);
    val = 0;
    if (n == 0) return 1;
    if (n > 9) return 2;
    for (int i = 0; i < n; i++) {
        if (s[i] < '0' || s[i] > '9') return 2;
        val = val * 10 + (s[i] - '0');
    }
    return 0;
}

// ---------------------------------------------------------------- Part 0
// Computes the 13 personal parameters from the ID. Output: par[0..12].
void computeParams(int id, int par[]) {
    par[P_N] = 12 + id % 7;
    par[P_PCT] = 40 + id % 31;
    par[P_VAR] = id % 2;
    par[P_M] = 10 + id % 6;
    par[P_Q] = 12000 + 500 * (id % 13);
    par[P_R] = 12 + id % 5;
    par[P_C] = 16 + (id / 10) % 7;
    par[P_SM] = 5 + (id / 100) % 3;
    par[P_DIR] = id % 8;
    par[P_KW] = 2 + (id / 1000) % 3;
    par[P_KB] = 3 + (id / 10000) % 4;
    par[P_NR] = 6 + (id / 7) % 3;
    par[P_K] = 20 + id % 11;
}

// Prints the personal parameter sheet.
void printParams(int id, int par[]) {
    cout << "=== PART 0: PERSONAL DATA ===" << endl;
    cout << "ID = " << id << endl;
    for (int i = 0; i < 13; i++)
        cout << setw(4) << PAR_NAMES[i] << " = " << par[i] << endl;
}

// Part 0: computes (and prints if show) the parameters. Returns the P0 signature.
long long part0(int id, bool show) {
    int par[13];
    computeParams(id, par);
    long long S = 0;
    for (int i = 0; i < 13; i++) addSig(S, par[i]);
    if (show) {
        printParams(id, par);
        printSig(0, S);
    }
    return S;
}

// ---------------------------------------------------------------- Part 1
// Gives the type number (H=1, S=2, R=3, F=4) for a dice roll t (1 to 100).
int typeFromRoll(int t) {
    if (t <= 8) return 1;
    if (t <= 20) return 2;
    if (t <= 40) return 4;
    return 3;
}

// Gives size range and litres per unit for a type number.
void typeInfo(int type, int &lo, int &hi, int &rate) {
    switch (type) {
        case 1: lo = 50;  hi = 400;  rate = 120;  break;
        case 2: lo = 200; hi = 1500; rate = 20;   break;
        case 3: lo = 300; hi = 6000; rate = 75;   break;
        default: lo = 5;  hi = 60;   rate = 3000; break;
    }
}

// Writes a code like "KD-417" into out (7 characters with the end mark).
void makeCode(char out[], int a, int b, int num) {
    out[0] = 'A' + a;
    out[1] = 'A' + b;
    out[2] = '-';
    out[3] = '0' + num / 100;
    out[4] = '0' + (num / 10) % 10;
    out[5] = '0' + num % 10;
    out[6] = '\0';
}

// Is the candidate code the same as one of the first count codes?
bool codeUsed(char code[][7], int count, char cand[]) {
    for (int i = 0; i < count; i++)
        if (cmpText(code[i], cand) == 0) return true;
    return false;
}

// Builds all N mohallas using the generator (part 1). Output: all arrays and D.
void buildPeople(int id, int N, int typ[], int sz[], char code[][7], long long dem[],
                 int lr[], int lc[], long long &D) {
    long long st;
    startPart(st, id, 1);
    D = 0;
    for (int i = 0; i < N; i++) {
        typ[i] = typeFromRoll(rnd(st, 1, 100));
        int lo, hi, rate;
        typeInfo(typ[i], lo, hi, rate);
        sz[i] = rnd(st, lo, hi);
        dem[i] = (long long)sz[i] * rate;
        do {
            int a = rnd(st, 0, 25);
            int b = rnd(st, 0, 25);
            int num = rnd(st, 100, 999);
            makeCode(code[i], a, b, num);
        } while (codeUsed(code, i, code[i]));
        lr[i] = rnd(st, 0, 99);
        lc[i] = rnd(st, 0, 99);
        D += dem[i];
    }
}

// Prints the mohalla table, the totals per type and the total demand.
void printPeople(int N, int typ[], int sz[], char code[][7], long long dem[],
                 int lr[], int lc[], long long D) {
    cout << "No  Code    Type  Size   Demand    Location" << endl;
    for (int i = 0; i < N; i++) {
        cout << setw(2) << i + 1 << "  " << code[i] << "  " << TYPE_LETTERS[typ[i] - 1] << setw(8)
             << sz[i] << setw(10) << dem[i] << "    (" << lr[i] << ", " << lc[i] << ")" << endl;
    }
    for (int t = 1; t <= 4; t++) {
        int cnt = 0;
        long long tot = 0;
        for (int i = 0; i < N; i++)
            if (typ[i] == t) {
                cnt++;
                tot += dem[i];
            }
        cout << "Type " << TYPE_LETTERS[t - 1] << ": " << cnt << " mohallas, total demand " << tot << endl;
    }
    cout << "Total demand D = " << D << endl;
}

// Makes the P1 signature from all mohalla data.
long long sigPeople(int N, int typ[], int sz[], char code[][7], long long dem[],
                    int lr[], int lc[], long long D) {
    long long S = 0;
    for (int i = 0; i < N; i++) {
        addSig(S, typ[i]);
        addSig(S, sz[i]);
        for (int k = 0; k < 6; k++) addSig(S, (int)code[i][k]);
        addSig(S, lr[i]);
        addSig(S, lc[i]);
        addSig(S, dem[i]);
    }
    addSig(S, D);
    return S;
}

// Part 1: builds the mohallas, prints them if show. Returns the P1 signature.
long long part1(int id, bool show) {
    int par[13], typ[MAXN], sz[MAXN], lr[MAXN], lc[MAXN];
    char code[MAXN][7];
    long long dem[MAXN], D;
    computeParams(id, par);
    buildPeople(id, par[P_N], typ, sz, code, dem, lr, lc, D);
    long long S = sigPeople(par[P_N], typ, sz, code, dem, lr, lc, D);
    if (show) {
        cout << "=== PART 1: PEOPLE ===" << endl;
        printPeople(par[P_N], typ, sz, code, dem, lr, lc, D);
        printSig(1, S);
    }
    return S;
}

// ---------------------------------------------------------------- Part 2
// Must mohalla i be served before mohalla j in Policy A?
bool servedBefore(int i, int j, int typ[], long long dem[], int var) {
    if (typ[i] != typ[j]) return typ[i] < typ[j];
    if (dem[i] != dem[j]) return (var == 0) ? dem[i] < dem[j] : dem[i] > dem[j];
    return i < j;
}

// Selection sort of mohalla numbers into the Policy A serving order. Output: ord[].
void sortOrder(int n, int ord[], int typ[], long long dem[], int var) {
    for (int i = 0; i < n; i++) ord[i] = i;
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++)
            if (servedBefore(ord[j], ord[best], typ, dem, var)) best = j;
        int tmp = ord[i];
        ord[i] = ord[best];
        ord[best] = tmp;
    }
}

// Policy A: gives water down the serving order. Output: a[].
void policyA(int n, long long V, int ord[], long long dem[], long long a[]) {
    long long left = V;
    for (int k = 0; k < n; k++) {
        int i = ord[k];
        if (left >= dem[i]) a[i] = dem[i];
        else a[i] = left;
        left -= a[i];
    }
}

// Largest-remainder sharing of V litres among the flagged mohallas only.
// Output: a[i] for flagged i (others are not touched).
void shareB(int n, long long V, long long d[], int flag[], long long a[]) {
    long long DD = 0, rem[MAXN], sum = 0;
    int used[MAXN];
    for (int i = 0; i < n; i++)
        if (flag[i]) DD += d[i];
    if (DD == 0) return;
    for (int i = 0; i < n; i++) {
        used[i] = 0;
        rem[i] = -1;
        if (!flag[i]) continue;
        if (V >= DD) {
            a[i] = d[i];
        } else {
            a[i] = V * d[i] / DD;
            rem[i] = V * d[i] % DD;
            sum += a[i];
        }
    }
    if (V >= DD) return;
    long long left = V - sum;
    for (long long k = 0; k < left; k++) {
        int best = -1;
        for (int i = 0; i < n; i++)
            if (flag[i] && !used[i] && (best == -1 || rem[i] > rem[best])) best = i;
        if (best == -1) break;
        used[best] = 1;
        a[best]++;
    }
}

// Policy C (mine): hospitals first and in full; the rest share what is left
// with the same percentage (Policy B). If water is too little, hospitals share it.
void policyC(int n, long long V, int typ[], long long dem[], long long a[]) {
    int flag[MAXN];
    long long DH = 0;
    for (int i = 0; i < n; i++) {
        a[i] = 0;
        if (typ[i] == 1) DH += dem[i];
    }
    if (V >= DH) {
        for (int i = 0; i < n; i++) {
            flag[i] = (typ[i] != 1) ? 1 : 0;
            if (typ[i] == 1) a[i] = dem[i];
        }
        shareB(n, V - DH, dem, flag, a);
    } else {
        for (int i = 0; i < n; i++) flag[i] = (typ[i] == 1) ? 1 : 0;
        shareB(n, V, dem, flag, a);
    }
}

// Four measures of a policy. Output: full, zero, minp, avg.
void measures(int n, long long a[], long long d[], int &full, int &zero, int &minp, int &avg) {
    long long sum = 0, mn = 1000000;
    full = 0;
    zero = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] == d[i]) full++;
        if (a[i] == 0) zero++;
        long long pc = a[i] * 100 / d[i];
        if (pc < mn) mn = pc;
        sum += pc;
    }
    minp = (int)mn;
    avg = (int)(sum / n);
}

// Sorts a long long array from small to large (selection sort).
void sortLL(int n, long long arr[]) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[best]) best = j;
        long long tmp = arr[i];
        arr[i] = arr[best];
        arr[best] = tmp;
    }
}

// Binary search: how many values are <= X. Output: comps (comparisons).
int binaryCount(int n, long long sorted[], long long X, int &comps) {
    int lo = 0, hi = n;
    comps = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comps++;
        if (sorted[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// Linear search: how many values are <= X. Output: comps (comparisons).
int linearCount(int n, long long sorted[], long long X, int &comps) {
    int pos = 0;
    comps = 0;
    while (pos < n) {
        comps++;
        if (sorted[pos] > X) break;
        pos++;
    }
    return pos;
}

// Prints the table of demands and litres for the three policies.
void printShareTable(int n, long long d[], long long a[], long long b[], long long c[]) {
    cout << "No   Demand   PolicyA   PolicyB   PolicyC" << endl;
    for (int i = 0; i < n; i++)
        cout << setw(2) << i + 1 << setw(9) << d[i] << setw(10) << a[i] << setw(10) << b[i]
             << setw(10) << c[i] << endl;
}

// Prints and signs the four measures of one policy. Output: S changes.
void showMeasures(const char name[], int n, long long a[], long long d[], long long &S, bool show, bool sign) {
    int full, zero, minp, avg;
    measures(n, a, d, full, zero, minp, avg);
    if (show)
        cout << name << ": FULL " << full << ", ZERO " << zero << ", MIN% " << minp << ", AVG% " << avg << endl;
    if (sign) {
        addSig(S, full);
        addSig(S, zero);
        addSig(S, minp);
        addSig(S, avg);
    }
}

// Does the two searches for X1..X3, prints them if show, adds them to S.
void searchPart(int n, long long d[], long long V, long long &S, bool show) {
    long long sorted[MAXN], X[3];
    for (int i = 0; i < n; i++) sorted[i] = d[i];
    sortLL(n, sorted);
    X[0] = V / n;
    X[1] = 50000;
    X[2] = 250000;
    for (int k = 0; k < 3; k++) {
        int cb, cl;
        int ab = binaryCount(n, sorted, X[k], cb);
        int al = linearCount(n, sorted, X[k], cl);
        if (show)
            cout << "X" << k + 1 << " = " << X[k] << ": binary " << ab << " (" << cb << " comparisons), linear "
                 << al << " (" << cl << " comparisons)" << endl;
        addSig(S, X[k]);
        addSig(S, ab);
        addSig(S, cb);
        addSig(S, cl);
    }
}

// Part 2: shares the water in three ways. Returns the P2 signature.
long long part2(int id, bool show) {
    int par[13], typ[MAXN], sz[MAXN], lr[MAXN], lc[MAXN], ord[MAXN], flag[MAXN];
    char code[MAXN][7];
    long long dem[MAXN], D, a[MAXN], b[MAXN], c[MAXN], S = 0;
    computeParams(id, par);
    int n = par[P_N];
    buildPeople(id, n, typ, sz, code, dem, lr, lc, D);
    long long V = D * par[P_PCT] / 100;
    sortOrder(n, ord, typ, dem, par[P_VAR]);
    policyA(n, V, ord, dem, a);
    for (int i = 0; i < n; i++) {
        flag[i] = 1;
        b[i] = 0;
    }
    shareB(n, V, dem, flag, b);
    policyC(n, V, typ, dem, c);
    if (show) {
        cout << "=== PART 2: SHARING THE WATER ===" << endl << "V = " << V << endl << "Policy A order:";
        for (int k = 0; k < n; k++) cout << " " << ord[k] + 1;
        cout << endl;
        printShareTable(n, dem, a, b, c);
    }
    addSig(S, V);
    for (int i = 0; i < n; i++) addSig(S, a[i]);
    for (int i = 0; i < n; i++) addSig(S, b[i]);
    showMeasures("Policy A", n, a, dem, S, show, true);
    showMeasures("Policy B", n, b, dem, S, show, true);
    showMeasures("Policy C", n, c, dem, S, show, false);
    searchPart(n, dem, V, S, show);
    if (show) printSig(2, S);
    return S;
}

// ---------------------------------------------------------------- Part 3
// Makes the M tanker requests. Output: s[] (litres) and p[] (priority).
void makeRequests(int id, int M, int s[], int p[]) {
    long long st;
    startPart(st, id, 3);
    for (int j = 0; j < M; j++) {
        s[j] = rnd(st, 10, 90) * 100;
        p[j] = rnd(st, 1, 9);
    }
}

// Checks the finished group (all requests decided) and keeps it if it is strictly better.
void checkGroup(int M, int Q, int L, int P, int cur[], int bestSel[], int &bestP, int &bestL) {
    if (L <= Q && (P > bestP || (P == bestP && L < bestL))) {
        bestP = P;
        bestL = L;
        for (int i = 0; i < M; i++) bestSel[i] = cur[i];
    }
}

// VERSION 1 (recursive): always makes TAKE and SKIP; checks "total <= Q" only at the end.
// j = next request, L/P = litres/priority so far, calls counts every call.
void tankerV1(int j, int M, int s[], int p[], int Q, int L, int P,
              int cur[], int bestSel[], int &bestP, int &bestL, int &calls) {
    calls++;
    if (j == M) {
        checkGroup(M, Q, L, P, cur, bestSel, bestP, bestL);
        return;
    }
    cur[j] = 1;
    tankerV1(j + 1, M, s, p, Q, L + s[j], P + p[j], cur, bestSel, bestP, bestL, calls);
    cur[j] = 0;
    tankerV1(j + 1, M, s, p, Q, L, P, cur, bestSel, bestP, bestL, calls);
}

// VERSION 2 (recursive): like Version 1, but no TAKE call if the request does not fit.
void tankerV2(int j, int M, int s[], int p[], int Q, int L, int P,
              int cur[], int bestSel[], int &bestP, int &bestL, int &calls) {
    calls++;
    if (j == M) {
        checkGroup(M, Q, L, P, cur, bestSel, bestP, bestL);
        return;
    }
    if (L + s[j] <= Q) {
        cur[j] = 1;
        tankerV2(j + 1, M, s, p, Q, L + s[j], P + p[j], cur, bestSel, bestP, bestL, calls);
        cur[j] = 0;
    }
    tankerV2(j + 1, M, s, p, Q, L, P, cur, bestSel, bestP, bestL, calls);
}

// VERSION 3 (recursive): like Version 2, and returns at once if
// (priority so far + priority of all undecided requests) < best priority. suf[j] = sum of p[j..].
void tankerV3(int j, int M, int s[], int p[], int suf[], int Q, int L, int P,
              int cur[], int bestSel[], int &bestP, int &bestL, int &calls) {
    calls++;
    if (P + suf[j] < bestP) return;
    if (j == M) {
        checkGroup(M, Q, L, P, cur, bestSel, bestP, bestL);
        return;
    }
    if (L + s[j] <= Q) {
        cur[j] = 1;
        tankerV3(j + 1, M, s, p, suf, Q, L + s[j], P + p[j], cur, bestSel, bestP, bestL, calls);
        cur[j] = 0;
    }
    tankerV3(j + 1, M, s, p, suf, Q, L, P, cur, bestSel, bestP, bestL, calls);
}

// Runs one version of the search from the start. Output: bestSel, bestP, bestL, calls.
void runTanker(int ver, int M, int s[], int p[], int Q, int bestSel[], int &bestP, int &bestL, int &calls) {
    int suf[MAXM + 1], cur[MAXM];
    suf[M] = 0;
    for (int j = M - 1; j >= 0; j--) suf[j] = suf[j + 1] + p[j];
    for (int j = 0; j < M; j++) {
        cur[j] = 0;
        bestSel[j] = 0;
    }
    bestP = 0;
    bestL = 0;
    calls = 0;
    if (ver == 1) tankerV1(0, M, s, p, Q, 0, 0, cur, bestSel, bestP, bestL, calls);
    else if (ver == 2) tankerV2(0, M, s, p, Q, 0, 0, cur, bestSel, bestP, bestL, calls);
    else tankerV3(0, M, s, p, suf, Q, 0, 0, cur, bestSel, bestP, bestL, calls);
}

// Are two chosen groups the same?
bool sameGroup(int M, int x[], int y[]) {
    for (int i = 0; i < M; i++)
        if (x[i] != y[i]) return false;
    return true;
}

// Prints the chosen request numbers.
void printGroup(int M, int sel[]) {
    for (int i = 0; i < M; i++)
        if (sel[i] == 1) cout << " " << i + 1;
}

// Adds a chosen group (request numbers) to the signature S.
void sigGroup(int M, int sel[], long long &S) {
    for (int i = 0; i < M; i++)
        if (sel[i] == 1) addSig(S, i + 1);
}

// Part 3: the emergency tanker. Returns the P3 signature.
long long part3(int id, bool show) {
    int par[13], s[MAXM], p[MAXM], sel[4][MAXM], bp[4], bl[4], calls[4];
    long long S = 0;
    computeParams(id, par);
    int M = par[P_M], Q = par[P_Q];
    makeRequests(id, M, s, p);
    for (int v = 1; v <= 3; v++) runTanker(v, M, s, p, Q, sel[v], bp[v], bl[v], calls[v]);
    bool same = sameGroup(M, sel[1], sel[2]) && sameGroup(M, sel[2], sel[3]);
    int tsel[MAXM], tp, tl, tc, Q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    runTanker(2, 4, s, p, Q4, tsel, tp, tl, tc);
    if (show) {
        cout << "=== PART 3: THE EMERGENCY TANKER ===" << endl << "Tanker capacity Q = " << Q << endl;
        for (int j = 0; j < M; j++) cout << "Request " << j + 1 << ": " << s[j] << " litres, priority " << p[j] << endl;
        cout << "Best group:";
        printGroup(M, sel[3]);
        cout << " (" << bl[3] << " litres, priority " << bp[3] << ")" << endl;
        cout << "Calls: Version 1 = " << calls[1] << ", Version 2 = " << calls[2] << ", Version 3 = " << calls[3] << endl;
        cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << endl;
        cout << "Small test: Q4 = " << Q4 << ", best group";
        printGroup(4, tsel);
        cout << " (" << tl << " litres, priority " << tp << "), " << tc << " calls" << endl;
    }
    for (int j = 0; j < M; j++) {
        addSig(S, s[j]);
        addSig(S, p[j]);
    }
    sigGroup(M, sel[3], S);
    addSig(S, bp[3]);
    addSig(S, bl[3]);
    for (int v = 1; v <= 3; v++) addSig(S, calls[v]);
    addSig(S, Q4);
    sigGroup(4, tsel, S);
    addSig(S, tp);
    addSig(S, tl);
    addSig(S, tc);
    if (show) printSig(3, S);
    return S;
}

// ---------------------------------------------------------------- Part 4
// Step 1: raw random heights.
void rawHeights(long long &st, int R, int C, int h[][MAXC]) {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) h[i][j] = rnd(st, 0, 499);
}

// One smoothing round: every cell becomes the average of itself and its neighbours.
void smoothOnce(int R, int C, int h[][MAXC]) {
    int nh[MAXR][MAXC];
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int sum = h[i][j], cnt = 1;
            if (i > 0) { sum += h[i - 1][j]; cnt++; }
            if (j < C - 1) { sum += h[i][j + 1]; cnt++; }
            if (i < R - 1) { sum += h[i + 1][j]; cnt++; }
            if (j > 0) { sum += h[i][j - 1]; cnt++; }
            nh[i][j] = sum / cnt;
        }
    }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) h[i][j] = nh[i][j];
}

// Step 3: adds the valley shape (bowl around a random centre).
void addValley(long long &st, int R, int C, int h[][MAXC]) {
    int cr = rnd(st, 0, R - 1);
    int cc = rnd(st, 0, C - 1);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
}

// Marks count free cells with mark (1 = well, 2 = rock). Draws again if the cell is taken.
void placeMarks(long long &st, int R, int C, int kind[][MAXC], int count, int mark) {
    for (int k = 0; k < count; k++) {
        int r, c;
        do {
            r = rnd(st, 0, R - 1);
            c = rnd(st, 0, C - 1);
        } while (kind[r][c] != 0);
        kind[r][c] = mark;
    }
}

// Step 6: the storm. Output: rain[][] in mm (0 on rocks and far away).
void makeRain(long long &st, int R, int C, int kind[][MAXC], int rain[][MAXC]) {
    int sr = rnd(st, 0, R - 1);
    int sc = rnd(st, 0, C - 1);
    int P = rnd(st, 60, 120);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int mm = P - 6 * (myAbs(i - sr) + myAbs(j - sc));
            rain[i][j] = (mm < 0 || kind[i][j] == 2) ? 0 : mm;
        }
    }
}

// Builds the whole map in the exact order of the assignment.
void buildMap(int id, int par[], int h[][MAXC], int kind[][MAXC], int rain[][MAXC]) {
    long long st;
    int R = par[P_R], C = par[P_C];
    startPart(st, id, 4);
    rawHeights(st, R, C, h);
    for (int k = 0; k < par[P_SM]; k++) smoothOnce(R, C, h);
    addValley(st, R, C, h);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) kind[i][j] = 0;
    placeMarks(st, R, C, kind, par[P_KW], 1);
    placeMarks(st, R, C, kind, par[P_KB], 2);
    makeRain(st, R, C, kind, rain);
}

// Where does the water of (r,c) go next? Output: nr, nc (same cell = it is a sink).
void nextCell(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dir, int &nr, int &nc) {
    nr = r;
    nc = c;
    if (kind[r][c] == 1) return;
    int bestH = h[r][c];
    for (int k = 0; k < 4; k++) {
        int d = ORD[dir][k];
        int rr = r + DR[d], cc = c + DC[d];
        if (rr < 0 || rr >= R || cc < 0 || cc >= C || kind[rr][cc] == 2) continue;
        if (h[rr][cc] < bestH) {
            bestH = h[rr][cc];
            nr = rr;
            nc = cc;
        }
    }
}

// findSink WITH memory (recursive). Output: outR, outC = the sink. calls counts all calls.
void sinkMemo(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dir,
              int sr[][MAXC], int sc[][MAXC], int &calls, int &outR, int &outC) {
    calls++;
    if (sr[r][c] != -1) {
        outR = sr[r][c];
        outC = sc[r][c];
        return;
    }
    int nr, nc;
    nextCell(r, c, R, C, h, kind, dir, nr, nc);
    if (nr == r && nc == c) {
        outR = r;
        outC = c;
    } else {
        sinkMemo(nr, nc, R, C, h, kind, dir, sr, sc, calls, outR, outC);
    }
    sr[r][c] = outR;
    sc[r][c] = outC;
}

// findSink WITHOUT memory (recursive). Output: outR, outC. calls counts all calls.
void sinkPlain(int r, int c, int R, int C, int h[][MAXC], int kind[][MAXC], int dir,
               int &calls, int &outR, int &outC) {
    calls++;
    int nr, nc;
    nextCell(r, c, R, C, h, kind, dir, nr, nc);
    if (nr == r && nc == c) {
        outR = r;
        outC = c;
    } else {
        sinkPlain(nr, nc, R, C, h, kind, dir, calls, outR, outC);
    }
}

// Calls both findSink versions for every non-rock cell. Output: sr, sc and both call counts.
void findAllSinks(int R, int C, int h[][MAXC], int kind[][MAXC], int dir,
                  int sr[][MAXC], int sc[][MAXC], int &callsMem, int &callsNo) {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            sr[i][j] = -1;
            sc[i][j] = -1;
        }
    callsMem = 0;
    callsNo = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (kind[i][j] == 2) continue;
            int a, b, x, y;
            sinkMemo(i, j, R, C, h, kind, dir, sr, sc, callsMem, a, b);
            sinkPlain(i, j, R, C, h, kind, dir, callsNo, x, y);
        }
    }
}

// Does sink (r1,c1) come before sink (r2,c2)? Low height first, then row, then column.
bool sinkBefore(int h[][MAXC], int r1, int c1, int r2, int c2) {
    if (h[r1][c1] != h[r2][c2]) return h[r1][c1] < h[r2][c2];
    if (r1 != r2) return r1 < r2;
    return c1 < c2;
}

// Finds the sinks, sorts them and gives every cell its basin number. Output: bid, nb, bR, bC.
void nameBasins(int R, int C, int h[][MAXC], int kind[][MAXC], int sr[][MAXC], int sc[][MAXC],
                int bid[][MAXC], int &nb, int bR[], int bC[]) {
    int rank[MAXR][MAXC];
    nb = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            bid[i][j] = -1;
            if (kind[i][j] != 2 && sr[i][j] == i && sc[i][j] == j) {
                bR[nb] = i;
                bC[nb] = j;
                nb++;
            }
        }
    }
    for (int i = 0; i < nb - 1; i++) {
        int best = i;
        for (int j = i + 1; j < nb; j++)
            if (sinkBefore(h, bR[j], bC[j], bR[best], bC[best])) best = j;
        int t = bR[i]; bR[i] = bR[best]; bR[best] = t;
        t = bC[i]; bC[i] = bC[best]; bC[best] = t;
    }
    for (int k = 0; k < nb; k++) rank[bR[k]][bC[k]] = k;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (kind[i][j] != 2) bid[i][j] = rank[sr[i][j]][sc[i][j]];
}

// Counts cells and adds up the water (rain * 200 litres) of every basin.
void basinTotals(int R, int C, int rain[][MAXC], int bid[][MAXC], int nb, int bCnt[], long long bWater[]) {
    for (int k = 0; k < nb; k++) {
        bCnt[k] = 0;
        bWater[k] = 0;
    }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (bid[i][j] >= 0) {
                bCnt[bid[i][j]]++;
                bWater[bid[i][j]] += (long long)rain[i][j] * 200;
            }
}

// Runs the whole water analysis of a map. Output: basins, water and both call counts.
void analyzeMap(int R, int C, int dir, int h[][MAXC], int kind[][MAXC], int rain[][MAXC],
                int bid[][MAXC], int &nb, int bR[], int bC[], int bCnt[], long long bWater[],
                int &callsMem, int &callsNo) {
    int sr[MAXR][MAXC], sc[MAXR][MAXC];
    findAllSinks(R, C, h, kind, dir, sr, sc, callsMem, callsNo);
    nameBasins(R, C, h, kind, sr, sc, bid, nb, bR, bC);
    basinTotals(R, C, rain, bid, nb, bCnt, bWater);
}

// Letter of a basin: A..Z then a..z; '#' for rocks (b < 0).
char basinChar(int b) {
    if (b < 0) return '#';
    if (b < 26) return 'A' + b;
    if (b < 52) return 'a' + (b - 26);
    return '?';
}

// Prints the height map.
void printHeights(int R, int C, int h[][MAXC]) {
    cout << "Height map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << setw(5) << h[i][j];
        cout << endl;
    }
}

// Prints the flow map: ^ > v < for arrows, o sink, W well, # rock.
void printFlow(int R, int C, int h[][MAXC], int kind[][MAXC], int dir) {
    cout << "Flow map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int nr, nc;
            char ch;
            if (kind[i][j] == 2) ch = '#';
            else if (kind[i][j] == 1) ch = 'W';
            else {
                nextCell(i, j, R, C, h, kind, dir, nr, nc);
                if (nr < i) ch = '^';
                else if (nr > i) ch = 'v';
                else if (nc > j) ch = '>';
                else if (nc < j) ch = '<';
                else ch = 'o';
            }
            cout << ch;
        }
        cout << endl;
    }
}

// Prints the basin map and the basin table.
void printBasins(int R, int C, int h[][MAXC], int kind[][MAXC], int bid[][MAXC], int nb,
                 int bR[], int bC[], int bCnt[], long long bWater[]) {
    cout << "Basin map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << basinChar(bid[i][j]);
        cout << endl;
    }
    cout << "Basin  SinkRow SinkCol Height Type     Cells  Water(litres)" << endl;
    for (int k = 0; k < nb; k++) {
        cout << setw(3) << basinChar(k) << setw(9) << bR[k] << setw(8) << bC[k] << setw(8) << h[bR[k]][bC[k]]
             << "  " << (kind[bR[k]][bC[k]] == 1 ? "WELL   " : "NATURAL") << setw(6) << bCnt[k]
             << setw(12) << bWater[k] << endl;
    }
}

// Makes the P4 signature.
long long sigMap(int R, int C, int h[][MAXC], int bid[][MAXC], int nb, int bR[], int bC[],
                 int bCnt[], long long bWater[], int callsMem, int callsNo) {
    long long S = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) addSig(S, h[i][j]);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) addSig(S, (int)basinChar(bid[i][j]));
    for (int k = 0; k < nb; k++) {
        addSig(S, bR[k]);
        addSig(S, bC[k]);
        addSig(S, bCnt[k]);
        addSig(S, bWater[k]);
    }
    addSig(S, callsMem);
    addSig(S, callsNo);
    return S;
}

// Part 4: the valley map. Returns the P4 signature.
long long part4(int id, bool show) {
    int par[13], h[MAXR][MAXC], kind[MAXR][MAXC], rain[MAXR][MAXC], bid[MAXR][MAXC];
    int nb, bR[MAXB], bC[MAXB], bCnt[MAXB], cm, cn;
    long long bW[MAXB];
    computeParams(id, par);
    int R = par[P_R], C = par[P_C];
    buildMap(id, par, h, kind, rain);
    analyzeMap(R, C, par[P_DIR], h, kind, rain, bid, nb, bR, bC, bCnt, bW, cm, cn);
    long long S = sigMap(R, C, h, bid, nb, bR, bC, bCnt, bW, cm, cn);
    if (show) {
        cout << "=== PART 4: MAP THE VALLEY ===" << endl;
        printHeights(R, C, h);
        printFlow(R, C, h, kind, par[P_DIR]);
        printBasins(R, C, h, kind, bid, nb, bR, bC, bCnt, bW);
        cout << "Calls with memory: " << cm << ", without memory: " << cn << endl;
        printSig(4, S);
    }
    return S;
}

// Reads r lines of c heights (TESTMAP). Output: h[][].
void readMapLines(int r, int c, int h[][MAXC]) {
    char line[101], w[MAXC][101];
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) h[i][j] = 0;
        if (!cin.getline(line, 101)) continue;
        int nw = splitWords(line, w, MAXC);
        for (int j = 0; j < c && j < nw; j++) {
            int v;
            if (textToNum(w[j], v) == 0) h[i][j] = v;
        }
    }
}

// TESTMAP: tests the water rules on a small map typed by the user (no wells, rocks, rain).
void testMap(int id, int r, int c) {
    int par[13], h[MAXR][MAXC], kind[MAXR][MAXC], rain[MAXR][MAXC], bid[MAXR][MAXC];
    int nb, bR[MAXB], bC[MAXB], bCnt[MAXB], cm, cn;
    long long bW[MAXB];
    computeParams(id, par);
    readMapLines(r, c, h);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            kind[i][j] = 0;
            rain[i][j] = 0;
        }
    analyzeMap(r, c, par[P_DIR], h, kind, rain, bid, nb, bR, bC, bCnt, bW, cm, cn);
    printFlow(r, c, h, kind, par[P_DIR]);
    printBasins(r, c, h, kind, bid, nb, bR, bC, bCnt, bW);
    cout << "Calls with memory: " << cm << ", without memory: " << cn << endl;
}

// ---------------------------------------------------------------- Part 5
bool sameMat(int n, long long X[][MAXNR], long long Y[][MAXNR]);

// Makes the random pipe network. Output: matrix A (n x n).
void buildPipes(int id, int n, long long A[][MAXNR]) {
    long long st;
    startPart(st, id, 5);
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++) A[u][v] = 0;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            if (rnd(st, 1, 100) <= 40) {
                A[u][v] = 1;
                A[v][u] = 1;
            }
    for (int v = 1; v < n; v++) {
        bool has = false;
        for (int u = 0; u < v; u++)
            if (A[u][v] == 1) has = true;
        if (!has) {
            A[v - 1][v] = 1;
            A[v][v - 1] = 1;
        }
    }
}

// Makes the pipe list (AB, AC, ..., BC, ...). Output: pu, pv, np.
void pipeList(int n, long long A[][MAXNR], int pu[], int pv[], int &np) {
    np = 0;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            if (A[u][v] == 1) {
                pu[np] = u;
                pv[np] = v;
                np++;
            }
}

// Z = X * Y (remainders mod 1000003). mults counts this multiplication. Z may be X or Y.
void mulMat(int n, long long X[][MAXNR], long long Y[][MAXNR], long long Z[][MAXNR], int &mults) {
    long long tmp[MAXNR][MAXNR];
    mults++;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long sum = 0;
            for (int k = 0; k < n; k++) sum = (sum + X[i][k] * Y[k][j]) % MODW;
            tmp[i][j] = sum;
        }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) Z[i][j] = tmp[i][j];
}

// Copies matrix X into Z.
void copyMat(int n, long long X[][MAXNR], long long Z[][MAXNR]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) Z[i][j] = X[i][j];
}

// Method 1: W = A, then K-1 times W = W x A. Output: W and the number of multiplications.
void walksRepeated(int n, long long A[][MAXNR], int K, long long W[][MAXNR], int &mults) {
    mults = 0;
    copyMat(n, A, W);
    for (int i = 1; i < K; i++) mulMat(n, W, A, W, mults);
}

// Method 2 (recursive): Out = A^k with the halving trick. Counts multiplications.
void walksPower(int n, long long A[][MAXNR], int k, long long out[][MAXNR], int &mults) {
    if (k == 1) {
        copyMat(n, A, out);
        return;
    }
    long long H[MAXNR][MAXNR], P[MAXNR][MAXNR];
    walksPower(n, A, k / 2, H, mults);
    mulMat(n, H, H, P, mults);
    if (k % 2 == 1) mulMat(n, P, A, P, mults);
    copyMat(n, P, out);
}

// Recursive determinant: expands along row 0 for every column. Counts calls.
long long detRec(long long m[][MAXNR], int s, int &calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0, sub[MAXNR][MAXNR];
    for (int col = 0; col < s; col++) {
        for (int i = 1; i < s; i++) {
            int cc = 0;
            for (int j = 0; j < s; j++) {
                if (j == col) continue;
                sub[i - 1][cc] = m[i][j];
                cc++;
            }
        }
        long long part = m[0][col] * detRec(sub, s - 1, calls);
        if (col % 2 == 0) total += part;
        else total -= part;
    }
    return total;
}

// Recursive visit: marks every reservoir reachable from u using only the chosen pipes.
void visitNode(int u, int pu[], int pv[], int sel[], int need, int seen[], int &reached) {
    seen[u] = 1;
    reached++;
    for (int e = 0; e < need; e++) {
        int x = sel[e];
        if (pu[x] == u && seen[pv[x]] == 0) visitNode(pv[x], pu, pv, sel, need, seen, reached);
        else if (pv[x] == u && seen[pu[x]] == 0) visitNode(pu[x], pu, pv, sel, need, seen, reached);
    }
}

// Recursive: makes every group of 'need' pipes (increasing numbers) and tests each one.
void chooseGroups(int start, int picked, int need, int np, int n, int pu[], int pv[], int sel[],
                  int &groups, int &plans) {
    if (picked == need) {
        int seen[MAXNR], reached = 0;
        for (int i = 0; i < n; i++) seen[i] = 0;
        groups++;
        visitNode(0, pu, pv, sel, need, seen, reached);
        if (reached == n) plans++;
        return;
    }
    for (int e = start; e < np; e++) {
        if (np - e < need - picked) break;
        sel[picked] = e;
        chooseGroups(e + 1, picked + 1, need, np, n, pu, pv, sel, groups, plans);
    }
}

// Counts the pipe plans in both ways. Output: detVal, detCalls, groups, plans.
void countPlans(int n, long long A[][MAXNR], long long &detVal, int &detCalls, int &groups, int &plans) {
    long long L[MAXNR][MAXNR];
    int pu[64], pv[64], sel[MAXNR], np;
    pipeList(n, A, pu, pv, np);
    for (int i = 0; i < n; i++) {
        long long deg = 0;
        for (int j = 0; j < n; j++) {
            L[i][j] = (A[i][j] == 1) ? -1 : 0;
            if (A[i][j] == 1) deg++;
        }
        L[i][i] = deg;
    }
    detCalls = 0;
    detVal = detRec(L, n - 1, detCalls);
    groups = 0;
    plans = 0;
    chooseGroups(0, 0, n - 1, np, n, pu, pv, sel, groups, plans);
}

// Prints a matrix (n x n).
void printMat(int n, long long X[][MAXNR]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(8) << X[i][j];
        cout << endl;
    }
}

// Prints the pipe list as AB AC ...
void printPipes(int np, int pu[], int pv[]) {
    cout << "Pipes (" << np << "):";
    for (int e = 0; e < np; e++) cout << " " << (char)('A' + pu[e]) << (char)('A' + pv[e]);
    cout << endl;
}

// Part 5: the pipe network. Returns the P5 signature.
long long part5(int id, bool show) {
    int par[13], pu[64], pv[64], np, m1, m2, dc, groups, plans;
    long long A[MAXNR][MAXNR], W1[MAXNR][MAXNR], W2[MAXNR][MAXNR], A2[MAXNR][MAXNR], dv, S = 0;
    computeParams(id, par);
    int n = par[P_NR], dummy = 0;
    buildPipes(id, n, A);
    pipeList(n, A, pu, pv, np);
    walksRepeated(n, A, par[P_K], W1, m1);
    m2 = 0;
    walksPower(n, A, par[P_K], W2, m2);
    mulMat(n, A, A, A2, dummy);
    countPlans(n, A, dv, dc, groups, plans);
    if (show) {
        cout << "=== PART 5: CONNECT THE RESERVOIRS ===" << endl;
        printPipes(np, pu, pv);
        cout << "Matrix A:" << endl;
        printMat(n, A);
        cout << "Diagonal of A^2:";
        for (int i = 0; i < n; i++) cout << " " << A2[i][i];
        cout << endl << "Pipes at each reservoir:";
        for (int i = 0; i < n; i++) {
            int deg = 0;
            for (int j = 0; j < n; j++) deg += (int)A[i][j];
            cout << " " << (char)('A' + i) << "=" << deg;
        }
        cout << endl << "Matrix W = A^" << par[P_K] << " (mod 1000003):" << endl;
        printMat(n, W1);
        cout << "Both methods same matrix: " << (sameMat(n, W1, W2) ? "YES" : "NO") << endl;
        cout << "Multiplications: Method 1 = " << m1 << ", Method 2 = " << m2 << endl;
        cout << "Plans by determinant: " << dv << " (det calls " << dc << ")" << endl;
        cout << "Plans by trying groups: " << plans << " (groups checked " << groups << ")" << endl;
    }
    addSig(S, n);
    addSig(S, np);
    for (int e = 0; e < np; e++) {
        addSig(S, pu[e]);
        addSig(S, pv[e]);
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) addSig(S, W1[i][j]);
    addSig(S, m1);
    addSig(S, m2);
    addSig(S, dv);
    addSig(S, dc);
    addSig(S, groups);
    addSig(S, plans);
    if (show) printSig(5, S);
    return S;
}

// Are two matrices equal?
bool sameMat(int n, long long X[][MAXNR], long long Y[][MAXNR]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (X[i][j] != Y[i][j]) return false;
    return true;
}

// Reads m pipe lines like "A B" (TESTPIPES). Output: A. Returns false on a bad line.
bool readPipeLines(int n, int m, long long A[][MAXNR]) {
    char line[101], w[6][101];
    bool ok = true;
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++) A[u][v] = 0;
    for (int i = 0; i < m; i++) {
        if (!cin.getline(line, 101)) break;
        int nw = splitWords(line, w, 6);
        if (nw < 2) { ok = false; continue; }
        upperText(w[0]);
        upperText(w[1]);
        int u = w[0][0] - 'A', v = w[1][0] - 'A';
        if (lengthText(w[0]) != 1 || lengthText(w[1]) != 1 || u < 0 || v < 0 || u >= n || v >= n || u == v) {
            ok = false;
            continue;
        }
        A[u][v] = 1;
        A[v][u] = 1;
    }
    return ok;
}

// TESTPIPES: counts the plans of a typed network by both methods.
void testPipes(int n, int m) {
    long long A[MAXNR][MAXNR], dv;
    int dc, groups, plans;
    if (!readPipeLines(n, m, A)) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    countPlans(n, A, dv, dc, groups, plans);
    cout << "Plans by determinant: " << dv << " (det calls " << dc << ")" << endl;
    cout << "Plans by trying groups: " << plans << " (groups checked " << groups << ")" << endl;
}

// ---------------------------------------------------------------- Part 6
// Puts one character into text out at position pos.
void putChar(char out[], int &pos, char ch) {
    out[pos] = ch;
    pos++;
}

// Writes a whole number as digits (recursive).
void putNumber(char out[], int &pos, int n) {
    if (n >= 10) putNumber(out, pos, n / 10);
    putChar(out, pos, '0' + n % 10);
}

// Run-length encodes one row of C characters. A count is written only if it is more than 1.
void encodeRow(char row[], int C, char out[], int &pos) {
    int i = 0;
    while (i < C) {
        int run = 1;
        while (i + run < C && row[i + run] == row[i]) run++;
        if (run > 1) putNumber(out, pos, run);
        putChar(out, pos, row[i]);
        i += run;
    }
}

// Makes the SMS report: KAREZ + 6-digit ID + ":" + encoded rows joined by "/".
void buildReport(int id, int R, int C, char bm[][MAXC], char rep[]) {
    int pos = 0;
    const char head[] = "KAREZ";
    for (int i = 0; i < 5; i++) putChar(rep, pos, head[i]);
    for (int d = 100000; d >= 1; d /= 10) putChar(rep, pos, '0' + (id / d) % 10);
    putChar(rep, pos, ':');
    for (int r = 0; r < R; r++) {
        if (r > 0) putChar(rep, pos, '/');
        encodeRow(bm[r], C, rep, pos);
    }
    rep[pos] = '\0';
}

// Hash of a text: h = (h*131 + ch) % 1000000007.
long long hashText(const char s[]) {
    long long h = 0;
    for (int i = 0; s[i] != '\0'; i++) h = (h * 131 + (int)s[i]) % MOD;
    return h;
}

// Decodes the report back into a map dec[][]. Returns the number of rows found.
int decodeReport(const char rep[], char dec[][MAXC]) {
    int i = 0, r = 0, c = 0, count = 0;
    for (int a = 0; a < MAXR; a++)
        for (int b = 0; b < MAXC; b++) dec[a][b] = '?';
    while (rep[i] != '\0' && rep[i] != ':') i++;
    if (rep[i] == ':') i++;
    for (; rep[i] != '\0'; i++) {
        char ch = rep[i];
        if (ch >= '0' && ch <= '9') {
            count = count * 10 + (ch - '0');
        } else if (ch == '/') {
            r++;
            c = 0;
        } else {
            if (count == 0) count = 1;
            for (int k = 0; k < count; k++, c++)
                if (r < MAXR && c < MAXC) dec[r][c] = ch;
            count = 0;
        }
    }
    return r + 1;
}

// Compares the decoded map with the real basin map. Returns true if they are the same.
bool roundTripOk(const char rep[], int R, int C, char bm[][MAXC]) {
    char dec[MAXR][MAXC];
    int rows = decodeReport(rep, dec);
    if (rows != R) return false;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (dec[i][j] != bm[i][j]) return false;
    return true;
}

// Basin supply: each mohalla takes water from the basin it stands in.
// Output: got[], basinOf[] (-1 = cut off), delivered, left (water left in basins), cut.
void supply(int N, int R, int C, int lr[], int lc[], long long dem[], int kind[][MAXC], int bid[][MAXC],
            int nb, long long bWater[], long long got[], int basinOf[], long long &delivered,
            long long &left, int &cut) {
    int flag[MAXN];
    cut = 0;
    delivered = 0;
    left = 0;
    for (int i = 0; i < N; i++) {
        int r = lr[i] * R / 100, c = lc[i] * C / 100;
        got[i] = 0;
        if (kind[r][c] == 2) {
            basinOf[i] = -1;
            cut++;
        } else {
            basinOf[i] = bid[r][c];
        }
    }
    for (int b = 0; b < nb; b++) {
        long long tot = 0;
        for (int i = 0; i < N; i++) {
            flag[i] = (basinOf[i] == b) ? 1 : 0;
            if (flag[i]) tot += dem[i];
        }
        if (tot <= bWater[b]) {
            for (int i = 0; i < N; i++)
                if (flag[i]) got[i] = dem[i];
            left += bWater[b] - tot;
        } else {
            shareB(N, bWater[b], dem, flag, got);
        }
    }
    for (int i = 0; i < N; i++) delivered += got[i];
}

// Prints the supply table and the totals.
void printSupply(int N, char code[][7], int basinOf[], long long dem[], long long got[],
                 long long delivered, int cut, long long left) {
    cout << "No  Code    Basin  Demand   Received  Percent" << endl;
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << "  " << code[i] << "  " << setw(3) << basinChar(basinOf[i]) << setw(10)
             << dem[i] << setw(10) << got[i] << setw(6) << got[i] * 100 / dem[i] << "%" << endl;
    cout << "Delivered: " << delivered << " litres, cut off: " << cut << ", water left in basins: " << left << endl;
}

// Part 6: SMS report and basin supply. Returns the P6 signature.
long long part6(int id, bool show) {
    int par[13], typ[MAXN], sz[MAXN], lr[MAXN], lc[MAXN], basinOf[MAXN], cut;
    int h[MAXR][MAXC], kind[MAXR][MAXC], rain[MAXR][MAXC], bid[MAXR][MAXC];
    int nb, bR[MAXB], bC[MAXB], bCnt[MAXB], cm, cn;
    char code[MAXN][7], bm[MAXR][MAXC], rep[1500];
    long long dem[MAXN], got[MAXN], bW[MAXB], D, delivered, left, S = 0;
    computeParams(id, par);
    int N = par[P_N], R = par[P_R], C = par[P_C];
    buildPeople(id, N, typ, sz, code, dem, lr, lc, D);
    buildMap(id, par, h, kind, rain);
    analyzeMap(R, C, par[P_DIR], h, kind, rain, bid, nb, bR, bC, bCnt, bW, cm, cn);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) bm[i][j] = basinChar(bid[i][j]);
    buildReport(id, R, C, bm, rep);
    int len = lengthText(rep), sms = (len + 159) / 160;
    long long hs = hashText(rep);
    supply(N, R, C, lr, lc, dem, kind, bid, nb, bW, got, basinOf, delivered, left, cut);
    addSig(S, len);
    addSig(S, sms);
    addSig(S, hs);
    for (int i = 0; i < N; i++) {
        addSig(S, (int)basinChar(basinOf[i]));
        addSig(S, got[i]);
    }
    addSig(S, delivered);
    addSig(S, left);
    if (show) {
        cout << "=== PART 6: THE CONTROL ROOM ===" << endl << rep << endl;
        cout << "Length " << len << ", SMS needed " << sms << ", hash " << hs << endl;
        cout << "ROUND TRIP: " << (roundTripOk(rep, R, C, bm) ? "OK" : "FAILED") << endl;
        printSupply(N, code, basinOf, dem, got, delivered, cut, left);
        printSig(6, S);
    }
    return S;
}

// ---------------------------------------------------------------- FIND
// Sorts mohalla numbers by code (selection sort). Output: idx[].
void sortByCode(int n, char code[][7], int idx[]) {
    for (int i = 0; i < n; i++) idx[i] = i;
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++)
            if (cmpText(code[idx[j]], code[idx[best]]) < 0) best = j;
        int t = idx[i];
        idx[i] = idx[best];
        idx[best] = t;
    }
}

// Binary search of a code in the sorted list. Output: comps. Returns mohalla number or -1.
int findCode(int n, char code[][7], int idx[], const char key[], int &comps) {
    int lo = 0, hi = n - 1;
    comps = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int c = cmpText(key, code[idx[mid]]);
        comps++;
        if (c == 0) return idx[mid];
        if (c < 0) hi = mid - 1;
        else lo = mid + 1;
    }
    return -1;
}

// FIND command: finds a mohalla by its code and prints it.
void doFind(int id, const char key[]) {
    int par[13], typ[MAXN], sz[MAXN], lr[MAXN], lc[MAXN], idx[MAXN], comps;
    char code[MAXN][7];
    long long dem[MAXN], D;
    computeParams(id, par);
    buildPeople(id, par[P_N], typ, sz, code, dem, lr, lc, D);
    sortByCode(par[P_N], code, idx);
    int f = findCode(par[P_N], code, idx, key, comps);
    if (f < 0) {
        cout << "NOT FOUND (" << comps << " comparisons)" << endl;
        return;
    }
    cout << "Mohalla " << f + 1 << ": " << code[f] << ", type " << TYPE_LETTERS[typ[f] - 1] << ", size " << sz[f]
         << ", demand " << dem[f] << ", location (" << lr[f] << ", " << lc[f] << "), found with " << comps
         << " comparisons" << endl;
}

// ---------------------------------------------------------------- commands
// Gives the command number of a word (0 = unknown).
int commandNumber(const char word[]) {
    for (int k = 1; k <= 15; k++)
        if (cmpText(word, CMD_NAMES[k]) == 0) return k;
    return 0;
}

// Prints the list of commands.
void printHelp() {
    cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT, FIND code," << endl;
    cout << "          TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT" << endl;
}

// Prints the signatures P0 to P6 and FINAL.
void printSigns(int id) {
    long long S[7], fin = 0;
    S[0] = part0(id, false);
    S[1] = part1(id, false);
    S[2] = part2(id, false);
    S[3] = part3(id, false);
    S[4] = part4(id, false);
    S[5] = part5(id, false);
    S[6] = part6(id, false);
    for (int i = 0; i < 7; i++) {
        printSig(i, S[i]);
        addSig(fin, S[i]);
    }
    cout << "FINAL = " << fin << endl;
}

// ALL command: prints parts 0 to 6 and then all signatures.
void printAll(int id) {
    part0(id, true);
    part1(id, true);
    part2(id, true);
    part3(id, true);
    part4(id, true);
    part5(id, true);
    part6(id, true);
    cout << "=== ALL SIGNATURES ===" << endl;
    printSigns(id);
}

// Reads the numbers of a two-number command (TESTMAP r c / TESTPIPES n m). Returns false on error.
bool twoNumbers(char w[][101], int nw, int &x, int &y) {
    if (nw < 3) {
        cout << "ERROR: missing value" << endl;
        return false;
    }
    if (textToNum(w[1], x) != 0 || textToNum(w[2], y) != 0) {
        cout << "ERROR: bad number" << endl;
        return false;
    }
    return true;
}

// ID command: checks the number, sets the ID and prints Part 0.
void handleID(char w[][101], int nw, int &id, bool &haveId) {
    int v;
    if (nw < 2) {
        cout << "ERROR: missing value" << endl;
    } else if (textToNum(w[1], v) != 0) {
        cout << "ERROR: bad number" << endl;
    } else if (v > 999999) {
        cout << "ERROR: ID must be from 0 to 999999" << endl;
    } else {
        id = v;
        haveId = true;
        part0(id, true);
    }
}

// Runs one command line (already split). Returns false when the command is QUIT.
bool processLine(char w[][101], int nw, int &id, bool &haveId) {
    int x, y;
    upperText(w[0]);
    int cmd = commandNumber(w[0]);
    if (cmd == 0) {
        cout << "ERROR: unknown command" << endl;
        return true;
    }
    if (cmd != 1 && cmd != 14 && cmd != 15 && !haveId) {
        cout << "ERROR: give ID first" << endl;
        return true;
    }
    switch (cmd) {
        case 1: handleID(w, nw, id, haveId); break;
        case 2: part0(id, true); break;
        case 3: part1(id, true); break;
        case 4: part2(id, true); break;
        case 5: part3(id, true); break;
        case 6: part4(id, true); break;
        case 7: part5(id, true); break;
        case 8: part6(id, true); break;
        case 9:
            if (nw < 2) cout << "ERROR: missing value" << endl;
            else { upperText(w[1]); doFind(id, w[1]); }
            break;
        case 10:
            if (twoNumbers(w, nw, x, y)) {
                if (x < 1 || y < 1 || x > MAXR || y > MAXC) cout << "ERROR: bad number" << endl;
                else testMap(id, x, y);
            }
            break;
        case 11:
            if (twoNumbers(w, nw, x, y)) {
                if (x < 2 || x > MAXNR || y < 1 || y > 45) cout << "ERROR: bad number" << endl;
                else testPipes(x, y);
            }
            break;
        case 12: printAll(id); break;
        case 13: printSigns(id); break;
        case 14: printHelp(); break;
        default: return false;
    }
    return true;
}

// Reads commands line by line until QUIT or the end of the input.
int main() {
    char line[101], w[6][101];
    int id = 0;
    bool haveId = false, go = true;
    cout << "KAREZ-26 by " << STUDENT_NAME << ", CMS ID " << STUDENT_CMS << endl;
    while (go && cin.getline(line, 101)) {
        int len = lengthText(line);
        if (len > 0 && line[len - 1] == '\r') line[len - 1] = '\0';
        int nw = splitWords(line, w, 6);
        if (nw == 0) continue;
        cout << ">> " << line << endl;
        go = processLine(w, nw, id, haveId);
    }
    return 0;
}