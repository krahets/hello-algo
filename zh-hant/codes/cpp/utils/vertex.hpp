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

/* 頂點結構體 */
struct Vertex {
    int val;
    Vertex(int x) : val(x) {
    }
};

/* 頂點由串列統一管理，圖中只儲存頂點指標 */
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

/* 傳入頂點向量 vets，回傳數值向量 vals */
vector<int> vetsToVals(vector<Vertex *> vets) {
    vector<int> vals;
    for (Vertex *vet : vets) {
        vals.push_back(vet->val);
    }
    return vals;
}
