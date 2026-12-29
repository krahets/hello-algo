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

/* 정점 클래스 */
struct Vertex {
    int val;
    Vertex(int x) : val(x) {
    }
};

/* 리스트가 정점을 관리하고 그래프는 정점 포인터만 저장한다 */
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

/* 정점 리스트 vets를 받아 값 리스트 vals를 반환한다. */
vector<int> vetsToVals(vector<Vertex *> vets) {
    vector<int> vals;
    for (Vertex *vet : vets) {
        vals.push_back(vet->val);
    }
    return vals;
}
