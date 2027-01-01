/**
 * File: graph_bfs.ts
 * Created Time: 2023-02-21
 * Author: Zhuo Qinyue (1403450829@qq.com)
 */

import { GraphAdjList } from './graph_adjacency_list';
import { Vertex } from '../modules/Vertex';

/* 너비 우선 순회 */
// 지정한 정점의 인접 정점을 모두 구할 수 있도록 인접 리스트로 그래프 표현
function graphBFS(graph: GraphAdjList, startVet: Vertex): Vertex[] {
    // 정점 방문 순서
    const res: Vertex[] = [];
    // 방문한 정점을 기록하는 해시 집합
    const visited: Set<Vertex> = new Set();
    visited.add(startVet);
    // BFS 구현에 사용하는 큐
    const que = [startVet];
    let front = 0;
    // 정점 vet에서 시작해 모든 정점을 방문할 때까지 반복
    while (front < que.length) {
        const vet = que[front++]; // 큐의 맨 앞 정점을 꺼냄
        res.push(vet); // 방문한 정점 기록
        // 현재 정점에 인접한 모든 정점 순회
        for (const adjVet of graph.adjList.get(vet) ?? []) {
            if (visited.has(adjVet)) {
                continue; // 이미 방문한 정점은 건너뜀
            }
            que.push(adjVet); // 미방문 정점만 큐에 삽입
            visited.add(adjVet); // 이 정점을 방문한 것으로 표시
        }
    }
    // 정점 방문 순서 반환
    return res;
}

/* 실행 예제 */
/* 무방향 그래프 초기화 */
const v = Vertex.valsToVets([0, 1, 2, 3, 4, 5, 6, 7, 8, 9]);
const edges = [
    [v[0], v[1]],
    [v[0], v[3]],
    [v[1], v[2]],
    [v[1], v[4]],
    [v[2], v[5]],
    [v[3], v[4]],
    [v[3], v[6]],
    [v[4], v[5]],
    [v[4], v[7]],
    [v[5], v[8]],
    [v[6], v[7]],
    [v[7], v[8]],
];
const graph = new GraphAdjList(edges);
console.log('\n초기화한 그래프:');
graph.print();

/* 너비 우선 순회 */
const res = graphBFS(graph, v[0]);
console.log('\n너비 우선 순회(BFS)의 정점 방문 순서:');
const order = Vertex.vetsToVals(res);
console.log(order);
if (order.join(',') !== '0,1,3,2,4,6,5,7,8') {
    throw new Error('graph BFS order check failed');
}
