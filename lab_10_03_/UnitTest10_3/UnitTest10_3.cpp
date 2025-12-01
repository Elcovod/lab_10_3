#include "pch.h"
#include "CppUnitTest.h"
#include <vector>
#include <string>
#include <algorithm>

#include "F:\Project\lab_10_03_\ProductManager.cpp"
#include "F:\Project\lab_10_03_\Menu.cpp"
#include "F:\Project\lab_10_03_\FileManager.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace LB103UnitTest
{
	TEST_CLASS(LB103UnitTest)
	{
	public:

		TEST_METHOD(TestCreateProduct)
		{
			Product p = ProductManager::createProduct("Laptop", "Rozetka", 25000.0, 5.0, "pcs");

			Assert::AreEqual(string("Laptop"), p.name);
			Assert::AreEqual(string("Rozetka"), p.store_name);
			Assert::AreEqual(25000.0, p.price);
			Assert::AreEqual(5.0, p.quantity);
			Assert::AreEqual(string("pcs"), p.unit);
		}

		TEST_METHOD(TestDeleteProduct)
		{
			vector<Product> list;
			list.push_back(ProductManager::createProduct("A", "Store", 10, 1, "kg"));
			list.push_back(ProductManager::createProduct("B", "Store", 20, 1, "kg"));
			list.push_back(ProductManager::createProduct("C", "Store", 30, 1, "kg"));

			ProductManager::deleteProduct(list, 1);

			Assert::AreEqual((size_t)2, list.size());
			Assert::AreEqual(string("A"), list[0].name);
			Assert::AreEqual(string("C"), list[1].name);
		}

		TEST_METHOD(TestSortByName)
		{
			vector<Product> list;
			list.push_back(ProductManager::createProduct("Zebra", "Store", 1, 1, "x"));
			list.push_back(ProductManager::createProduct("Apple", "Store", 1, 1, "x"));
			list.push_back(ProductManager::createProduct("Mouse", "Store", 1, 1, "x"));

			ProductManager::sortByName(list);

			Assert::AreEqual(string("Apple"), list[0].name);
			Assert::AreEqual(string("Mouse"), list[1].name);
			Assert::AreEqual(string("Zebra"), list[2].name);
		}

		TEST_METHOD(TestSortByStore)
		{
			vector<Product> list;
			list.push_back(ProductManager::createProduct("Item1", "Silpo", 1, 1, "x"));
			list.push_back(ProductManager::createProduct("Item2", "ATB", 1, 1, "x"));
			list.push_back(ProductManager::createProduct("Item3", "Comfy", 1, 1, "x"));

			ProductManager::sortByStore(list);

			Assert::AreEqual(string("ATB"), list[0].store_name);
			Assert::AreEqual(string("Comfy"), list[1].store_name);
			Assert::AreEqual(string("Silpo"), list[2].store_name);
		}

		TEST_METHOD(TestSearchByName)
		{
			vector<Product> list;
			list.push_back(ProductManager::createProduct("Milk", "Store1", 10, 1, "l"));
			list.push_back(ProductManager::createProduct("Bread", "Store2", 20, 1, "pcs"));
			list.push_back(ProductManager::createProduct("Milk", "Store3", 12, 1, "l"));

			vector<Product> results = ProductManager::searchByName(list, "Milk");

			Assert::AreEqual((size_t)2, results.size());
			Assert::AreEqual(string("Milk"), results[0].name);
			Assert::AreEqual(string("Store1"), results[0].store_name);
			Assert::AreEqual(string("Store3"), results[1].store_name);
		}

		TEST_METHOD(TestSearchByStore)
		{
			vector<Product> list;
			list.push_back(ProductManager::createProduct("Item1", "Rozetka", 100, 1, "x"));
			list.push_back(ProductManager::createProduct("Item2", "Prom", 100, 1, "x"));

			vector<Product> results = ProductManager::searchByStore(list, "Prom");

			Assert::AreEqual((size_t)1, results.size());
			Assert::AreEqual(string("Prom"), results[0].store_name);
			Assert::AreEqual(string("Item2"), results[0].name);
		}
	};
}