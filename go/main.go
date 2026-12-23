package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Saved struct {
	Type   string   `json:"type"`
	Values []string `json:"values"`
}
type Registry map[string]IStructure

func create(t string) IStructure {
	switch t {
	case "M": return &DynamicArray{}
	case "F": return &SinglyList{}
	case "L": return &DoublyList{}
	case "S": return &Stack{}
	case "Q": return &Queue{}
	}
	return nil
}
func ensure(r Registry, name, t string) (IStructure, error) {
	if x, ok := r[name]; ok {
		if x.Type() != t { return nil, errors.New("имя уже занято структурой другого типа") }
		return x, nil
	}
	x := create(t)
	if x == nil { return nil, errors.New("неизвестный тип структуры") }
	r[name] = x
	return x, nil
}
func save(path string, r Registry) error {
	data := map[string]Saved{}
	for name, x := range r { data[name] = Saved{Type: x.Type(), Values: x.Values()} }
	b, e := json.MarshalIndent(data, "", "  ")
	if e != nil { return e }
	return os.WriteFile(path, b, 0644)
}
func load(path string, r Registry) {
	b, e := os.ReadFile(path)
	if e != nil { return }
	data := map[string]Saved{}
	if json.Unmarshal(b, &data) != nil { return }
	for name, s := range data {
		x := create(s.Type)
		if x == nil { continue }
		for _, v := range s.Values {
			switch p := x.(type) {
			case *DynamicArray: p.Push(v)
			case *SinglyList: p.PushBack(v)
			case *DoublyList: p.PushBack(v)
			case *Stack: p.Push(v)
			case *Queue: p.Push(v)
			}
		}
		r[name] = x
	}
}
func idx(s string) (int, error) {
	n, e := strconv.Atoi(s)
	if e != nil || n < 0 { return 0, errors.New("ожидался неотрицательный индекс") }
	return n, nil
}
func run(q string, r Registry) (string, error) {
	a := strings.Fields(q)
	if len(a) == 0 { return "пустая команда", nil }
	c := a[0]
	need := func(n int) error {
		if len(a) < n { return errors.New("недостаточно аргументов") }
		return nil
	}
	switch c {
	// Массив
	case "MCREATE":
		if e := need(2); e != nil { return "", e }
		if _, e := ensure(r, a[1], "M"); e != nil { return "", e }
		return "OK", nil
	case "MPUSH", "MPUSHAT", "MGET", "MDEL", "MSET", "MLEN", "MPRINT":
		n := 2
		if c != "MLEN" && c != "MPRINT" { n = 3 }
		if c == "MPUSHAT" || c == "MSET" { n = 4 }
		if e := need(n); e != nil { return "", e }
		x, e := ensure(r, a[1], "M")
		if e != nil { return "", e }
		p := x.(*DynamicArray)
		switch c {
		case "MPUSH":
			if len(a) >= 4 {
				i, e := idx(a[2]); if e != nil { return "", e }
				if !p.InsertAt(i, a[3]) { return "индекс вне диапазона", nil }
				return "OK", nil
			}
			p.Push(a[2]); return "OK", nil
		case "MPUSHAT":
			i, e := idx(a[2]); if e != nil { return "", e }
			if !p.InsertAt(i, a[3]) { return "индекс вне диапазона", nil }
			return "OK", nil
		case "MGET":
			i, e := idx(a[2]); if e != nil { return "", e }
			v, ok := p.Get(i); if !ok { return "индекс вне диапазона", nil }
			return v, nil
		case "MDEL":
			i, e := idx(a[2]); if e != nil { return "", e }
			if !p.Delete(i) { return "индекс вне диапазона", nil }
			return "OK", nil
		case "MSET":
			i, e := idx(a[2]); if e != nil { return "", e }
			if !p.Set(i, a[3]) { return "индекс вне диапазона", nil }
			return "OK", nil
		case "MLEN":
			return strconv.Itoa(len(p.Values())), nil
		default:
			return p.Print(), nil
		}

	// Односвязный
	case "FPUSH", "FADDH", "FADDB", "FADDA", "FDELH", "FDELB", "FDELA", "FDEL", "FGET", "FPRINT", "FPRINTB":
		n := 3
		if c == "FDELH" || c == "FPRINT" || c == "FPRINTB" { n = 2 }
		if c == "FADDB" || c == "FADDA" { n = 4 }
		if c == "FDEL" { n = 2 }
		if e := need(n); e != nil { return "", e }
		x, e := ensure(r, a[1], "F")
		if e != nil { return "", e }
		p := x.(*SinglyList)
		switch c {
		case "FPUSH": p.PushBack(a[2])
		case "FADDH": p.PushFront(a[2])
		case "FADDB":
			if !p.InsertBefore(a[2], a[3]) { return "ориентир не найден", nil }
		case "FADDA":
			if !p.InsertAfter(a[2], a[3]) { return "ориентир не найден", nil }
		case "FDELH":
			if !p.PopFront() { return "список пуст", nil }
		case "FDELB":
			if !p.DeleteBefore(a[2]) { return "ориентир не найден", nil }
		case "FDELA":
			if !p.DeleteAfter(a[2]) { return "ориентир не найден", nil }
		case "FDEL":
			if len(a) == 2 {
				if !p.PopBack() { return "список пуст", nil }
				return "OK", nil
			}
			if !p.DeleteValue(a[2]) { return "элемент не найден", nil }
			return "OK", nil
		case "FGET":
			if p.Find(a[2]) { return "TRUE", nil }
			return "FALSE", nil
		case "FPRINT":
			return p.Print(), nil
		case "FPRINTB":
			return p.PrintReverse(), nil
		}
		return "OK", nil

	// Двусвязный
	case "LPUSH", "LADDH", "LADDB", "LADDA", "LDELH", "LDELB", "LDELA", "LDEL", "LGET", "LPRINT", "LPRINTB":
		n := 3
		if c == "LDELH" || c == "LPRINT" || c == "LPRINTB" { n = 2 }
		if c == "LADDB" || c == "LADDA" { n = 4 }
		if c == "LDEL" { n = 2 }
		if e := need(n); e != nil { return "", e }
		x, e := ensure(r, a[1], "L")
		if e != nil { return "", e }
		p := x.(*DoublyList)
		switch c {
		case "LPUSH": p.PushBack(a[2])
		case "LADDH": p.PushFront(a[2])
		case "LADDB":
			if !p.InsertBefore(a[2], a[3]) { return "ориентир не найден", nil }
		case "LADDA":
			if !p.InsertAfter(a[2], a[3]) { return "ориентир не найден", nil }
		case "LDELH":
			if !p.PopFront() { return "список пуст", nil }
		case "LDELB":
			if !p.DeleteBefore(a[2]) { return "ориентир не найден", nil }
		case "LDELA":
			if !p.DeleteAfter(a[2]) { return "ориентир не найден", nil }
		case "LDEL":
			if len(a) == 2 {
				if !p.PopBack() { return "список пуст", nil }
				return "OK", nil
			}
			if !p.DeleteValue(a[2]) { return "элемент не найден", nil }
			return "OK", nil
		case "LGET":
			if p.Find(a[2]) { return "TRUE", nil }
			return "FALSE", nil
		case "LPRINTB":
			return p.PrintBackward(), nil
		case "LPRINT":
			return p.Print(), nil
		}
		return "OK", nil

	// Стек
	case "SPUSH", "SPOP", "SPEEK", "SPRINT":
		n := 3
		if c != "SPUSH" { n = 2 }
		if e := need(n); e != nil { return "", e }
		x, e := ensure(r, a[1], "S")
		if e != nil { return "", e }
		p := x.(*Stack)
		switch c {
		case "SPUSH":
			p.Push(a[2]); return "OK", nil
		case "SPOP":
			v, ok := p.Pop(); if !ok { return "стек пуст", nil }
			return v, nil
		case "SPEEK":
			v, ok := p.Peek(); if !ok { return "стек пуст", nil }
			return v, nil
		default:
			return p.Print(), nil
		}

	// Очередь
	case "QPUSH", "QPOP", "QPEEK", "QPRINT":
		n := 3
		if c != "QPUSH" { n = 2 }
		if e := need(n); e != nil { return "", e }
		x, e := ensure(r, a[1], "Q")
		if e != nil { return "", e }
		p := x.(*Queue)
		switch c {
		case "QPUSH":
			p.Push(a[2]); return "OK", nil
		case "QPOP":
			v, ok := p.Pop(); if !ok { return "очередь пуста", nil }
			return v, nil
		case "QPEEK":
			v, ok := p.Peek(); if !ok { return "очередь пуста", nil }
			return v, nil
		default:
			return p.Print(), nil
		}

	// Общий PRINT
	case "PRINT":
		if e := need(2); e != nil { return "", e }
		if x, ok := r[a[1]]; ok { return x.Print(), nil }
		return "структура не найдена", nil
	}
	return "", fmt.Errorf("неизвестная команда: %s", c)
}
func main() {
	file := "file.data"; query := ""
	for i := 1; i < len(os.Args); i++ {
		if os.Args[i] == "--file" && i+1 < len(os.Args) { i++; file = os.Args[i] } else if os.Args[i] == "--query" && i+1 < len(os.Args) { i++; query = os.Args[i] }
	}
	if query == "" {
		fmt.Println("Использование: go run . --file file.data --query 'КОМАНДА аргументы'")
		os.Exit(1)
	}
	r := Registry{}
	load(file, r)
	result, err := run(query, r)
	if err != nil { fmt.Println("Ошибка:", err); os.Exit(2) }
	if err := save(file, r); err != nil { fmt.Println("Ошибка записи:", err); os.Exit(2) }
	fmt.Printf("-> %s\n", result)
}
