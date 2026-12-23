package main

import "strings"

type Stack struct {
	data []string
}

func (s *Stack) Type() string { return "S" }

func (s *Stack) Push(v string) { s.data = append(s.data, v) }

func (s *Stack) Pop() (string, bool) {
	if len(s.data) == 0 {
		return "", false
	}
	v := s.data[len(s.data)-1]
	s.data = s.data[:len(s.data)-1]
	return v, true
}

func (s *Stack) Peek() (string, bool) {
	if len(s.data) == 0 {
		return "", false
	}
	return s.data[len(s.data)-1], true
}

func (s *Stack) Values() []string { return s.data }

func (s *Stack) Print() string {
	vals := make([]string, len(s.data))
	for i := range s.data {
		vals[i] = s.data[len(s.data)-1-i]
	}
	return strings.Join(vals, " ")
}
