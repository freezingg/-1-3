package main

import "strings"

type Queue struct {
	data []string
}

func (q *Queue) Type() string { return "Q" }

func (q *Queue) Push(v string) { q.data = append(q.data, v) }

func (q *Queue) Pop() (string, bool) {
	if len(q.data) == 0 {
		return "", false
	}
	v := q.data[0]
	q.data = q.data[1:]
	return v, true
}

func (q *Queue) Peek() (string, bool) {
	if len(q.data) == 0 {
		return "", false
	}
	return q.data[0], true
}

func (q *Queue) Values() []string { return q.data }

func (q *Queue) Print() string {
	return strings.Join(q.data, " ")
}
