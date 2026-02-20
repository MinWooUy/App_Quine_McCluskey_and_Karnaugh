#ifndef QUINE_MCCLUSKEY_H
#define QUINE_MCCLUSKEY_H

#include "Term.h"
#include <vector>
#include <string>

class Quine_McCluskey{
private:
	int numVars;
	std::vector<int> originalMinterms;
	std::vector<int> dontCares;
	std::vector<Term> primeImplicants;
	std::vector<Term> finalResults;
	
	std::string toBinary(int n);
	int countOne(int n);
	int countOnesInString(std::string s);
    std::string binaryToLiteral(std::string bin, bool isPOS);
	bool isDontCares(int n){
		for(int d:dontCares) if(n == d) return true;
		return false;
	};
public:
	Quine_McCluskey(int v, std::vector<int> m, std::vector<int> d);
	void searchPrimeImplicants(); // Tim tich cuc tieu
	void selectEssentialPrimeImplicants(); // Lap bang và tim phu tói thiêu
    std::string displayExpression(bool isPOS); // VD: Chuyen tu 0-1- sang A'C
	void printPIChart();
	void printGroup(int step, const std::vector<std::vector<Term>>& groups);
};

#endif
