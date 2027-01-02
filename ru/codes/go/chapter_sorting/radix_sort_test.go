// File: radix_sort_test.go
// Created Time: 2023-01-18
// Author: Reanon (793584285@qq.com)

package chapter_sorting

import (
	"fmt"
	"math"
	"testing"
)

func TestRadixSortMaxInt(t *testing.T) {
	nums := []int{math.MaxInt, 0, math.MaxInt - 1}
	radixSort(nums)
	if nums[0] != 0 || nums[1] != math.MaxInt-1 || nums[2] != math.MaxInt {
		t.Errorf("radixSort: %v", nums)
	}
}

func TestRadixSort(t *testing.T) {
	/* Поразрядная сортировка */
	nums := []int{10546151, 35663510, 42865989, 34862445, 81883077,
		88906420, 72429244, 30524779, 82060337, 63832996}
	radixSort(nums)
	fmt.Println("После поразрядной сортировки nums = ", nums)
}
