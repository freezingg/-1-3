package main

import (
	"fmt"
	"strings"
)

type DynamicArray struct {
	data []string
}

func (a *DynamicArray) Type() string { return "M" }

func (a *DynamicArray) Push(v string) {
	a.data = append(a.data, v)
}

func (a *DynamicArray) InsertAt(i int, v string) bool {
	if i < 0 || i > len(a.data) {
		return false
	}
	a.data = append(a.data, "")
	copy(a.data[i+1:], a.data[i:])
	a.data[i] = v
	return true
}

func (a *DynamicArray) Get(i int) (string, bool) {
	if i < 0 || i >= len(a.data) {
		return "", false
	}
	return a.data[i], true
}

func (a *DynamicArray) Delete(i int) bool {
	if i < 0 || i >= len(a.data) {
		return false
	}
	a.data = append(a.data[:i], a.data[i+1:]...)
	return true
}

func (a *DynamicArray) Set(i int, v string) bool {
	if i < 0 || i >= len(a.data) {
		return false
	}
	a.data[i] = v
	return true
}

func (a *DynamicArray) Values() []string { return a.data }

func (a *DynamicArray) Print() string {
	return fmt.Sprintf("Array[%d]: %s", len(a.data), strings.Join(a.data, " "))
}
