/**
 * File: vertex.hpp
 * Created Time: 2023-03-02
 * Author: krahets (krahets@163.com)
 */

#pragma once

#include <cstddef>
#include <memory>
#include <vector>

using namespace std;

/* 頂点を表すクラス */
struct Vertex {
    int val;
    Vertex(int x) : val(x) {
    }
};

/* 頂点はリストが管理し、グラフは頂点へのポインタだけを保持する */
class VertexList {
  private:
    vector<unique_ptr<Vertex>> vertices;

  public:
    explicit VertexList(const vector<int> &vals) {
        for (int val : vals)
            add(val);
    }

    Vertex *add(int val) {
        vertices.push_back(make_unique<Vertex>(val));
        return vertices.back().get();
    }

    Vertex *operator[](size_t i) const {
        return vertices[i].get();
    }
};

/* 頂点のリスト vets を受け取り、値のリスト vals を返す */
vector<int> vetsToVals(vector<Vertex *> vets) {
    vector<int> vals;
    for (Vertex *vet : vets) {
        vals.push_back(vet->val);
    }
    return vals;
}
