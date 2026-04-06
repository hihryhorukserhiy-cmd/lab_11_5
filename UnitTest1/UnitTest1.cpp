#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_11_5/lab_11_5.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			string filename = "test_unit.dat";

			
			Record r1 = { {"Manuf1", "Address1"}, {"Product1", 10.5, 100}, {"2024-01-01", 30} };
			Record r2 = { {"Manuf2", "Address2"}, {"Product2", 20.0, 500}, {"2024-02-01", 60} }; 
			Record r3 = { {"Manuf3", "Address3"}, {"Product3", 15.0, 150}, {"2024-03-01", 45} };

			
			ofstream f(filename, ios::binary | ios::trunc);
			Assert::IsTrue(f.is_open());
			f.write((char*)&r1, sizeof(Record));
			f.write((char*)&r2, sizeof(Record));
			f.write((char*)&r3, sizeof(Record));
			f.close();

			
			Record result = FindLargest(filename);

			
			Assert::AreEqual(500, result.product.batchSize);
			Assert::AreEqual(string("Product2"), string(result.product.name));

			
			remove(filename.c_str());
		}
	};
}