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

/* Класс вершины */
struct Vertex {
    int val;
    Vertex(int x) : val(x) {
    }
};

/* Список владеет вершинами, а граф хранит только указатели на них */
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

/* Принять список вершин vets и вернуть список значений vals */
vector<int> vetsToVals(vector<Vertex *> vets) {
    vector<int> vals;
    for (Vertex *vet : vets) {
        vals.push_back(vet->val);
    }
    return vals;
}
