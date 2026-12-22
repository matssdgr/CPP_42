#include "Serializer.hpp"
#include <iostream>

int	main(void)
{
	Data d;

	d.id = 42;
	d.name = "Mats";
	d.value = 3.14;

	uintptr_t raw = Serializer::serialize(&d);
	Data *ptr = Serializer::deserialize(raw);

	std::cout << "Original address : " << &d << std::endl;
	std::cout << "Serialized (raw) : " << raw << std::endl;
	std::cout << "Deserialized     : " << ptr << std::endl;
	std::cout << std::endl;

	if (ptr == &d)
		std::cout << "OK: deserialize(serialize(&d)) == &d" << std::endl;
	else
		std::cout << "KO: pointers are different" << std::endl;
	std::cout << std::endl;

	std::cout << "Data via deserialized pointer:" << std::endl;
	std::cout << "  id    = " << ptr->id << std::endl;
	std::cout << "  name  = " << ptr->name << std::endl;
	std::cout << "  value = " << ptr->value << std::endl;
	std::cout << std::endl;

	ptr->id = 21;
	std::cout << "After ptr->id = 21, d.id = " << d.id << std::endl;

	return (0);
}