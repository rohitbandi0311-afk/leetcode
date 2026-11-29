class Solution {
    private static class DSU {
        int[] parent;
        int[] rank;

        DSU(int n) {
            parent = new int[n];
            rank = new int[n];
            for (int i = 0; i < n; i++) {
                parent[i] = i;
            }
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        void union(int a, int b) {
            int ra = find(a);
            int rb = find(b);
            if (ra == rb) return;

            if (rank[ra] < rank[rb]) {
                parent[ra] = rb;
            } else if (rank[ra] > rank[rb]) {
                parent[rb] = ra;
            } else {
                parent[rb] = ra;
                rank[ra]++;
            }
        }
    }

    public boolean[] friendRequests(int n, int[][] restrictions, int[][] requests) {
        DSU dsu = new DSU(n);
        int m = requests.length;
        boolean[] ans = new boolean[m];

        for (int i = 0; i < m; i++) {
            int u = requests[i][0];
            int v = requests[i][1];
            int ru = dsu.find(u);
            int rv = dsu.find(v);

            boolean canMerge = true;
            if (ru != rv) {
                for (int[] res : restrictions) {
                    int rx = dsu.find(res[0]);
                    int ry = dsu.find(res[1]);
                    if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                        canMerge = false;
                        break;
                    }
                }
            }

            if (canMerge) {
                dsu.union(ru, rv);
                ans[i] = true;
            } else {
                ans[i] = false;
            }
        }

        return ans;
    }
}