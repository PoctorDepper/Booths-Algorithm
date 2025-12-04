#include <iostream>
#include <bitset>

const std::string hLine = std::string(90, '-');

std::string formatProduct(int product)
{
	// Convert to bitset for string manipulation
	std::string result = std::bitset<17>(product).to_string();

	result.insert(16, " ");
	result.insert(8, " ");

	return result;
}

std::string formatAnswer(int product) {
	// Convert to bitset for string manipulation
	std::string answer = std::bitset<16>(product).to_string();

	answer.insert(8, " ");

	return answer;
}

int main()
{
	// Product is the multiplier 
	int product, multiplicand;

	// Take input
	std::cout << "Enter the multiplicand: ";
	std::cin >> multiplicand;

	std::cout << "Enter the multiplier: ";
	std::cin >> product;

	// Adjust the product for initialization
	product = 0b111111111 & (product << 1);

	// Const bitset for multiplicand display
	const std::bitset<8> mcandDisp = multiplicand;

	// Table header
	std::cout << "Iteration\t| Step\t\t\t| Multiplicand\t\t| Product" << std::endl;
	std::cout << hLine << std::endl;

	// First operation
	std::cout << 0 << "\t\t| " << "Initialize" << "\t\t| " << mcandDisp;
	std::cout << "\t\t| " << formatProduct(product) << std::endl;
	std::cout << hLine << std::endl;

	for (int i = 1; i <= 8; i++)
	{
		// Check last two bits and respond accordingly
		std::cout << i << "\t\t| ";

		if (product & 1 && !(product & 2))
		{
			std::cout << "prod = prod + Mcand";
			product += multiplicand << 9;
		}
		else if(product & 2 && !(product & 1))
		{
			std::cout << "prod = prod - Mcand";
			product -=  multiplicand << 9;
		}
		else std::cout << "No Operation\t";

		// Display the rest of the line
		std::cout << "\t| " << mcandDisp << "\t\t| " << formatProduct(product) << std::endl;

		// Shift Right and display line
		product >>= 1;

		std::cout << "\t\t| Shift Right\t\t| " << mcandDisp << "\t\t| " << formatProduct(product) << std::endl;
		std::cout << hLine << std::endl;
	}

	// Shift and display answer
	product >>= 1;
	std::cout << "The final product is " << formatAnswer(product) << ", which is " << product << std::endl;
}
