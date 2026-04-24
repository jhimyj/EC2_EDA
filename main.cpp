#include <iostream>
#include <vector>
#include <algorithm>
#include <tuple>
using namespace std;

struct  Node {
    int l, r;
    Node* left, *right;
    vector<int> ys{};
    vector<int> pos_l{};
    vector<int> pos_r{};
    explicit Node(int l, int r) {
        this->l = l;
        this->r = r;
        this->left = nullptr;
        this->right = nullptr;
    }
};

class RangeTree2DFC {
private:

    Node* root;
    vector<pair<int, int>> pts;

    tuple<vector<int>,vector<int>,vector<int>> merge(vector<int> const & ys1,vector<int> const & ys2) {
        vector<int> ys (ys1.size()+ys2.size());
        vector<int> pos_l (ys1.size()+ys2.size()+1);
        vector<int> pos_r (ys1.size()+ys2.size()+1);
        int i = 0, j = 0, k=0;
        while (i < ys1.size() && j < ys2.size()) {
            pos_l[k] = i;
            pos_r[k] = j;
            if (ys1[i] < ys2[j])
                ys[k++] = ys1[i++];
            else
                ys[k++] = ys2[j++];
        }
        while (i < ys1.size()) {
            pos_l[k] = i;
            pos_r[k] = j;
            ys[k++] = ys1[i++];
        }
        while (j < ys2.size()) {
            pos_l[k] = i;
            pos_r[k] = j;
            ys[k++] = ys2[j++];
        }
        pos_l[k] = i;
        pos_r[k] = j;
        return {ys,pos_l,pos_r};
    }

    Node* build(int l, int r) {
        if (l==r) {
            Node* node = new Node(l,r);
            node->ys = {pts[l].second};
            return node;
        }
        int mid = (l+r)/2;

        Node* left = build(l, mid);
        Node* right = build(mid+1, r);

        Node* node = new Node(l, r);
        node->left = left;
        node->right = right;

        auto [ys, pos_l, pos_r] = merge(left->ys, right->ys);
        node->ys    = ys;
        node->pos_l = pos_l;
        node->pos_r = pos_r;

        return node;
    }

    int _query(Node* node, int xl, int xr, int idx_y_lo, int idx_y_up) {
        if(pts[node->r].first < xl || pts[node->l].first>xr) return 0;
        if (xl <= pts[node->l].first && pts[node->r].first <= xr)
            return idx_y_up - idx_y_lo;

        int l_idx_y_lo = node->pos_l[idx_y_lo];
        int l_idx_y_up = node->pos_l[idx_y_up];

        int r_idx_y_lo = node->pos_r[idx_y_lo];


        int r_idx_y_up = node->pos_r[idx_y_up];

        int izq = _query(node->left,xl,xr, l_idx_y_lo, l_idx_y_up);
        int der = _query(node->right,xl,xr,r_idx_y_lo,r_idx_y_up);
        return izq + der;
    }

    void clear(Node* node) {
        if (node == nullptr) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    explicit RangeTree2DFC(vector<pair<int,int>> & pts) {
        sort(begin(pts),end(pts),[](pair<int,int> const & a,pair<int,int> const & b){return a.first<b.first;});
        this ->pts = pts;
        root = build(0,this->pts.size()-1);
    }
    ~RangeTree2DFC() {
        clear(root);
    }
    int query(int xl, int xr,int yl, int yr) {
        auto lo_it = lower_bound(this->root->ys.begin(), this->root->ys.end(), yl);
        auto up_it = upper_bound(this->root->ys.begin(), this->root->ys.end(), yr);

        int index_lo = lo_it - this->root->ys.begin();
        int index_up = up_it - this->root->ys.begin();
        return _query(this->root,xl,xr, index_lo, index_up);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    vector<pair<int,int>> pts(n);
    for (int i = 0; i < n; i++)
        cin >> pts[i].first >> pts[i].second;

    RangeTree2DFC tree(pts);

    for (int i = 0; i < q; i++) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        cout << tree.query(l1, r1, l2, r2) << "\n";
    }

    return 0;
}