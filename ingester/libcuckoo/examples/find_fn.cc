#include <stdio.h>
#include <string>
#include <iostream>

#include "../src/cuckoohash_map.hh"
#include "../src/city_hasher.hh"

int main() {
	cuckoohash_map<int, std::string, CityHasher<int> >Table;

	for (int i = 0; i < 100; i++) {
		Table[i] = "hello" + std::to_string(i);
	}

	std::cout << " find:" << std::endl;

	for (int i = 0; i < 101; i++) {
		std::string out;

		if (Table.find(i, out)) {
			std::cout << i << "  " << out << std::endl;
		}
		else {
			std::cout << i << "  NOT FOUND" << std::endl;
		}
	}

	std::cout << " find_fn:" << std::endl;

	for (int i = 0; i < 101; i++) {
		std::string out;

		if (Table.find_fn(i, out, [](std::string &str)
		{
			if (str.length() == 6)
			{
				str = str + "(length==6)";//Yes, update is possible in checker!
				return true;
			}
			else
			{
				return false;
			}
		}))
		{
			std::cout << i << "  " << out << std::endl;
		}
		else
		{
			std::cout << i << "  NOT FOUND" << std::endl;
		}
	}

	std::cout << " find_delete_fn:" << std::endl;

	for (int i = 0; i < 101; i++) {
		std::string out;

		if (Table.find_or_delete_fn(i, out, [](const std::string &str)
		{
			if (str.length() < 10)
			{
				str = str + "(after delete)"; //Yes, update is possible in checker!
				return true;
			}
			else
			{
				return false; // to be deleted
			}
		}))
		{
			std::cout << i << "  " << out << std::endl;
		}
		else
		{
			std::cout << i << "  NOT FOUND" << std::endl;
		}
	}


	std::cout << " find_or_insert_fn:" << std::endl;

	std::string out;
	if (Table.find_or_insert_fn(200, out, [](const std::string & str) {return true; },
		[]() { return "find_or_insert_fn"; }))
		std::cout << "find_or_insert_fn:" << out << std::endl;

	if (Table.find(200, out))
		std::cout << "find_or_insert_fn:" << out << std::endl;


}