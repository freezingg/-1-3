package main

import "strings"

type slistNode struct {
	value string
	next  *slistNode
}

type SinglyList struct {
	head *slistNode
	tail *slistNode
	size int
}

func (l *SinglyList) Type() string { return "F" }

func (l *SinglyList) PushBack(v string) {
	n := &slistNode{value: v}
	if l.head == nil {
		l.head = n
		l.tail = n
	} else {
		l.tail.next = n
		l.tail = n
	}
	l.size++
}

func (l *SinglyList) PushFront(v string) {
	n := &slistNode{value: v, next: l.head}
	l.head = n
	if l.tail == nil {
		l.tail = n
	}
	l.size++
}

func (l *SinglyList) InsertBefore(target, v string) bool {
	if l.head == nil {
		return false
	}
	if l.head.value == target {
		l.PushFront(v)
		return true
	}
	for p := l.head; p.next != nil; p = p.next {
		if p.next.value == target {
			p.next = &slistNode{value: v, next: p.next}
			l.size++
			return true
		}
	}
	return false
}

func (l *SinglyList) InsertAfter(target, v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == target {
			p.next = &slistNode{value: v, next: p.next}
			if l.tail == p {
				l.tail = p.next
			}
			l.size++
			return true
		}
	}
	return false
}

func (l *SinglyList) PopFront() bool {
	if l.head == nil {
		return false
	}
	l.head = l.head.next
	if l.head == nil {
		l.tail = nil
	}
	l.size--
	return true
}

func (l *SinglyList) PopBack() bool {
	if l.head == nil {
		return false
	}
	if l.head == l.tail {
		return l.PopFront()
	}
	p := l.head
	for p.next != l.tail {
		p = p.next
	}
	l.tail = p
	l.tail.next = nil
	l.size--
	return true
}

func (l *SinglyList) DeleteBefore(target string) bool {
	if l.head == nil || l.head.value == target {
		return false
	}
	if l.head.next != nil && l.head.next.value == target {
		return l.PopFront()
	}
	for p := l.head; p.next != nil && p.next.next != nil; p = p.next {
		if p.next.next.value == target {
			p.next = p.next.next
			l.size--
			return true
		}
	}
	return false
}

func (l *SinglyList) DeleteAfter(target string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == target {
			if p.next == nil {
				return false
			}
			n := p.next
			p.next = n.next
			if l.tail == n {
				l.tail = p
			}
			l.size--
			return true
		}
	}
	return false
}

func (l *SinglyList) DeleteValue(v string) bool {
	if l.head == nil {
		return false
	}
	if l.head.value == v {
		return l.PopFront()
	}
	for p := l.head; p.next != nil; p = p.next {
		if p.next.value == v {
			n := p.next
			p.next = n.next
			if l.tail == n {
				l.tail = p
			}
			l.size--
			return true
		}
	}
	return false
}

func (l *SinglyList) Find(v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == v {
			return true
		}
	}
	return false
}

func (l *SinglyList) GetAt(i int) (string, bool) {
	p := l.head
	for p != nil && i > 0 {
		p = p.next
		i--
	}
	if p == nil {
		return "", false
	}
	return p.value, true
}

func (l *SinglyList) Values() []string {
	var out []string
	for p := l.head; p != nil; p = p.next {
		out = append(out, p.value)
	}
	return out
}

func (l *SinglyList) Print() string {
	var b strings.Builder
	for p := l.head; p != nil; p = p.next {
		b.WriteString(p.value)
		b.WriteString(" -> ")
	}
	b.WriteString("NULL")
	return b.String()
}

func (l *SinglyList) PrintReverse() string {
	vals := l.Values()
	var b strings.Builder
	for i := len(vals) - 1; i >= 0; i-- {
		b.WriteString(vals[i])
		b.WriteString(" -> ")
	}
	b.WriteString("NULL")
	return b.String()
}
