// File: graph_adjacency_matrix_test.go
// Created Time: 2023-01-31
// Author: Reanon (793584285@qq.com)

package chapter_graph

import (
	"fmt"
	"testing"
)

func TestGraphAdjMatRejectsSelfLoops(t *testing.T) {
	g := newGraphAdjMat([]int{1}, nil)
	for name, update := range map[string]func(int, int){"addEdge": g.addEdge, "removeEdge": g.removeEdge} {
		t.Run(name, func(t *testing.T) {
			defer func() {
				if recover() == nil {
					t.Errorf("%s(0, 0) did not panic", name)
				}
			}()
			update(0, 0)
		})
	}
}

func TestGraphAdjMat(t *testing.T) {
	/* Инициализировать неориентированный граф */
	// Элементы edges содержат индексы вершин, то есть индексы элементов vertices
	vertices := []int{1, 3, 2, 5, 4}
	edges := [][]int{{0, 1}, {1, 2}, {2, 3}, {0, 3}, {2, 4}, {3, 4}}
	graph := newGraphAdjMat(vertices, edges)
	fmt.Println("Граф после инициализации:")
	graph.print()

	/* Добавить ребро */
	// Индексы вершин 1 и 2 равны 0 и 2 соответственно
	graph.addEdge(0, 2)
	fmt.Println("Граф после добавления ребра 1–2:")
	graph.print()

	/* Удалить ребро */
	// Индексы вершин 1 и 3 равны 0 и 1 соответственно
	graph.removeEdge(0, 1)
	fmt.Println("Граф после удаления ребра 1–3:")
	graph.print()

	/* Добавить вершину */
	graph.addVertex(6)
	fmt.Println("Граф после добавления вершины 6:")
	graph.print()

	/* Удалить вершину */
	// Индекс вершины 3 равен 1
	graph.removeVertex(1)
	fmt.Println("Граф после удаления вершины 3:")
	graph.print()
}
