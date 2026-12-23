package main
 
// IStructure задаёт общий интерфейс именованных абстрактных структур данных.
type IStructure interface {
	Type() string
	Values() []string
	Print() string
}

