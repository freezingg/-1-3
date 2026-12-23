package main

import "strings"

type dlistNode struct {
	value string
	prev  *dlistNode
	next  *dlistNode
}

type DoublyList struct {
	head *dlistNode
	tail *dlistNode
	size int
}

func (l *DoublyList) Type() string { return "L" }

func (l *DoublyList) PushBack(v string) {
	n := &dlistNode{value: v, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	} else {
		l.head = n
	}
	l.tail = n
	l.size++
}

func (l *DoublyList) PushFront(v string) {
	n := &dlistNode{value: v, next: l.head}
	if l.head != nil {
		l.head.prev = n
	} else {
		l.tail = n
	}
	l.head = n
	l.size++
}

func (l *DoublyList) InsertBefore(t, v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == t {
			if p == l.head {
				l.PushFront(v)
				return true
			}
			n := &dlistNode{value: v, prev: p.prev, next: p}
			p.prev.next = n
			p.prev = n
			l.size++
			return true
		}
	}
	return false
}

func (l *DoublyList) InsertAfter(t, v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == t {
			if p == l.tail {
				l.PushBack(v)
				return true
			}
			n := &dlistNode{value: v, prev: p, next: p.next}
			p.next.prev = n
			p.next = n
			l.size++
			return true
		}
	}
	return false
}

func (l *DoublyList) PopFront() bool {
	if l.head == nil {
		return false
	}
	l.head = l.head.next
	if l.head != nil {
		l.head.prev = nil
	} else {
		l.tail = nil
	}
	l.size--
	return true
}

func (l *DoublyList) PopBack() bool {
	if l.tail == nil {
		return false
	}
	l.tail = l.tail.prev
	if l.tail != nil {
		l.tail.next = nil
	} else {
		l.head = nil
	}
	l.size--
	return true
}

func (l *DoublyList) DeleteBefore(t string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == t {
			if p.prev == nil {
				return false
			}
			if p.prev == l.head {
				return l.PopFront()
			}
			n := p.prev
			n.prev.next = p
			p.prev = n.prev
			l.size--
			return true
		}
	}
	return false
}

func (l *DoublyList) DeleteAfter(t string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == t {
			if p.next == nil {
				return false
			}
			if p.next == l.tail {
				return l.PopBack()
			}
			n := p.next
			p.next = n.next
			n.next.prev = p
			l.size--
			return true
		}
	}
	return false
}

func (l *DoublyList) DeleteValue(v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == v {
			if p == l.head {
				return l.PopFront()
			}
			if p == l.tail {
				return l.PopBack()
			}
			p.prev.next = p.next
			p.next.prev = p.prev
			l.size--
			return true
		}
	}
	return false
}

func (l *DoublyList) Find(v string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == v {
			return true
		}
	}
	return false
}

func (l *DoublyList) GetAt(i int) (string, bool) {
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

func (l *DoublyList) Values() []string {
	var out []string
	for p := l.head; p != nil; p = p.next {
		out = append(out, p.value)
	}
	return out
}

func (l *DoublyList) Print() string {
	var b strings.Builder
	b.WriteString("NULL <-> ")
	for p := l.head; p != nil; p = p.next {
		b.WriteString(p.value)
		b.WriteString(" <-> ")
	}
	b.WriteString("NULL")
	return b.String()
}

func (l *DoublyList) PrintBackward() string {
	var b strings.Builder
	b.WriteString("NULL <-> ")
	for p := l.tail; p != nil; p = p.prev {
		b.WriteString(p.value)
		b.WriteString(" <-> ")
	}
	b.WriteString("NULL")
	return b.String()
}
