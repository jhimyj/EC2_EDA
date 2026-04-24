//
// Created by jhimy on 22/04/26.
//

#ifndef RENGE_TREE_H
#define RENGE_TREE_H
#include <vector>
using namespace std;
struct Node {
    int l{}, r{};
    Node * left, * right;

    explicit Node(int l, int r) : l{l}, r{r} {
        left = nullptr;
        right = nullptr;
    }
};

class RangeTree1D {
private:
    Node * root;
    vector<int> pts;
    Node * build(int l, int r) {
        if (l == r) {
            return new Node(l,r);
        }
        int mid = (l + r) / 2;
        Node * left = build(l, mid);
        Node * right = build(mid + 1, r);

        Node* node = new Node(l, r);
        node->left = left;
        node->right = right;
        return node;
    }
    void clear(Node * node) {
        if (node == nullptr) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;

    }

    int _query(Node* node, int ql, int qr) {
        if(pts[node->r] < ql || pts[node->l] > qr) return 0;
        if(ql <= pts[node->l] && pts[node->r] <= qr) return node->r - node->l +1;
        int izq = _query(node->left, ql, qr);
        int der = _query(node->right, ql, qr);
        return izq + der;

    }

    public:
    explicit RangeTree1D(vector<int> &pts) {
        sort(pts.begin(), pts.end());
        this->root = build(0, pts.size() - 1);
        this->pts = pts;
    }
    ~RangeTree1D() {
        clear(root);
    }

    int query(int lq, int rq) {
        return _query(root, lq, rq);
    }



};


#endif //RENGE_TREE_H
