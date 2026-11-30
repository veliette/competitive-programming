#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick(int size) {
        n = size;
        bit.assign(n + 1, 0);
    }

    void update(int i, int delta) {
        while (i <= n) {
            bit[i] += delta;
            i += i & -i;
        }
    }

    int kth(int k) {
        int idx = 0;
        int sum = 0;

        int salto = 1;

        while (salto * 2 <= n) {
            salto *= 2;
        }

        while (salto > 0) {
            int next = idx + salto;

            if (next <= n && sum + bit[next] < k) {
                idx = next;
                sum += bit[next];
            }

            salto /= 2;
        }

        return idx + 1;
    }
};

int main() {
	int n;
    cin >> n;

    Fenwick fw(n);
    vector<int> a(n+1);

    for (int i = 1; i <= n; i++) {
        int num;
        cin >> num;

        fw.update(i, 1);
        a[i] = num;
    }

    for (int i = 0; i < n; i++) {
        int k;
        cin >> k;

        int idx = fw.kth(k);

        cout << a[idx] << ' ';
        fw.update(idx, -1);
    }

    return 0;
}
