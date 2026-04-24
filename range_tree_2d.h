//
// Created by jhimy on 22/04/26.
//

#ifndef RANGE_TREEE_2D_H
#define RANGE_TREEE_2D_H
#include <vector>
#include <algorithm>
using namespace std;

struct  Node {
    int l, r;
    Node* left, *right;
    vector<int> ys{};
    explicit Node(int l, int r) {
        this->l = l;
        this->r = r;
        this->left = nullptr;
        this->right = nullptr;
    }
};

class RangeTree2D {
private:
    Node* root;
    vector<pair<int, int>> pts;

    vector<int> merge(vector<int> const & ys1,vector<int> const & ys2) {
        vector<int> ys (ys1.size()+ys2.size());
        int i = 0, j = 0, k=0;
        while (i < ys1.size() && j < ys2.size()) {
            if (ys1[i] < ys2[j])
                ys[k++] = ys1[i++];
            else
                ys[k++] = ys2[j++];
        }
        while (i < ys1.size())
            ys[k++] = ys1[i];
        while (j < ys2.size())
            ys[k++] = ys2[j++];
        return ys;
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
        node->ys = merge(left->ys, right->ys);

        return node;
    }

    int _query(Node* node, int xl, int xr, int yl, int yr) {
        if(pts[node->r].first < xl || pts[node->l].first>xr) return 0;
        if (xl <= pts[node->l].first && pts[node->r].first <= xr) {
            auto lo_it = lower_bound(node->ys.begin(), node->ys.end(), yl);
            auto up_it = upper_bound(node->ys.begin(), node->ys.end(), yr);

            int index_lo = lo_it - node->ys.begin();
            int index_up = up_it - node->ys.begin();
            return index_up - index_lo;
        }

        int izq = _query(node->left,xl,xr,yl,yr);
        int der = _query(node->right,xl,xr,yl,yr);
        return izq + der;
    }

    void clear(Node* node) {
        if (node == nullptr) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    explicit RangeTree2D(vector<pair<int,int>> & pts) {
        sort(begin(pts),end(pts),[](pair<int,int> const & a,pair<int,int> const & b){return a.first<b.first;});
        this ->pts = pts;
        root = build(0,this->pts.size()-1);
    }
    ~RangeTree2D() {
        clear(root);
    }
    int query(int xl, int xr,int yl, int yr) {
        return _query(this->root,xl,xr,yl,yr);
    }
};

#endif //RANGE_TREEE_2D_H
