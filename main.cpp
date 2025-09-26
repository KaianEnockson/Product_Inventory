#include <string>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <map>
#include <iostream>


using namespace std;

// function template, type independent //
template <typename k, typename v>
void display_pair(pair<k, v> p)
{
	cout << p.first << " = " << p.second << endl;
}

// function object (functor) //
// check if price is under a given limit //
struct PriceUnder
{
	double limit;

	// member function = initialize a PriceUnder object with its limit //
	PriceUnder(double l)
	{
		limit = l; // assign value directly to member when object is created //
	}

	// function call operator (member function) //
	// job is to tell us what happens when the functor object is called //
	// operator() is the default name //
	bool operator()(pair<string, double> p) const
	{
		return p.second < limit;
	}
};

int main()
{
	// product inventory //
	map<string, double> products
	{
		{"Guitar", 199.99},
		{"Piano", 399.99},
		{"Drums", 249.99},
		{"Trumpet", 79.99},
		{"Flute", 85.99}
	};

	cout << "Product Inventory\n\n";

	// display all products using for_each algorithms //
	cout << "All Products: \n";
	for_each(products.begin(), products.end(), display_pair<string, double>);
	cout <<  endl;

	// use accumulate with a lambda to total all prices //
	double totalValue = accumulate(products.begin(), products.end(), 0.0,
		//lambda expression [] aka not capturing any external values //
		[](double sum, pair<string, double> p)
		{
			return sum + p.second;
		}
	);

	cout << "Total Inventory Values = $" << totalValue << endl;

	// use count_if algorithm with functor object //
	double limit = 200.00;
	int underLimit = count_if(products.begin(), products.end(), PriceUnder(limit));
	cout << "Number of Products under $" << limit << ": " << underLimit << endl;

	// find a product using functor object //
	auto iter = find_if(products.begin(), products.end(), PriceUnder(200));
	if (iter != products.end())
	{
		cout << "Found product under $200: " << iter->first << " ($" << iter->second << ")\n";
	}
	else
	{
		cout << "No products found under $200\n";
	}

}
